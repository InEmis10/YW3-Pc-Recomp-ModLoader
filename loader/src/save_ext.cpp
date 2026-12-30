#include "save_ext.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "logger.h"
#include "mod_runtime.h"
#include "placements.h"
#include "yw3_addrs_user.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <random>
#include <set>
#include <sstream>
#include <unordered_map>

namespace fs = std::filesystem;

namespace {

constexpr const wchar_t *kRoot = L"Data\\mods\\yw3_extensions";
constexpr const char *kList = "Data\\mods\\yw3_modloader_extensions.txt";
constexpr size_t kVersions = 5;

// Quêtes : tout le jeu passe par ces quatre fonctions, avec (objet, famille, numéro). Familles : 1 histoire,
// 2 secondaires de Nathan, 3 secondaires de Hailey.
constexpr uint32_t kPhaseRead = 0x007aecdc;  // -> étape
constexpr uint32_t kPhaseWrite = 0x003dd150; // r3 = étape
constexpr uint32_t kMarkRead = 0x007aed30;   // -> 1 si « nouveau » dans le journal
constexpr uint32_t kMarkWrite = 0x003dd1a4;  // r3 = 0 ou 1
// f_003f190c change une étape. Il lit l'ancienne ici, seulement pour compter les quêtes finies (journal,
// trophées) : on lui répond de façon qu'il ne compte pas celles des mods. r11 = nouvelle étape.
constexpr uint32_t kCountLr = 0x003f198c;

// Drapeaux octets : deux fonctions du jeu ne passent pas par YW3_FLAG_BYTE_GET / SET.
constexpr uint32_t kByteAdd = 0x0037a728;  // (identifiant, -, à ajouter), borné de 0 à 255
constexpr uint32_t kByteShow = 0x00379f44; // (identifiant) -> valeur, pour les nombres affichés dans les textes

constexpr uint32_t kQuestSavePtr = 0x009062b0;            // [[ptr] + 16] : les quêtes de la partie
constexpr uint32_t kTracked[2] = {292, 296};              // quête suivie (identifiant) : Nathan, Hailey
constexpr uint32_t kFinished = 255;

// Fiches des quêtes (40 octets) : [[ptr] + 16] = la table, +12 première fiche, +26 nombre (16 bits).
// Dans une fiche : +0 identifiant, +9 numéro.
constexpr uint32_t kQuestTablePtr = 0x00906520;
constexpr uint32_t kSheetSize = 40, kSheetNumber = 9;

// Numéros. Le jeu connaît les cases 0 à 119 (Nathan) et 0 à 99 (Hailey). Au-dessus, c'est nous qui répondons :
// une quête de mod a son propre numéro seulement quand elle est disponible ou en cours, sinon l'un des deux
// numéros communs. Le nombre total de quêtes ajoutées n'est donc pas limité par cet octet.
constexpr uint32_t kFirst[4] = {256, 256, 120, 100};
constexpr uint8_t kNumberDone = 254, kNumberUnknown = 255; // le lanceur met kNumberUnknown à toutes
constexpr const char *kWho[4] = {"", "", "Nathan", "Hailey"};

// f_003feee4 rend les quêtes disponibles quand leur condition est vraie ; il lit leur étape ici. r5 = fiche.
constexpr uint32_t kOpenLr = 0x003fef80;

// Journal (f_004af4e4) : il range toutes les quêtes de la table dans deux listes de taille fixe, sans regarder
// s'il reste de la place, sauf celles que cette fonction refuse (r0 = type, r7 = fiche).
constexpr uint32_t kShown = 0x003fe5e8, kJournalLr = 0x004af5dc;
constexpr uint32_t kJournalRoom[4] = {0, 0, 120, 100};
// Quête que le menu d'acceptation propose (commande 13915), 0 sinon : [[kQuestSavePtr] + 16] + 300. Le menu la cherche dans
// ces listes et se ferme aussitôt s'il ne l'y trouve pas.

// Images. f_004af4e4 range le numéro de chaque quête dans sa ligne (20 octets, +0 fiche, +15 numéro) : la photo de la
// fiche vient de là. Le dessin du journal cherche la vignette par l'identifiant de la quête, avec f_002154b4 (r1).
constexpr uint32_t kJournal = 0x004af4e4, kChip = 0x002154b4;
constexpr uint32_t kJournalRow = 20, kRowPhoto = 15;

struct Quest {
    std::string mod;
    uint32_t id = 0;
    uint32_t family = 0;
    std::atomic<uint8_t> phase{0};
    std::atomic<bool> mark{false};
    // thread du jeu seulement :
    uint8_t number = 0;     // numéro prêté, 0 : aucun
    uint32_t sheet = 0;     // sa fiche dans la mémoire du jeu
    bool waiting = false;   // en cours, mais plus de numéro libre
    uint8_t photo = 0;      // numéro de son image (launcher/include/questPhotos.h), 0 : aucune
    uint32_t chip = 0;      // sa vignette : CRC32 de « qsa0100 »
};
struct Flag {
    std::string mod;
    uint32_t id = 0;
    bool byte = false;
    std::atomic<uint8_t> value{0};
};

// Ne changent plus après save_ext_install : les détours les lisent sans verrou.
std::deque<Quest> g_quests;
std::deque<Flag> g_flags;
std::unordered_map<uint32_t, Quest *> g_quest_of;
std::unordered_map<uint32_t, Flag *> g_flag_of;
std::map<std::string, fs::path> g_folder; // mods actifs -> leur dossier dans yw3_extensions

RecompFn g_phase_read, g_phase_write, g_mark_read, g_mark_write, g_shown, g_journal, g_chip;
RecompFn g_bit_get, g_bit_set, g_byte_get, g_byte_set, g_byte_add, g_byte_show;

// Numéros prêtés, thread du jeu seulement.
Quest *g_slots[4][256] = {};
uint32_t g_next[4] = {};      // on ne redonne pas tout de suite un numéro qui vient de se libérer
uint32_t g_sheets = 0, g_sheet_count = 0;
bool g_journal_full = false;  // déjà dit
std::atomic<bool> g_title{false}; // écran titre vu : tout vider, dans le thread du jeu

// --- ce qui se range dans les fichiers ----------------------------------------------------------------
// Une ligne : « quete 0x1234abcd <tab> 4 1 ». Une ligne dont le mod ne déclare plus le contenu est gardée telle quelle.
using Lines = std::map<std::string, std::string>; // « genre identifiant » -> valeur

struct Version {
    uint64_t print = 0;  // empreinte du game<N>.yw écrit en même temps
    uint32_t game = 0;   // la partie, au hasard
    std::string date;
    Lines lines;
};

std::mutex g_mutex;                                       // tout ce qui suit
std::map<std::string, Lines> g_data;                      // mod -> données de save_set, et lignes d'avant
std::map<std::string, Lines> g_photo;                     // prise pendant la dernière écriture du jeu
bool g_has_photo = false;
uint64_t g_photo_print = 0;                               // empreinte notée avec elle
int g_photo_slot = 0;                                     // partie déjà écrite avec cette photo
uint32_t g_game = 0, g_photo_game = 0;                    // 0 : nouvelle partie, pas encore enregistrée
std::vector<fs::file_time_type> g_times;                  // dates des game<N>.yw avant l'écriture
uint32_t g_hidden[2] = {};                                // quêtes suivies cachées au jeu pendant qu'il écrit

uint32_t mem_read(uint32_t a) {
    uint32_t v = 0;
    if (a && a < 0x10000000u) std::memcpy(&v, game_mem() + a, 4);
    return v;
}
void mem_write(uint32_t a, uint32_t v) {
    if (a && a < 0x10000000u) std::memcpy(game_mem() + a, &v, 4);
}
uint32_t quest_save() {
    const uint32_t p = mem_read(kQuestSavePtr);
    return p ? mem_read(p + 16) : 0;
}

uint8_t mem_byte(uint32_t a) { return a && a < 0x10000000u ? game_mem()[a] : 0; }

// --- numéros prêtés (thread du jeu) -----------------------------------------------------------------------
bool busy(const Quest &q) { return (q.phase && q.phase != kFinished) || q.mark; }

int free_number(uint32_t family) { // 0 : aucun
    const uint32_t first = kFirst[family], count = kNumberDone - first;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t n = first + (g_next[family] + i) % count;
        if (!g_slots[family][n]) return g_next[family] = n + 1 - first, static_cast<int>(n);
    }
    return 0;
}

