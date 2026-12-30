#include "data_overlay.h"
#include "assets/rom_assets.h"
#include "base_scene.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "logger.h"
#include "look_alias.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;

namespace {

struct Region {
    uint64_t offset = 0, size = 0; // dans le fichier hôte ; size = taille d'origine
    std::shared_ptr<const std::vector<uint8_t>> data; // le fichier du mod
    std::string path;
    bool moved = false; // taille différente : servi à partir de sa position seulement
};

struct Host {
    fs::path file; // le .3ds, ou une copie d'archive
    std::vector<Region> regions; // triées par position
};

// Entrée de la table des fichiers à corriger en mémoire du jeu (taille différente).
struct TableFix {
    uint8_t raw[16];
    uint32_t new_size;
    std::string path;
    int found = 0;
};

// Lecture en cours d'un fichier servi en entier.
struct Serving {
    const Region *region = nullptr;
    uint64_t next = 0; // position où la lecture suivante doit commencer pour continuer
};
constexpr size_t kMaxServing = 8; // par FILE* : le jeu peut en lire plusieurs à la fois

// --- fichiers ajoutés : absents des archives du jeu ---
// La fonction du jeu qui cherche un fichier dans une archive : r0 = chemin, r1 = en-tête de l'archive en
// mémoire (celui du fichier). Renvoie l'entrée de 16 octets {crc du nom, nom, position, taille}, 0 si absent.
// Ses trois appelants (0x256800, 0x2569f8, 0x256bd0) ne lisent que la position et la taille.
constexpr uint32_t kFindInArchive = 0x001f4868;
constexpr size_t kMaxPath = 128; // le chemin est dans un tampon de 192 octets, sur la pile de l'appelant
struct Place {
    uint32_t offset = 0, size = 0; // offset : par rapport aux données de l'archive, comme dans sa table
};
struct Shelf { // une archive qui reçoit les fichiers ajoutés
    RomArchive archive;
    std::unordered_map<std::string, Place> places;
};

std::mutex g_mutex;
bool g_ready = false;
std::vector<Host> g_hosts;
std::unordered_map<FILE *, const Host *> g_open;
std::unordered_map<FILE *, std::vector<Serving>> g_serving;
std::atomic<bool> g_any_open{false};
std::vector<std::string> g_logged; // fichiers déjà signalés une fois dans le journal
std::vector<TableFix> g_fixes;
std::atomic<bool> g_fixes_pending{false};
int g_scan_tries = 0, g_tick = 0;

// Remplis par init, plus jamais changés ensuite : lus sans verrou une fois g_lookups vrai.
std::vector<Shelf> g_shelves;
std::set<std::string> g_added;
std::vector<LookAlias> g_looks;
std::map<std::string, fs::path> g_files; // tous les fichiers include\ : chemin dans les archives -> fichier du mod
std::atomic<bool> g_lookups{false};
RecompFn g_find_original = nullptr;

bool read_file(const fs::path &p, std::vector<uint8_t> &out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

Host &host_for(const fs::path &file) {
    for (Host &h : g_hosts)
        if (h.file == file) return h;
    g_hosts.push_back({file, {}});
    return g_hosts.back();
}

void note(const Region &r, const Host &h) {
    if (std::find(g_logged.begin(), g_logged.end(), r.path) != g_logged.end() || g_logged.size() >= 64) return;
    g_logged.push_back(r.path);
    log("donnees : %s remplace a la lecture (dans %s%s)", r.path.c_str(), h.file.filename().string().c_str(),
        r.moved ? ", taille changee" : "");
}

std::string lower(std::string s) {
    for (char &c : s)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    return s;
}

struct Span {
    std::string host; // chemin de la copie, vide : le .3ds
    uint64_t from, to;
};

// Donne à chaque fichier ajouté une position dans yw_a.fa. Elle tombe au milieu d'autres fichiers, sans les
// changer : elle n'est pas multiple de 4 comme celles du jeu, donc aucune lecture du jeu n'y commence. Les
// zones ne se touchent pas entre elles, ni celles des fichiers remplacés (`taken`).
void place_added(const std::map<std::string, std::shared_ptr<const std::vector<uint8_t>>> &added, std::vector<Span> taken) {
    std::sort(taken.begin(), taken.end(), [](const Span &a, const Span &b) { return a.from < b.from; });
    const fs::path rom = rom_location();
    for (RomArchive &a : rom_archives()) {
        if (a.name != "yw_a.fa") continue; // l'archive principale, que le jeu ne garde pas en mémoire
        Shelf shelf;
        uint64_t at = 1;
        for (const auto &[path, data] : added) {
            const uint64_t size = data->size();
            for (const Span &t : taken)
                if (t.host == a.host.string() && t.from < a.data + at + size && t.to > a.data + at)
                    at = ((t.to - a.data + 15) & ~15ull) + 1;
            if (at + size > a.data_size) {
                log("donnees : pas de place pour %s dans %s", path.c_str(), a.name.c_str());
                continue;
            }
            shelf.places[path] = {static_cast<uint32_t>(at), static_cast<uint32_t>(size)};
            host_for(a.host.empty() ? rom : a.host).regions.push_back({a.data + at, size, data, path, true});
            at = ((at + size + 15) & ~15ull) + 1;
        }
        shelf.archive = std::move(a);
        g_shelves.push_back(std::move(shelf));
    }
}

// Fichiers include\ des mods actifs, ordre alphabétique (le dernier gagne, comme le jeu) : ~patches
// (modifs ciblées) passe en dernier grâce au « ~ ».
void init() {
    g_ready = true;
    const bool copies = rom_has_copies(); // sans elles (Infinite Inferno), le jeu applique lui-même les remplacements

    std::error_code ec;
    std::vector<fs::path> mods;
    for (const auto &e : fs::directory_iterator(L"Data\\mods\\yw3", ec))
        if (e.is_directory(ec) && !fs::exists(e.path() / L"disabled", ec)) mods.push_back(e.path());
    std::sort(mods.begin(), mods.end());

    std::vector<std::string> errors;
    g_looks = look_aliases(mods, errors);
    for (const std::string &e : errors) log("donnees : %s", e.c_str());

    for (const fs::path &mod : mods) {
        const fs::path inc = mod / L"include";
        for (auto it = fs::recursive_directory_iterator(inc, ec); !ec && it != fs::recursive_directory_iterator();
             it.increment(ec))
            if (it->is_regular_file(ec)) {
                const std::u8string rel = fs::relative(it->path(), inc, ec).generic_u8string();
                g_files[std::string(rel.begin(), rel.end())] = it->path();
            }
    }

    const fs::path rom = rom_location();
    std::map<std::string, std::shared_ptr<const std::vector<uint8_t>>> added;
    std::vector<Span> taken;
    int same = 0, moved = 0;
    for (const auto &[path, file] : g_files) {
        std::vector<RomEntry> entries;
        rom_list(path.c_str(), entries);
        rom_list_copies(path.c_str(), entries);
        std::erase_if(entries, [&](const RomEntry &e) { return e.path != path; });
        for (const RomEntry &e : entries) taken.push_back({e.host.string(), e.offset, e.offset + e.size});
        if (!entries.empty() && !copies) continue;

        auto data = std::make_shared<std::vector<uint8_t>>();
        if (!read_file(file, *data)) continue;
        if (entries.empty()) {
            if (data->empty()) log("donnees : %s est vide, ignore", path.c_str());
            else added[lower(path)] = data;
            continue;
        }
        bool resized = false;
        for (const RomEntry &e : entries) {
            const bool diff = e.size != data->size();
            host_for(e.host.empty() ? rom : e.host).regions.push_back({e.offset, e.size, data, path, diff});
            if (diff && !e.host.empty()) { // le jeu lit la table de la copie : c'est elle qu'on corrige
                TableFix fix{};
                std::memcpy(fix.raw, e.raw, sizeof fix.raw);
                fix.new_size = static_cast<uint32_t>(data->size());
                fix.path = path;
                g_fixes.push_back(fix);
            }
            resized |= diff;
        }
        if (resized) ++moved;
        else ++same;
    }
    const size_t from_mods = added.size();
    added.try_emplace("seq/event/" + std::string(kBaseSceneName) + ".xq", std::make_shared<std::vector<uint8_t>>(std::begin(kBaseScene), std::end(kBaseScene)));
    if (!added.empty()) place_added(added, std::move(taken));
    for (const auto &[path, data] : added) g_added.insert(path);
    for (Host &h : g_hosts)
        std::sort(h.regions.begin(), h.regions.end(),
                  [](const Region &a, const Region &b) { return a.offset < b.offset; });
    g_fixes_pending = !g_fixes.empty();
    g_lookups.store(!g_added.empty() || !g_looks.empty(), std::memory_order_release);
    if (same || moved) log("donnees : Infinite Inferno installe ; %d fichier(s) de mods remis a la lecture, %d de taille differente",
        same, moved);
    if (from_mods) log("donnees : %zu fichier(s) ajoute(s) par des mods, absents des archives du jeu", from_mods);
    for (const LookAlias &a : g_looks) log("donnees : %s reprend les fichiers de %s (%s)", a.name.c_str(), a.like.c_str(), a.mod.c_str());
}

// Détour de kFindInArchive : un fichier absent des archives du jeu peut venir d'un mod (place_added), ou être
// celui d'un autre Yo-kai (apparences.txt).
void find_detour(Ctx *ctx) {
    const Ctx before = *ctx;
    g_find_original(ctx);
    if (ctx->r[0] || !g_lookups.load(std::memory_order_acquire)) return;
    uint8_t *mem = game_mem();
    const uint32_t addr = before.r[0], header = before.r[1];
    if (!mem || !addr || !header) return;
    char *name = reinterpret_cast<char *>(mem + addr);
    const size_t len = strnlen(name, kMaxPath);
    if (!len || len == kMaxPath) return;

    const std::string asked(name, len);
    std::string path = lower(asked);
    for (int step = 0; step < 4; ++step) { // une apparence peut en reprendre une autre
        if (g_added.count(path)) {
            uint32_t h[3]; // +0x14 début des données, +0x18 dossiers (16 bits), +0x1C fichiers
            std::memcpy(h, mem + header + 0x14, sizeof h);
            for (const Shelf &s : g_shelves) {
                if (s.archive.data_offset != h[0] || s.archive.dirs != (h[1] & 0xFFFF) || s.archive.files != h[2]) continue;
                const auto p = s.places.find(path);
                if (p == s.places.end()) return;
                // l'entrée est rangée après le chemin, dans son tampon : il vit plus longtemps qu'elle
                const uint32_t entry = (addr + static_cast<uint32_t>(len) + 1 + 3) & ~3u;
                const uint32_t raw[4] = {0, 0, p->second.offset, p->second.size};
                std::memcpy(mem + entry, raw, sizeof raw);
                ctx->r[0] = entry;
                return;
            }
            return; // une autre archive : le jeu continue sa recherche dans la suivante
        }
        if (!look_alias_path(g_looks, path)) return;
        std::memcpy(name, path.data(), len); // même longueur
        *ctx = before;
        g_find_original(ctx);
        std::memcpy(name, asked.data(), len);
        if (ctx->r[0]) return;
    }
}

// Cherche les entrées de 16 octets dans la mémoire du jeu (régions accessibles seulement).
void scan_tables() {
    uint8_t *mem = game_mem();
    if (!mem) return;
    std::vector<uint32_t> first;
    for (const TableFix &f : g_fixes) first.push_back(*reinterpret_cast<const uint32_t *>(f.raw));

    uint8_t *p = mem, *end = mem + 0x40000000ull;
    MEMORY_BASIC_INFORMATION mbi;
    while (p < end && VirtualQuery(p, &mbi, sizeof mbi)) {
        uint8_t *base = static_cast<uint8_t *>(mbi.BaseAddress);
        uint8_t *next = base + mbi.RegionSize;
        const DWORD rw = PAGE_READWRITE | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY;
        if (mbi.State == MEM_COMMIT && (mbi.Protect & rw) && !(mbi.Protect & PAGE_GUARD)) {
            for (uint8_t *q = base; q + 16 <= next; q += 4) {
                const uint32_t v = *reinterpret_cast<const uint32_t *>(q);
                for (size_t i = 0; i < first.size(); ++i) {
                    if (v != first[i] || std::memcmp(q, g_fixes[i].raw, 16) != 0) continue;
                    std::memcpy(q + 12, &g_fixes[i].new_size, 4); // +12 : taille du fichier
                    ++g_fixes[i].found;
                }
            }
        }
        p = next;
    }
}

} // namespace

bool data_overlay_file(const std::string &path, std::vector<uint8_t> &out) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_ready) init();
    const auto it = g_files.find(path);
    return it != g_files.end() && read_file(it->second, out);
}

