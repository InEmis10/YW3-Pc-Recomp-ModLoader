#include "addedContent.h"

#include "cfgBin.h"
#include "logger.h"
#include "patchReport.h"
#include "assets/rom_assets.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <map>
#include <set>
#include <utility>

namespace fs = std::filesystem;

namespace {
struct Added {
    std::string mod, kind;
};
std::map<std::pair<std::string, uint32_t>, Added> g_added; // (sorte, identifiant)

const char *kind_of(const std::string &file) {
    if (file.find("/item_config_") != std::string::npos) return "objet";
    if (file.find("/character/chara_param_") != std::string::npos) return "Yo-kai";
    return nullptr;
}

bool quest_table(const std::string &file) { return file.find("/quest_config_") != std::string::npos; }

// --- extensions de sauvegarde ---------------------------------------------------------------------
// Une quête garde son étape dans une case, choisie par sa sorte et son GlobalQuestIndex (un octet). Le jeu a
// 120 cases pour Nathan et 100 pour Hailey, et ignore les numéros plus grands. Les quêtes ajoutées ont toutes
// le même, « inconnue » ; le chargeur leur prête un vrai numéro pendant qu'elles sont en cours
// (loader/src/save_ext.h). Il n'y a donc pas de nombre maximal ici.
constexpr unsigned kUnknownNumber = 255;
constexpr unsigned kLastPlace = 255; // PerQuestTypeIndex : le journal range par ce numéro, puis dans l'ordre de la table
constexpr uint32_t kNathan = 6, kHailey = 10; // QuestType des quêtes secondaires
enum QuestColumn { kId = 0, kType = 1, kPlace = 2, kNumber = 3, kCounter = 4 };

struct Quest {
    std::string mod;
    uint32_t type = 0;
    bool seen = false;    // déjà traitée : la suite ne se dit qu'une fois
    bool refused = false;
    int photo = 0; // numéro de son image, 0 : aucune
};
struct Flag {
    std::string mod;
    bool byte = false;
};
std::map<uint32_t, Quest> g_quests;
std::map<uint32_t, Flag> g_flags;

// Le jeu a-t-il déjà ce drapeau ? (flag_config, dernière version ; seuls les drapeaux de partie sont relus)
bool game_flag(uint32_t id) {
    static const std::set<uint32_t> known = [] {
        std::set<uint32_t> ids;
        std::vector<RomEntry> files;
        rom_list("data/res/sys/flag_config", files);
        const uint32_t key = crc32_text("FLAG_INFO");
        for (const RomEntry &f : files) {
            std::vector<uint8_t> b;
            CfgBin cfg;
            std::string why;
            if (!rom_file(f.path.c_str(), b) || !cfg.read(b.data(), b.size(), why)) continue;
            for (const CfgRow &r : cfg.rows)
                if (r.key == key && r.values.size() > 1) ids.insert(r.values[1]);
        }
        return ids;
    }();
    return known.contains(id);
}

void save_extensions(const fs::path &file) {
    std::error_code ec;
    if (g_quests.empty() && g_flags.empty()) return void(fs::remove(file, ec));
    std::ofstream o(file, std::ios::binary);
    char line[64];
    for (const auto &[id, q] : g_quests) {
        if (!q.seen || q.refused) continue;
        std::snprintf(line, sizeof line, "\t0x%08x\t%u\t%d\n", id, q.type, q.photo);
        o << "quete\t" << q.mod << line;
    }
    for (const auto &[id, f] : g_flags) {
        std::snprintf(line, sizeof line, "\t0x%08x\n", id);
        o << (f.byte ? "octet\t" : "bit\t") << f.mod << line;
    }
    if (!o) log("patchs : impossible d'écrire %s", file.string().c_str());
}

std::string now_name() {
    const std::time_t t = std::time(nullptr);
    char s[32] = "copie";
    if (const std::tm *local = std::localtime(&t)) std::strftime(s, sizeof s, "%Y-%m-%d_%Hh%Mm%S", local);
    return s;
}
} // namespace