// Donne à la quête le numéro qui va avec son état, et l'écrit dans sa fiche.
void settle(Quest &q) {
    if (busy(q) && !q.number) {
        q.number = static_cast<uint8_t>(free_number(q.family));
        if (q.number) g_slots[q.family][q.number] = &q;
        else if (!q.waiting) log("quetes : plus de place pour %s, 0x%08x (%s) attend qu'une quete se termine", kWho[q.family], q.id, q.mod.c_str());
        q.waiting = !q.number;
    } else if (!busy(q)) {
        if (q.number) g_slots[q.family][q.number] = nullptr;
        q.number = 0;
        q.waiting = false;
    }
    const uint8_t want = q.number ? q.number : q.phase == kFinished && !q.waiting ? kNumberDone : kNumberUnknown;
    if (q.sheet && mem_byte(q.sheet + kSheetNumber) != want) game_mem()[q.sheet + kSheetNumber] = want;
}

// Retrouve les fiches si le jeu a (re)lu sa table, puis remet tous les numéros.
void settle_all() {
    const uint32_t p = mem_read(kQuestTablePtr), table = p ? mem_read(p + 16) : 0;
    const uint32_t first = table ? mem_read(table + 12) : 0, count = table ? mem_read(table + 24) >> 16 : 0;
    bool moved = first != g_sheets || count != g_sheet_count;
    for (const Quest &q : g_quests) moved |= q.sheet && mem_read(q.sheet) != q.id;
    if (moved) {
        g_sheets = first;
        g_sheet_count = count;
        for (Quest &q : g_quests) q.sheet = 0;
        size_t found = 0;
        for (uint32_t i = 0; first && i < count && i < 0x8000; ++i)
            if (const auto it = g_quest_of.find(mem_read(first + i * kSheetSize)); it != g_quest_of.end())
                it->second->sheet = first + i * kSheetSize, ++found;
        if (count) log("quetes : %zu quete(s) de mods sur %zu trouvees dans la table du jeu (%u en tout)", found, g_quests.size(), count);
    }
    for (Quest &q : g_quests) settle(q);
}