void data_overlay_on_open(FILE *f, const fs::path &path) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_ready) init();
    for (const Host &h : g_hosts) {
        std::error_code ec;
        if (!h.regions.empty() && fs::equivalent(path, h.file, ec)) {
            // Sans tampon : la CRT lit jusqu'à 4 096 octets d'avance, et std::filebuf prend ensuite ces octets
            // sans repasser par fread. Un fichier remplacé qui suit de près celui que le jeu vient de lire
            // (npc_talk après npc_set) restait alors celui du jeu. menu_watch refuse tout autre tampon.
            std::setvbuf(f, nullptr, _IONBF, 0);
            g_open[f] = &h;
            g_any_open = true;
            return;
        }
    }
}

void data_overlay_on_close(FILE *f) {
    if (!g_any_open.load(std::memory_order_relaxed)) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    g_open.erase(f);
    g_serving.erase(f);
}

bool data_overlay_tracks(FILE *f) {
    if (!g_any_open.load(std::memory_order_relaxed)) return false;
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_open.count(f) != 0;
}

namespace {

// Fichiers de même taille : remplacés dans toute lecture qui les recouvre.
void patch(const Host &host, uint64_t pos, void *buf, size_t n) {
    const std::vector<Region> &regions = host.regions;
    const uint64_t end = pos + n;
    // première région qui finit après pos
    auto r = std::upper_bound(regions.begin(), regions.end(), pos,
                              [](uint64_t p, const Region &x) { return p < x.offset + x.size; });
    for (; r != regions.end() && r->offset < end; ++r) {
        if (r->moved) continue; // taille différente : serve
        const uint64_t from = std::max(pos, r->offset), to = std::min(end, r->offset + r->size);
        if (from >= to) continue;
        std::memcpy(static_cast<uint8_t *>(buf) + (from - pos), r->data->data() + (from - r->offset), to - from);
        note(*r, host);
    }
}

// Fichiers de taille différente ou ajoutés : une lecture qui commence au début de l'un d'eux, ou qui en
// continue une. Renvoie les octets donnés, 0 si ce n'est pas le cas.
size_t serve(FILE *f, const Host &host, uint64_t pos, void *buf, size_t n) {
    std::vector<Serving> &reading = g_serving[f];
    auto s = std::find_if(reading.begin(), reading.end(), [&](const Serving &x) { return x.next == pos; });
    if (s == reading.end()) {
        const auto r = std::lower_bound(host.regions.begin(), host.regions.end(), pos,
                                        [](const Region &x, uint64_t p) { return x.offset < p; });
        if (r == host.regions.end() || r->offset != pos || !r->moved) return 0;
        if (reading.size() >= kMaxServing) reading.erase(reading.begin()); // la plus ancienne, abandonnée
        s = reading.insert(reading.end(), {&*r, pos});
    }
    const Region &r = *s->region;
    const size_t from = static_cast<size_t>(pos - r.offset), take = std::min(n, r.data->size() - from);
    std::memcpy(buf, r.data->data() + from, take);
    s->next = pos + take;
    if (from + take >= r.data->size()) reading.erase(s); // fini
    note(r, host);
    return take;
}

} // namespace

