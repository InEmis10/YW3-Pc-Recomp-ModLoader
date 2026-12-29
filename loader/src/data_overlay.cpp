#include "data_overlay.h"
#include "assets/rom_assets.h"
#include "game_thread.h"
#include "logger.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <mutex>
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

// Lecture en cours d'un fichier de taille différente, par FILE*.
struct Serving {
    const Region *region = nullptr;
    uint64_t next = 0; // position où la lecture suivante doit commencer pour continuer
};

std::mutex g_mutex;
bool g_ready = false;
std::vector<Host> g_hosts;
std::unordered_map<FILE *, const Host *> g_open;
std::unordered_map<FILE *, Serving> g_serving;
std::atomic<bool> g_any_open{false};
std::vector<std::string> g_logged; // fichiers déjà signalés une fois dans le journal
std::vector<TableFix> g_fixes;
std::atomic<bool> g_fixes_pending{false};
int g_scan_tries = 0, g_tick = 0;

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

// Fichiers include\ des mods actifs, ordre alphabétique (le dernier gagne, comme le jeu) : ~patches
// (modifs ciblées) passe en dernier grâce au « ~ ».
void init() {
    g_ready = true;
    if (!rom_has_copies()) return; // pas d'Infinite Inferno : le jeu applique lui-même les mods

    std::error_code ec;
    std::vector<fs::path> mods;
    for (const auto &e : fs::directory_iterator(L"Data\\mods\\yw3", ec))
        if (e.is_directory(ec) && !fs::exists(e.path() / L"disabled", ec)) mods.push_back(e.path());
    std::sort(mods.begin(), mods.end());

    std::map<std::string, fs::path> files; // chemin dans les archives -> fichier du mod
    for (const fs::path &mod : mods) {
        const fs::path inc = mod / L"include";
        for (auto it = fs::recursive_directory_iterator(inc, ec); !ec && it != fs::recursive_directory_iterator();
             it.increment(ec))
            if (it->is_regular_file(ec)) {
                const std::u8string rel = fs::relative(it->path(), inc, ec).generic_u8string();
                files[std::string(rel.begin(), rel.end())] = it->path();
            }
    }
    if (files.empty()) return;

    const fs::path rom = rom_location();
    int same = 0, moved = 0;
    for (const auto &[path, file] : files) {
        auto data = std::make_shared<std::vector<uint8_t>>();
        if (!read_file(file, *data)) continue;
        std::vector<RomEntry> entries;
        rom_list(path.c_str(), entries);
        rom_list_copies(path.c_str(), entries);
        bool any = false, resized = false;
        for (const RomEntry &e : entries) {
            if (e.path != path) continue;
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
            any = true;
        }
        if (!any) log("donnees : %s absent des archives du jeu", path.c_str());
        else if (resized) ++moved;
        else ++same;
    }
    for (Host &h : g_hosts)
        std::sort(h.regions.begin(), h.regions.end(),
                  [](const Region &a, const Region &b) { return a.offset < b.offset; });
    g_fixes_pending = !g_fixes.empty();
    log("donnees : Infinite Inferno installe ; %d fichier(s) de mods remis a la lecture, %d de taille differente",
        same, moved);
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

void data_overlay_on_open(FILE *f, const fs::path &path) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_ready) init();
    for (const Host &h : g_hosts) {
        std::error_code ec;
        if (!h.regions.empty() && fs::equivalent(path, h.file, ec)) {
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

void data_overlay_patch(FILE *f, uint64_t pos, void *buf, size_t n) {
    if (!n || !g_any_open.load(std::memory_order_relaxed)) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_open.find(f);
    if (it == g_open.end()) return;
    const std::vector<Region> &regions = it->second->regions;
    const uint64_t end = pos + n;
    // première région qui finit après pos
    auto r = std::upper_bound(regions.begin(), regions.end(), pos,
                              [](uint64_t p, const Region &x) { return p < x.offset + x.size; });
    for (; r != regions.end() && r->offset < end; ++r) {
        if (r->moved) continue; // taille différente : data_overlay_serve
        const uint64_t from = std::max(pos, r->offset), to = std::min(end, r->offset + r->size);
        if (from >= to) continue;
        std::memcpy(static_cast<uint8_t *>(buf) + (from - pos), r->data->data() + (from - r->offset), to - from);
        note(*r, *it->second);
    }
}

size_t data_overlay_serve(FILE *f, uint64_t pos, void *buf, size_t n, size_t got) {
    if (!n || !g_any_open.load(std::memory_order_relaxed)) return got;
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_open.find(f);
    if (it == g_open.end()) return got;

    // Une lecture qui commence au début d'un fichier de taille différente, ou qui continue la précédente.
    const Region *r = nullptr;
    if (auto s = g_serving.find(f); s != g_serving.end() && s->second.next == pos) r = s->second.region;
    if (!r)
        for (const Region &x : it->second->regions)
            if (x.moved && x.offset == pos) {
                r = &x;
                break;
            }
    if (!r || pos >= r->offset + r->data->size()) {
        g_serving.erase(f);
        return got;
    }
    const size_t from = static_cast<size_t>(pos - r->offset);
    const size_t take = std::min(n, r->data->size() - from);
    std::memcpy(buf, r->data->data() + from, take);
    g_serving[f] = {r, pos + n};
    note(*r, *it->second);
    return std::max(got, take);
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