Quest *quest_of_sheet(uint32_t sheet) {
    const auto it = g_quest_of.find(mem_read(sheet));
    return it != g_quest_of.end() && it->second->sheet == sheet ? it->second : nullptr;
}

std::string key_of(const char *kind, uint32_t id) {
    char s[40];
    std::snprintf(s, sizeof s, "%s 0x%08x", kind, id);
    return s;
}

uint32_t random_id() {
    static std::mt19937 gen{std::random_device{}()};
    uint32_t v;
    do v = static_cast<uint32_t>(gen()); while (!v);
    return v;
}

// --- fichiers --------------------------------------------------------------------------------------------
std::string escape(const std::string &s) { // une ligne par donnée
    std::string out;
    for (const char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out;
}
std::string unescape(const std::string &s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != '\\' || i + 1 >= s.size()) { out += s[i]; continue; }
        const char c = s[++i];
        out += c == 'n' ? '\n' : c == 'r' ? '\r' : c == 't' ? '\t' : c;
    }
    return out;
}

fs::path slot_file(const fs::path &dir, int slot) { return dir / (L"game" + std::to_wstring(slot) + L".txt"); }

std::vector<Version> read_versions(const fs::path &file) {
    std::vector<Version> out;
    std::ifstream in(file, std::ios::binary);
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (line.starts_with("version ")) {
            Version v;
            unsigned long long print = 0;
            char date[32] = {};
            if (std::sscanf(line.c_str(), "version %llx %x %31[^\n]", &print, &v.game, date) < 2) break; // fichier abîmé
            v.print = print;
            v.date = date;
            out.push_back(std::move(v));
        } else if (const size_t tab = line.find('\t'); tab != std::string::npos && !out.empty()) {
            out.back().lines[line.substr(0, tab)] = line.substr(tab + 1);
        }
    }
    return out;
}

bool write_versions(const fs::path &file, const std::string &mod, int slot, const std::vector<Version> &versions) {
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    fs::path tmp = file;
    tmp += L".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        out << "# Extension de sauvegarde du mod " << mod << ", partie " << slot << ". Ecrite avec la partie du jeu, la plus recente d'abord.\n";
        char head[64];
        for (const Version &v : versions) {
            std::snprintf(head, sizeof head, "version %016llx %08x ", static_cast<unsigned long long>(v.print), v.game);
            out << head << v.date << '\n';
            for (const auto &[k, value] : v.lines) out << k << '\t' << value << '\n';
        }
        out.close();
        if (!out) return false;
    }
    // remplacement d'un coup : jamais de fichier à moitié écrit si le jeu se ferme
    return MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

