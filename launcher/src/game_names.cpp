#include "gameNames.h"

#include "assets/rom_assets.h"
#include "cfgBin.h"
#include "logger.h"

#include <cstdlib>
#include <cstring>
#include <map>
#include <set>

std::string normalize_name(const std::string &s) {
    static const char latin[] = "aaaaaa*ceeeeiiiidnooooo*ouuuuy**"; // U+00C0 à U+00DF (minuscules : + 0x20)
    std::string out;
    const auto sep = [&] { if (!out.empty() && out.back() != '_') out += '_'; };
    for (size_t i = 0; i < s.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        const unsigned char d = i + 1 < s.size() ? static_cast<unsigned char>(s[i + 1]) : 0;
        if (c == '<') { // balise du jeu
            const size_t end = s.find('>', i);
            if (end == std::string::npos) sep();
            else i = end;
        } else if (c == 0xC3 && d >= 0x80 && d <= 0xBF) {
            ++i;
            if (d == 0x86 || d == 0xA6) out += "ae";
            else if (d == 0x9F) out += "ss";
            else if (const char l = latin[(d - 0x80) & 0x1F]; l != '*') out += l;
            else sep();
        } else if (c == 0xC5 && (d == 0x92 || d == 0x93)) {
            ++i;
            out += "oe";
        } else if (c == 0xC2 || (c == 0xE2 && d == 0x80)) { // ponctuation : espace insécable, ’, –, …
            i += c == 0xC2 ? 1 : 2;
            sep();
        } else if (c >= 0x80 || (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z')) out += static_cast<char>(c);
        else if (c >= 'A' && c <= 'Z') out += static_cast<char>(c + 0x20);
        else sep();
    }
    while (!out.empty() && out.back() == '_') out.pop_back();
    return out;
}

namespace {

// Une sorte de nom : où sont les fiches, et leurs colonnes.
struct Kind {
    const char *prefix;
    const char *table;     // début du chemin (la suite est un numéro de version)
    size_t min_columns;    // écarte les autres lignes du fichier
    int name_col, desc_col;
    const char *name_table, *desc_table;
    std::vector<const char *> rows; // noms des lignes ; vide = toutes celles qui ont min_columns
};

const Kind kKinds[] = {
    {"item:", "data/res/item/item_config_", 15, 1, 14, "item", "item", {}},
    {"base:", "data/res/character/chara_base_", 11, 4, 10, "chara", "chara_desc", {"CHARA_BASE_YOKAI_INFO", "CHARA_BASE_INFO"}},
    {"yokai:", "data/res/character/chara_param_", 2, 4, 10, "chara", "chara_desc", {"CHARA_PARAM_INFO"}}, // par sa base
    {"skill:", "data/res/skill/skill_config_", 5, 3, 4, "skill", "skill_desc", {"SKILL_CONFIG_INFO"}},
    {"ability:", "data/res/skill/chara_ability_", 4, 1, 2, "chara_ability", "chara_ability", {"CHARA_ABILITY_CONFIG_INFO"}},
};
constexpr size_t kBase = 1, kYokai = 2;

using Index = std::map<std::string, std::vector<GameName>>; // nom normalisé -> fiches, dans l'ordre du jeu

bool load(const std::string &path, CfgBin &cfg) {
    Bytes data;
    std::string why;
    return rom_file(path.c_str(), data) && cfg.read(data.data(), data.size(), why);
}

bool load_table(const char *prefix, CfgBin &cfg) {
    std::vector<RomEntry> files;
    rom_list(prefix, files);
    for (const RomEntry &f : files) {
        const char *version = f.path.c_str() + std::strlen(prefix);
        if (*version >= '0' && *version <= '9' && f.path.ends_with(".cfg.bin")) return load(f.path, cfg);
    }
    return false;
}

bool row_wanted(const Kind &k, const CfgRow &r) {
    if (r.values.size() < k.min_columns || r.type(0) != CfgBin::kInt) return false;
    if (k.rows.empty()) return true;
    for (const char *n : k.rows)
        if (r.key == crc32_text(n)) return true;
    return false;
}

const Index &index_of(size_t kind) {
    static Index cache[std::size(kKinds)];
    static bool done[std::size(kKinds)];
    Index &out = cache[kind];
    if (done[kind]) return out;
    done[kind] = true;
    const Kind &k = kKinds[kind];

    CfgBin table;
    if (!load_table(k.table, table)) {
        log("patchs : noms : %s introuvable dans la ROM", k.table);
        return out;
    }
    std::vector<GameName> cards;
    if (kind == kYokai) { // la fiche ne connaît que sa base : le nom est dans chara_base
        CfgBin bases;
        std::map<uint32_t, const CfgRow *> by_id;
        if (load_table(kKinds[kBase].table, bases))
            for (const CfgRow &r : bases.rows)
                if (r.key == crc32_text("CHARA_BASE_YOKAI_INFO") && r.values.size() > 10) by_id.emplace(r.values[0], &r);
        for (const CfgRow &r : table.rows) {
            if (!row_wanted(k, r)) continue;
            if (const auto b = by_id.find(r.values[1]); b != by_id.end())
                cards.push_back({r.values[0], b->second->values[4], b->second->values[10], k.name_table, k.desc_table});
        }
    } else {
        for (const CfgRow &r : table.rows) {
            if (!row_wanted(k, r)) continue;
            // les personnages (CHARA_BASE_INFO) n'ont pas de description
            const bool person = kind == kBase && r.key == crc32_text("CHARA_BASE_INFO");
            cards.push_back({r.values[0], r.values[static_cast<size_t>(k.name_col)],
                             person ? 0 : r.values[static_cast<size_t>(k.desc_col)], k.name_table, k.desc_table});
        }
    }
    for (const std::string &lang : game_languages()) {
        CfgBin texts;
        if (!load("data/res/text/" + std::string(k.name_table) + "_text_" + lang + ".cfg.bin", texts)) continue;
        std::map<uint32_t, std::string> nouns;
        const uint32_t noun = crc32_text("NOUN_INFO");
        for (const CfgRow &r : texts.rows)
            if (r.key == noun && r.values.size() > 5) nouns.emplace(r.values[0], normalize_name(texts.text(r.values[5])));
        for (const GameName &c : cards) {
            const auto n = nouns.find(c.name_text);
            if (n == nouns.end() || n->second.empty()) continue;
            auto &list = out[n->second];
            bool known = false; // même fiche, même nom dans une autre langue
            for (const GameName &g : list) known |= g.id == c.id;
            if (!known) list.push_back(c);
        }
    }
    return out;
}

const Kind *kind_of(const std::string &ref) {
    for (const Kind &k : kKinds)
        if (ref.starts_with(k.prefix)) return &k;
    return nullptr;
}

} // namespace

bool is_game_name(const std::string &ref) { return kind_of(ref) != nullptr; }

bool find_game_name(const std::string &ref, GameName &out, std::string &why) {
    const Kind *k = kind_of(ref);
    if (!k) return why = "« " + ref + " » : préfixe inconnu", false;
    std::string name = ref.substr(std::strlen(k->prefix));
    size_t nth = 0;
    if (const size_t hash = name.rfind('#'); hash != std::string::npos) {
        nth = std::strtoul(name.c_str() + hash + 1, nullptr, 10);
        if (nth) name.resize(hash);
    }
    const std::string key = normalize_name(name);
    const Index &index = index_of(static_cast<size_t>(k - kKinds));
    const auto it = index.find(key);
    if (it == index.end()) {
        why = "« " + ref + " » : nom inconnu dans le jeu";
        int shown = 0;
        for (const auto &[n, list] : index)
            if (!key.empty() && n.find(key) != std::string::npos && shown < 4) why += (shown++ ? ", " : " (proches : ") + n;
        if (shown) why += ")";
        return false;
    }
    if (nth > it->second.size()) {
        why = "« " + ref + " » : il n'y a que " + std::to_string(it->second.size()) + " fiche(s) de ce nom";
        return false;
    }
    out = it->second[nth ? nth - 1 : 0];
    static std::set<std::string> told;
    if (!nth && it->second.size() > 1 && told.insert(k->prefix + key).second) {
        std::string ids;
        for (size_t i = 0; i < it->second.size() && i < 8; ++i) {
            char one[32];
            std::snprintf(one, sizeof one, "%s#%zu = 0x%08x", i ? ", " : "", i + 1, it->second[i].id);
            ids += one;
        }
        log("patchs : « %s » : %zu fiches de ce nom, la première est prise (%s)", ref.c_str(), it->second.size(), ids.c_str());
    }
    return true;
}

bool find_item_icon(uint32_t item, int &x, int &y) {
    static CfgBin table;
    static const bool loaded = load_table(kKinds[0].table, table);
    if (!loaded) return false;
    for (const CfgRow &r : table.rows)
        if (r.values.size() >= kKinds[0].min_columns && r.values[0] == item)
            return x = static_cast<int>(r.values[12]), y = static_cast<int>(r.values[13]), true;
    return false;
}

const std::vector<std::string> &game_languages() {
    static std::vector<std::string> langs;
    static bool done;
    if (done) return langs;
    done = true;
    const std::string prefix = "data/res/text/item_text_", suffix = ".cfg.bin";
    std::vector<RomEntry> files;
    rom_list(prefix.c_str(), files);
    std::set<std::string> found;
    for (const RomEntry &f : files)
        if (f.path.ends_with(suffix) && f.path.size() > prefix.size() + suffix.size())
            found.insert(f.path.substr(prefix.size(), f.path.size() - prefix.size() - suffix.size()));
    langs.assign(found.begin(), found.end());
    return langs;
}