size_t data_overlay_read(FILE *f, uint64_t pos, void *buf, size_t n, size_t got) {
    if (!n || !g_any_open.load(std::memory_order_relaxed)) return got;
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_open.find(f);
    if (it == g_open.end()) return got;
    if (const size_t given = serve(f, *it->second, pos, buf, n)) return std::max(got, given);
    patch(*it->second, pos, buf, got);
    return got;
}

void data_overlay_install(RecompFn (*find)(uint32_t)) {
    hooks_set_owner("yw3_modloader");
    if (RecompFn f = find(kFindInArchive); !f || !hooks_add(kFindInArchive, f, find_detour, &g_find_original))
        log("donnees : fichiers ajoutes par les mods indisponibles (0x%08x)", kFindInArchive);
    hooks_set_owner("?");
}

void data_overlay_tick() {
    if (!g_fixes_pending.load(std::memory_order_relaxed)) return;
    if (g_tick++ % 120) return; // environ toutes les deux secondes
    std::lock_guard<std::mutex> lock(g_mutex);
    scan_tables();
    ++g_scan_tries;
    bool all = true;
    for (const TableFix &fx : g_fixes) all &= fx.found > 0;
    if (!all && g_scan_tries < 15) return; // tables pas encore chargées
    for (const TableFix &fx : g_fixes)
        if (fx.found) log("donnees : taille de %s corrigee dans la table du jeu (%u octets, %d endroit(s))",
                          fx.path.c_str(), fx.new_size, fx.found);
        else log("donnees : entree de %s introuvable en memoire : fichier de taille differente ignore", fx.path.c_str());
    g_fixes_pending = false;
}