// Le game<N>.yw de cette partie, vide s'il n'existe pas.
fs::path game_file(int slot) {
    std::error_code ec;
    for (const auto &e : fs::directory_iterator(L"Data\\games", ec)) {
        const fs::path file = e.path() / L"save" / (L"game" + std::to_wstring(slot) + L".yw");
        if (fs::is_regular_file(file, ec)) return file;
    }
    return {};
}

constexpr int kSlots = 4; // plus que le jeu n'en a : les places vides ne coûtent rien
std::vector<fs::file_time_type> game_times() {
    std::vector<fs::file_time_type> out(kSlots + 1);
    std::error_code ec;
    for (int slot = 1; slot <= kSlots; ++slot)
        if (const fs::path file = game_file(slot); !file.empty()) out[static_cast<size_t>(slot)] = fs::last_write_time(file, ec);
    return out;
}

// Empreinte (FNV-1a, 64 bits) du game<N>.yw sur le disque ; 0 si introuvable.
uint64_t save_print(int slot) {
    if (const fs::path file = game_file(slot); !file.empty()) {
        std::ifstream in(file, std::ios::binary);
        if (!in) return 0;
        const std::string b{std::istreambuf_iterator<char>(in), {}};
        uint64_t h = 0xcbf29ce484222325ull;
        for (const char c : b) h = (h ^ static_cast<uint8_t>(c)) * 0x100000001b3ull;
        return h ? h : 1;
    }
    return 0;
}

std::string now_text() {
    const std::time_t t = std::time(nullptr);
    char s[32] = "?";
    if (const std::tm *local = std::localtime(&t)) std::strftime(s, sizeof s, "%Y-%m-%d %H:%M:%S", local);
    return s;
}

// --- état du jeu en cours <-> lignes --------------------------------------------------------------------
void clear_state() { // sous le verrou
    for (Quest &q : g_quests) q.phase = 0, q.mark = false;
    for (Flag &f : g_flags) f.value = 0;
    g_data.clear();
    g_game = 0;
}

std::map<std::string, Lines> state_lines() { // sous le verrou
    std::map<std::string, Lines> out = g_data;
    for (const Quest &q : g_quests)
        if (q.phase || q.mark) out[q.mod][key_of("quete", q.id)] = std::to_string(q.phase) + " " + (q.mark ? "1" : "0");
    for (const Flag &f : g_flags)
        if (f.value) out[f.mod][key_of(f.byte ? "octet" : "bit", f.id)] = std::to_string(f.value);
    for (int i = 0; i < 2; ++i)
        if (const auto q = g_quest_of.find(g_hidden[i]); q != g_quest_of.end())
            out[q->second->mod][i ? "suivie 2" : "suivie 1"] = key_of("quete", q->first);
    return out;
}

// Range les lignes d'un mod. `tracked` : quêtes suivies à remettre.
void apply_lines(const std::string &mod, const Lines &lines, uint32_t (&tracked)[2]) { // sous le verrou
    for (const auto &[key, value] : lines) {
        const size_t space = key.find(' ');
        const std::string kind = key.substr(0, space);
        const char *rest = space == std::string::npos ? "" : key.c_str() + space + 1;
        const uint32_t id = kind == "donnee" ? 0 : static_cast<uint32_t>(std::strtoul(rest, nullptr, 16));
        if (kind == "quete") {
            if (const auto it = g_quest_of.find(id); it != g_quest_of.end() && it->second->mod == mod) {
                unsigned phase = 0, mark = 0;
                std::sscanf(value.c_str(), "%u %u", &phase, &mark);
                it->second->phase = static_cast<uint8_t>(phase);
                it->second->mark = mark != 0;
                continue;
            }
        } else if (kind == "bit" || kind == "octet") {
            if (const auto it = g_flag_of.find(id); it != g_flag_of.end() && it->second->mod == mod) {
                const unsigned long v = std::strtoul(value.c_str(), nullptr, 10);
                it->second->value = static_cast<uint8_t>(it->second->byte ? v : v != 0);
                continue;
            }
        } else if (kind == "suivie") {
            const char *hex = std::strstr(value.c_str(), "0x");
            const uint32_t quest = hex ? static_cast<uint32_t>(std::strtoul(hex, nullptr, 16)) : 0;
            if (g_quest_of.contains(quest)) tracked[id == 2] = quest;
            continue; // relu du jeu à chaque écriture
        }
        g_data[mod][key] = value; // donnée du mod, ou contenu qu'il ne déclare plus : gardé
    }
}