void content_clear() {
    g_added.clear();
    g_quests.clear();
    g_flags.clear();
}

void content_added(const std::string &mod, const std::string &file, const std::string &row, uint32_t id) {
    if (quest_table(file)) { // la même table contient aussi les étapes, les récompenses...
        if (row == "QUEST_CONFIG") g_quests[id].mod = mod;
    } else if (const char *kind = kind_of(file)) {
        g_added[{kind, id}] = {mod, kind};
    }
}

bool content_flag(const std::string &at, const std::string &name, uint32_t id, bool byte) {
    if (game_flag(id)) return false;
    const std::string mod = at.substr(0, at.find('/'));
    const auto [it, added] = g_flags.try_emplace(id, Flag{mod, byte});
    const Flag &first = it->second;
    if (added || (first.mod == mod && first.byte == byte)) return true;
    if (first.byte != byte)
        patch_report(PatchNote::error, at, "le drapeau \"%s\" est déjà déclaré dans \"%s\"%s%s : un nom ne sert qu'une fois",
                     name.c_str(), first.byte ? "bytes" : "bits", first.mod == mod ? "" : " par le mod ", first.mod == mod ? "" : first.mod.c_str());
    else { // chacun change la valeur de l'autre : les deux auteurs doivent le savoir
        constexpr const char *what = "le drapeau \"%s\" sert aussi au mod %s : ils partagent sa valeur, gardée par %s. "
                                     "Un nom qui commence par celui du mod évite ça";
        patch_report(PatchNote::warning, at, what, name.c_str(), first.mod.c_str(), first.mod.c_str());
        patch_report(PatchNote::warning, first.mod, what, name.c_str(), mod.c_str(), first.mod.c_str());
    }
    return true;
}

void content_prepare_quests(const std::string &file, std::vector<uint8_t> &data) {
    if (!quest_table(file) || g_quests.empty()) return;
    CfgBin cfg;
    std::string why;
    if (!cfg.read(data.data(), data.size(), why)) return;
    const uint32_t key = crc32_text("QUEST_CONFIG");
    std::set<uint32_t> game_counters; // compteurs des quêtes du jeu
    for (const CfgRow &r : cfg.rows)
        if (r.key == key && r.values.size() > kCounter && !g_quests.contains(r.values[kId])) game_counters.insert(r.values[kCounter]);

    std::map<uint32_t, uint32_t> counters; // compteur -> quête ajoutée qui l'utilise
    for (CfgRow &r : cfg.rows) {
        if (r.key != key || r.values.size() <= kCounter) continue;
        const auto it = g_quests.find(r.values[kId]);
        if (it == g_quests.end()) continue; // une quête du jeu
        const uint32_t id = it->first;
        Quest &q = it->second;
        const bool fresh = !q.seen; // sinon : la même dans une autre version de la table, ou un doublon déjà signalé
        q.seen = true;
        if (fresh) q.type = r.values[kType], q.refused = q.type != kNathan && q.type != kHailey;
        r.values[kNumber] = kUnknownNumber;
        r.values[kPlace] = kLastPlace;
        if (q.refused) {
            if (fresh)
                patch_report(PatchNote::error, q.mod, "quête 0x%08x : type %u refusé, seules les quêtes secondaires s'ajoutent "
                             "(6 pour Nathan, 10 pour Hailey)", id, q.type);
            continue;
        }
        uint32_t &counter = r.values[kCounter];
        if (!counter) continue;
        char name[24];
        if (game_counters.contains(counter)) { // copié avec la ligne : compterait avec la quête du jeu
            std::snprintf(name, sizeof name, "cnt_0x%08x", id);
            counter = crc32_text(name);
        }
        std::snprintf(name, sizeof name, "0x%08x", counter);
        const auto [other, added] = counters.try_emplace(counter, id);
        if (!added && other->second != id && fresh) {
            const std::string &mod = g_quests[other->second].mod;
            constexpr const char *what = "la quête 0x%08x a le même compteur (%s) que la quête 0x%08x%s%s : leurs objectifs avanceraient ensemble";
            patch_report(PatchNote::warning, q.mod, what, id, name, other->second, mod == q.mod ? "" : " du mod ", mod == q.mod ? "" : mod.c_str());
            if (mod != q.mod) patch_report(PatchNote::warning, mod, what, other->second, name, id, " du mod ", q.mod.c_str());
        } else if (fresh) {
            content_flag(q.mod, name, counter, true); // refusé s'il est au jeu : il va alors dans la partie
        }
    }
    data = cfg.write();
}