const Version *pick(const std::vector<Version> &versions, uint64_t print, uint32_t game) {
    for (const Version &v : versions)
        if (print && v.print == print) return &v;
    for (const Version &v : versions) // écrites de la plus récente à la plus ancienne
        if (!game || v.game == game) return &v;
    return nullptr;
}

// --- détours ---------------------------------------------------------------------------------------------
// (r1, r2) = (famille, numéro) : à nous, au-dessus des cases du jeu ?
bool ours(const Ctx *ctx) { return ctx->r[1] < 4 && ctx->r[2] < 256 && ctx->r[2] >= kFirst[ctx->r[1]]; }

// La quête visée. Avec un numéro commun, on la reconnaît à sa fiche : r4, dans les trois fonctions du jeu qui
// changent une étape (f_003f190c, f_00401bbc, f_004adc38).
Quest *quest_at(const Ctx *ctx) {
    if (ctx->r[2] < kNumberDone) return g_slots[ctx->r[1]][ctx->r[2]];
    return quest_of_sheet(ctx->r[4]);
}

void phase_read_detour(Ctx *ctx) {
    if (!ours(ctx)) return g_phase_read(ctx);
    const uint32_t n = ctx->r[2];
    if (ctx->r[14] == kCountLr) {
        ctx->r[0] = ctx->r[11] >= kFinished ? kFinished : 0;
    } else if (n == kNumberUnknown) {
        // plus de numéro : on dit « déjà connue » à qui voudrait la rendre disponible, elle attendra
        const Quest *q = ctx->r[14] == kOpenLr ? quest_of_sheet(ctx->r[5]) : nullptr;
        ctx->r[0] = q && (q->waiting || !free_number(q->family));
    } else if (n == kNumberDone) {
        ctx->r[0] = kFinished;
    } else {
        const Quest *q = g_slots[ctx->r[1]][n];
        ctx->r[0] = q ? q->phase.load() : 0;
    }
}
void phase_write_detour(Ctx *ctx) {
    if (!ours(ctx)) return g_phase_write(ctx);
    Quest *q = quest_at(ctx);
    if (!q) return;
    const uint8_t phase = static_cast<uint8_t>(ctx->r[3]);
    if (q->phase.exchange(phase) == phase) return;
    log("quete 0x%08x (%s) : etape %u", q->id, q->mod.c_str(), phase);
    // tout de suite : le jeu relit le numéro dans la fiche juste après. Un numéro ne se libère qu'au tour suivant.
    if (!q->number) settle(*q);
}
void mark_read_detour(Ctx *ctx) {
    if (!ours(ctx)) return g_mark_read(ctx);
    const Quest *q = ctx->r[2] < kNumberDone ? g_slots[ctx->r[1]][ctx->r[2]] : nullptr; // une quête marquée a un numéro
    ctx->r[0] = q && q->mark;
}
void mark_write_detour(Ctx *ctx) {
    if (!ours(ctx)) return g_mark_write(ctx);
    if (Quest *q = quest_at(ctx)) q->mark = ctx->r[3] != 0;
}

void shown_detour(Ctx *ctx) {
    const Quest *q = ctx->r[14] == kJournalLr ? quest_of_sheet(ctx->r[7]) : nullptr;
    g_shown(ctx);
    if (!q || !ctx->r[0]) return;
    const uint32_t save = quest_save();
    if (const uint32_t offered = save ? mem_read(save + 300) : 0; offered && offered != q->id) {
        ctx->r[0] = 0; // seule la quête proposée compte : elle a toujours sa place
        return;
    }
    // [r13 + 100] = l'écran ; + 8192 + 8 * famille : sa liste, et son nombre de lignes (un octet) en + 4
    const uint32_t lines = mem_byte(mem_read(ctx->r[13] + 100) + 8192 + 8 * q->family + 4);
    if (!q->phase) ctx->r[0] = 0; // pas encore disponible : ne prend pas de ligne
    else if (lines >= kJournalRoom[q->family]) {
        ctx->r[0] = 0;
        if (!g_journal_full) log("quetes : journal plein pour %s, les quetes de mods suivantes n'y sont pas montrees", kWho[q->family]);
        g_journal_full = true;
    }
}

void journal_detour(Ctx *ctx) {
    const uint32_t screen = ctx->r[0];
    g_journal(ctx);
    for (const uint32_t family : {2u, 3u}) {
        const uint32_t list = screen + 8192 + 8 * family, rows = mem_read(list), count = rows ? mem_byte(list + 4) : 0;
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t row = rows + i * kJournalRow;
            const Quest *q = quest_of_sheet(mem_read(row));
            if (q && q->photo) game_mem()[row + kRowPhoto] = q->photo;
        }
    }
}

void chip_detour(Ctx *ctx) {
    if (const auto it = g_quest_of.find(ctx->r[1]); it != g_quest_of.end() && it->second->chip) ctx->r[1] = it->second->chip;
    g_chip(ctx);
}

Flag *flag_at(uint32_t id, bool byte) {
    const auto it = g_flag_of.find(id);
    return it != g_flag_of.end() && it->second->byte == byte ? it->second : nullptr;
}
void get_flag(Ctx *ctx, bool byte, RecompFn original) {
    if (const Flag *f = flag_at(ctx->r[0], byte)) ctx->r[0] = f->value;
    else original(ctx);
}
void set_flag(Ctx *ctx, bool byte, RecompFn original) { // r2 = valeur
    Flag *f = flag_at(ctx->r[0], byte);
    if (!f) return original(ctx);
    const uint8_t v = static_cast<uint8_t>(byte ? ctx->r[2] : (ctx->r[2] & 0xff) != 0);
    if (f->value.exchange(v) != v) log("drapeau 0x%08x (%s) : %u", f->id, f->mod.c_str(), v);
}
void bit_get_detour(Ctx *ctx) { get_flag(ctx, false, g_bit_get); }
void bit_set_detour(Ctx *ctx) { set_flag(ctx, false, g_bit_set); }
void byte_get_detour(Ctx *ctx) { get_flag(ctx, true, g_byte_get); }
void byte_set_detour(Ctx *ctx) { set_flag(ctx, true, g_byte_set); }
void byte_show_detour(Ctx *ctx) { get_flag(ctx, true, g_byte_show); }
void byte_add_detour(Ctx *ctx) {
    const Flag *f = flag_at(ctx->r[0], true);
    if (!f) return g_byte_add(ctx);
    ctx->r[2] = static_cast<uint32_t>(std::clamp(f->value + static_cast<int32_t>(ctx->r[2]), 0, 255));
    set_flag(ctx, true, g_byte_set);
}

// --- liste du lanceur --------------------------------------------------------------------------------------
void read_list() {
    std::ifstream in(fs::path(kList), std::ios::binary);
    for (std::string line; std::getline(in, line);) { // « quete <tab> mod <tab> 0x... <tab> type <tab> image »
        std::vector<std::string> p;
        std::stringstream ss(line);
        for (std::string one; std::getline(ss, one, '\t');) p.push_back(one);
        if (p.size() < 3 || !g_folder.contains(p[1])) continue;
        const uint32_t id = static_cast<uint32_t>(std::strtoul(p[2].c_str(), nullptr, 16));
        if (p[0] == "quete" && p.size() >= 4) {
            const unsigned family = p[3] == "6" ? 2 : p[3] == "10" ? 3 : 0;
            if (!family) continue;
            Quest &q = g_quests.emplace_back();
            q.mod = p[1];
            q.id = id;
            q.family = family;
            if (const int photo = p.size() > 4 ? std::atoi(p[4].c_str()) : 0; photo > 0 && photo < 256) {
                char name[16];
                std::snprintf(name, sizeof name, family == 2 ? "qsa%04d" : "qsb%04d", photo);
                q.photo = static_cast<uint8_t>(photo);
                q.chip = placement_crc(name);
            }
            g_quest_of[id] = &q;
        } else if (p[0] == "bit" || p[0] == "octet") {
            Flag &f = g_flags.emplace_back();
            f.mod = p[1];
            f.id = id;
            f.byte = p[0] == "octet";
            g_flag_of[id] = &f;
        }
    }
}

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

} // namespace