std::vector<AddedQuest> content_quests() {
    std::vector<AddedQuest> all;
    for (const auto &[id, q] : g_quests)
        if (q.seen && !q.refused) all.push_back({q.mod, id, q.type == kNathan});
    return all;
}

void content_quest_photo(uint32_t id, int number) {
    if (const auto it = g_quests.find(id); it != g_quests.end()) it->second.photo = number;
}

void content_check(const fs::path &mods_dir, const fs::path &game_dir) {
    const fs::path memory = mods_dir / L"yw3_modloader_contenu.txt";
    std::map<std::string, std::map<std::string, int>> lost; // mod -> sorte -> combien
    {
        std::ifstream f(memory, std::ios::binary);
        for (std::string line; std::getline(f, line);) { // "mon_mod<tab>objet<tab>0x9fdc6c02"
            const size_t a = line.find('\t'), b = a == std::string::npos ? a : line.find('\t', a + 1);
            if (b == std::string::npos) continue;
            const std::string kind = line.substr(a + 1, b - a - 1);
            if (kind == "quête") continue; // avant les extensions : plus dans la partie
            const auto id = static_cast<uint32_t>(std::strtoul(line.c_str() + b + 1, nullptr, 16));
            if (!g_added.contains({kind, id})) ++lost[line.substr(0, a)][kind];
        }
    }

    if (!lost.empty()) {
        std::error_code ec;
        const fs::path saves = game_dir / L"Data" / L"games", copy = mods_dir / L"yw3_sauvegardes" / now_name();
        if (fs::is_directory(saves, ec)) {
            fs::create_directories(copy, ec);
            if (!ec) fs::copy(saves, copy, fs::copy_options::recursive, ec);
            if (ec) { // on garde la mémoire : nouvel essai au prochain lancement
                patch_report(PatchNote::warning, kGeneralNote, "copie des sauvegardes impossible (%s)", ec.message().c_str());
                return;
            }
        }
        for (const auto &[mod, kinds] : lost) {
            std::string what;
            for (const auto &[kind, n] : kinds) what += (what.empty() ? "" : ", ") + std::to_string(n) + " " + kind;
            patch_report(PatchNote::warning, mod, "ne fournit plus du contenu qu'il ajoutait (%s) : une partie qui en contient "
                         "peut mal se charger. Copie des sauvegardes : yw3_sauvegardes\\%s", what.c_str(), copy.filename().string().c_str());
            // le mod n'est peut-être plus là : aussi à l'écran, au démarrage
            patch_report(PatchNote::warning, kGeneralNote, "%s : contenu retiré, sauvegardes copiées", mod.c_str());
        }
    }

    save_extensions(mods_dir / L"yw3_modloader_extensions.txt");

    std::error_code ec;
    if (g_added.empty()) return void(fs::remove(memory, ec));
    std::ofstream o(memory, std::ios::binary);
    for (const auto &[key, a] : g_added) {
        char id[16];
        std::snprintf(id, sizeof id, "0x%08x", key.second);
        o << a.mod << '\t' << a.kind << '\t' << id << '\n';
    }
    if (!o) log("patchs : impossible d'écrire %s", memory.string().c_str());
}