void save_ext_install(const std::vector<std::pair<std::string, fs::path>> &mods, RecompFn (*find)(uint32_t)) {
    for (const auto &[id, dir] : mods) g_folder[id] = fs::path(kRoot) / dir.filename();
    read_list();

    hooks_set_owner("yw3_modloader");
    const auto hook = [&](uint32_t addr, RecompFn detour, RecompFn *original) {
        RecompFn f = find(addr);
        if (f && hooks_add(addr, f, detour, original)) return;
        log("extensions : fonction 0x%08x indisponible, une partie du contenu des mods ne sera pas gardee", addr);
    };
    if (!g_quests.empty()) {
        hook(kPhaseRead, phase_read_detour, &g_phase_read);
        hook(kPhaseWrite, phase_write_detour, &g_phase_write);
        hook(kMarkRead, mark_read_detour, &g_mark_read);
        hook(kMarkWrite, mark_write_detour, &g_mark_write);
        hook(kShown, shown_detour, &g_shown);
        hook(kJournal, journal_detour, &g_journal);
        hook(kChip, chip_detour, &g_chip);
    }
    if (!g_flags.empty()) {
        hook(YW3_FLAG_GET, bit_get_detour, &g_bit_get);
        hook(YW3_FLAG_SET, bit_set_detour, &g_bit_set);
        hook(YW3_FLAG_BYTE_GET, byte_get_detour, &g_byte_get);
        hook(YW3_FLAG_BYTE_SET, byte_set_detour, &g_byte_set);
        hook(kByteAdd, byte_add_detour, &g_byte_add);
        hook(kByteShow, byte_show_detour, &g_byte_show);
    }
    hooks_set_owner("?");
    log("extensions : %zu quete(s) et %zu drapeau(x) de mods", g_quests.size(), g_flags.size());
}

void save_ext_title() { g_title = true; }

void save_ext_tick() {
    if (g_title.exchange(false)) {
        std::lock_guard<std::mutex> lock(g_mutex);
        clear_state();
    }
    if (!g_quests.empty()) settle_all();
}

std::string save_ext_status() {
    size_t open = 0, done = 0;
    for (const Quest &q : g_quests) open += q.phase && q.phase != kFinished, done += q.phase == kFinished;
    std::set<std::string> mods;
    for (const Quest &q : g_quests) mods.insert(q.mod);
    for (const Flag &f : g_flags) mods.insert(f.mod);
    char s[160];
    std::snprintf(s, sizeof s, "%zu quête(s) ajoutée(s) par %zu mod(s) : %zu en cours, %zu finie(s). %zu drapeau(x).",
                  g_quests.size(), mods.size(), open, done, g_flags.size());
    return s;
}

void save_ext_loaded(int slot) {
    if (slot <= 0) return;
    const uint64_t print = save_print(slot);
    uint32_t tracked[2] = {};
    g_title = false; // vidé juste en dessous
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        clear_state();
        // le chargeur a son propre fichier : quelle partie est dans cette place
        const std::vector<Version> own = read_versions(slot_file(kRoot, slot));
        if (const Version *v = pick(own, print, 0)) g_game = v->game;
        for (const auto &[mod, dir] : g_folder) {
            const std::vector<Version> versions = read_versions(slot_file(dir, slot));
            if (versions.empty()) continue;
            const Version *v = pick(versions, print, g_game);
            if (!v) {
                log("extensions : %s, partie %d : le fichier vient d'une autre partie, ignore", mod.c_str(), slot);
                continue;
            }
            apply_lines(mod, v->lines, tracked);
            log("extensions : %s, partie %d : %zu ligne(s) du %s%s", mod.c_str(), slot, v->lines.size(), v->date.c_str(),
                v->print == print ? "" : " (la partie a ete enregistree sans ce mod depuis)");
        }
    }
    if (!g_quests.empty()) settle_all(); // les bons numéros avant que le jeu relise les étapes
    if (const uint32_t save = quest_save())
        for (int i = 0; i < 2; ++i)
            if (tracked[i]) mem_write(save + kTracked[i], tracked[i]);
}

// Pendant que le jeu écrit, la quête suivie ne doit pas être celle d'un mod : il ne la connaîtrait plus sans lui.
void save_ext_before_write() {
    save_ext_tick(); // écran titre pas encore traité
    const uint32_t save = quest_save();
    std::lock_guard<std::mutex> lock(g_mutex);
    for (int i = 0; i < 2; ++i) {
        g_hidden[i] = save ? mem_read(save + kTracked[i]) : 0;
        if (!g_quest_of.contains(g_hidden[i])) g_hidden[i] = 0;
        if (g_hidden[i]) mem_write(save + kTracked[i], 0);
    }
    if (!g_game) g_game = random_id(); // première sauvegarde d'une nouvelle partie
    g_photo = state_lines();
    g_photo_game = g_game;
    g_has_photo = true;
    g_photo_slot = 0;
    g_photo_print = 0;
    g_times = game_times();
}

void save_ext_after_write() {
    const uint32_t save = quest_save();
    std::vector<int> changed;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (int i = 0; i < 2; ++i) {
            if (g_hidden[i] && save) mem_write(save + kTracked[i], g_hidden[i]);
            g_hidden[i] = 0;
        }
        const std::vector<fs::file_time_type> now = game_times();
        for (int slot = 1; slot <= kSlots; ++slot)
            if (now[static_cast<size_t>(slot)] != g_times[static_cast<size_t>(slot)]) changed.push_back(slot);
    }
    // déjà sur le disque : tout de suite, le joueur peut fermer le jeu. Sinon la surveillance du dossier
    // s'en charge (game_thread.cpp), et repasse de toute façon quand l'écriture est vraiment finie.
    if (changed.size() == 1) save_ext_written(changed[0]);
}

void save_ext_written(int slot) {
    if (slot <= 0) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    // un fichier changé sans que le jeu enregistre (copie, sauvegarde remise à la main) : rien à y mettre
    if (!g_has_photo || (g_photo_slot && g_photo_slot != slot)) return;
    g_photo_slot = slot;
    const uint64_t print = save_print(slot);
    const uint64_t before = g_photo_print; // même photo, notée avant que game<N>.yw soit complet : remplacée
    if (!print || print == before) return;
    g_photo_print = print;
    const std::string date = now_text();

    const auto save = [&](const fs::path &dir, const std::string &mod, const Lines &lines) {
        const fs::path file = slot_file(dir, slot);
        std::vector<Version> versions = read_versions(file);
        if (lines.empty() && versions.empty() && mod != "*") return; // ce mod n'a jamais rien eu à garder ici
        std::erase_if(versions, [&](const Version &v) { return v.print == print || (before && v.print == before); });
        versions.insert(versions.begin(), {print, g_photo_game, date, lines});
        if (versions.size() > kVersions) versions.resize(kVersions);
        if (!write_versions(file, mod == "*" ? "(chargeur)" : mod, slot, versions))
            log("extensions : impossible d'ecrire %s", file.string().c_str());
        else if (mod != "*") log("extensions : %s, partie %d : %zu ligne(s) gardee(s)", mod.c_str(), slot, lines.size());
    };
    // rien à garder pour personne : pas de fichiers
    std::error_code ec;
    if (g_photo.empty() && !fs::exists(kRoot, ec)) return;
    save(kRoot, "*", {});
    for (const auto &[mod, dir] : g_folder) {
        const auto it = g_photo.find(mod);
        save(dir, mod, it != g_photo.end() ? it->second : Lines{});
    }
}

// --- API ------------------------------------------------------------------------------------------------------
int api_quest_get(uint32_t quest) {
    return api_on_game_thread() ? static_cast<int>(api_game_call(YW3_QUEST_PHASE_GET, quest, 0, 0, 0) & 0xff) : 0;
}

__attribute__((noinline)) int api_quest_set(uint32_t quest, uint32_t phase) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (phase > kFinished) return log("[%s] quest_set : etape %u refusee (0 a 255)", mod.c_str(), phase), 0;
    const auto work = [mod, quest, phase] {
        api_game_call(YW3_QUEST_PHASE_SET, quest, phase, 1, 1);
        log("[%s] quete 0x%08x : etape %u demandee, %d maintenant", mod.c_str(), quest, phase, api_quest_get(quest));
    };
    if (api_on_game_thread()) work();
    else game_thread_post(work);
    return 1;
}

__attribute__((noinline)) int api_save_get(const char *key, char *out, int size) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (out && size > 0) out[0] = 0;
    if (!key || !*key) return -1;
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto lines = g_data.find(mod);
    if (lines == g_data.end()) return -1;
    const auto it = lines->second.find("donnee " + escape(key));
    if (it == lines->second.end()) return -1;
    const std::string value = unescape(it->second);
    if (out && size > 0) std::snprintf(out, static_cast<size_t>(size), "%s", value.c_str());
    return static_cast<int>(value.size());
}

__attribute__((noinline)) int api_save_set(const char *key, const char *value) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!key || !*key || mod == "?") return 0;
    std::lock_guard<std::mutex> lock(g_mutex);
    const std::string line = "donnee " + escape(key);
    if (value) g_data[mod][line] = escape(value);
    else if (const auto it = g_data.find(mod); it != g_data.end()) {
        it->second.erase(line);
        if (it->second.empty()) g_data.erase(it);
    }
    return 1;
}
