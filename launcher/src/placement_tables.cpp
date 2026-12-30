#include "placementTables.h"

#include "assets/rom_assets.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>

namespace {

constexpr uint32_t kNone = 0xFFFFFFFFu;
constexpr uint32_t kMapPeople = 272; // f_005335b4 ne regarde pas plus loin (liste de taille fixe)
constexpr int kChestFlags = 39; // numéros de coffre du jeu : 0 à 38, propres à chaque carte

uint32_t bits(float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    return u;
}

float real(const CfgRow &r, size_t col) {
    if (r.type(col) == CfgBin::kFloat) {
        float f;
        std::memcpy(&f, &r.values[col], 4);
        return f;
    }
    return static_cast<float>(static_cast<int32_t>(r.values[col]));
}

void set_type(CfgRow &r, size_t col, uint8_t type) {
    const int at = static_cast<int>(col % 4 * 2);
    r.types[col / 4] = static_cast<uint8_t>((r.types[col / 4] & ~(3 << at)) | type << at);
}

void set_real(CfgRow &r, size_t col, float v) { // une colonne entière devient flottante : le jeu lit les deux
    set_type(r, col, CfgBin::kFloat);
    r.values[col] = bits(v);
}

// types : "i" entier, "f" flottant, "t" texte
CfgRow make(const char *name, const char *types, std::vector<uint32_t> values) {
    CfgRow r;
    r.key = crc32_text(name);
    r.values = std::move(values);
    r.types.resize((r.values.size() + 3) / 4, 0);
    for (size_t c = 0; c < r.values.size(); ++c)
        set_type(r, c, types[c] == 'i' ? CfgBin::kInt : types[c] == 'f' ? CfgBin::kFloat : CfgBin::kText);
    return r;
}

bool has(const CfgBin &cfg, const char *name, size_t cols, size_t &first) {
    const uint32_t key = crc32_text(name);
    for (first = 0; first < cfg.rows.size(); ++first)
        if (cfg.rows[first].key == key && cfg.rows[first].values.size() >= cols) return true;
    return false;
}

uint32_t rows_named(const CfgBin &cfg, const char *name) {
    const uint32_t key = crc32_text(name);
    return static_cast<uint32_t>(std::count_if(cfg.rows.begin(), cfg.rows.end(), [&](const CfgRow &r) { return r.key == key; }));
}

// Ajoute l'élément à la fin de la liste `list_name`.
bool append(CfgBin &cfg, const char *list_name, std::vector<CfgRow> element, PatchTrack &track, std::string &why) {
    CfgBin::List l;
    if (!cfg.list_named(list_name, l)) return why = std::string("pas de liste ") + list_name, false;
    // une liste vide du jeu : le nom de ses lignes n'est pas dans le fichier (TALK_SELECT, souvent)
    if (!rows_named(cfg, list_name) && !cfg.add_names({list_name})) return why = "table des noms de lignes inconnue", false;
    for (CfgRow &r : element) track.adopt(r);
    cfg.insert(l.end, element);
    return true;
}

// Les textes d'une carte n'ont pas toujours les deux listes : NOUN_INFO manque souvent, TEXT_INFO parfois.
bool need_list(CfgBin &cfg, const char *list_name, PatchTrack &track, std::string &why) {
    CfgBin::List l;
    if (cfg.list_named(list_name, l)) return true;
    if (!cfg.add_list(list_name)) return why = "table des noms de lignes inconnue", false;
    track.adopt(cfg.rows[cfg.rows.size() - 2]), track.adopt(cfg.rows.back());
    return true;
}

std::string base64(const std::vector<uint8_t> &b) {
    static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string s;
    for (size_t i = 0; i < b.size(); i += 3) {
        const uint32_t v = b[i] << 16 | (i + 1 < b.size() ? b[i + 1] << 8 : 0) | (i + 2 < b.size() ? b[i + 2] : 0);
        s += digits[v >> 18], s += digits[v >> 12 & 63];
        s += i + 1 < b.size() ? digits[v >> 6 & 63] : '=';
        s += i + 2 < b.size() ? digits[v & 63] : '=';
    }
    return s;
}

// CExpression « RunTrigger(id) », ou « RunTrigger(id) == 1 » : le chargeur y répond pour nos identifiants.
std::string run_trigger(uint32_t id, bool test) {
    std::vector<uint8_t> b = {0, 0, 0, 0, 0x12, 0x02, 0x35, 0x69, 0x84, 0xE3, 0xAF, 0x00, 0x0A, 0x01, 0x28, 0x00, 0x06, 0x02, 0x34};
    for (int s = 24; s >= 0; s -= 8) b.push_back(static_cast<uint8_t>(id >> s));
    if (test) {
        b[4] = 0x18, b[5] = 0x05;
        b.insert(b.end(), {0x32, 0, 0, 0, 1, 0x78});
    }
    return base64(b);
}

std::string npc_file(const Placement &p) {
    char s[24];
    std::snprintf(s, sizeof s, "mod_%08x", p.key_of("personnage"));
    return s;
}

// Une réplique dans les tables : une étape « dialogue », ou ce qui se dit quand l'enchaînement est fini.
struct Say {
    std::string key;                       // de ses textes
    std::vector<std::string> pages;
    const PlacementStep *step = nullptr;   // nullptr : la réplique par défaut
};

std::vector<Say> says(const Placement &p) {
    std::vector<Say> out;
    for (const PlacementStep &s : p.steps)
        if (s.kind == PlacementStep::talk) out.push_back({"texte/" + s.name + "/", s.pages, &s});
    // rien à dire de particulier (enchaînement fini, ou chargeur occupé) : « apres », sinon le premier dialogue
    if (!out.empty() && (p.chained() || !p.after.empty())) out.push_back({"apres/", p.after.empty() ? out[0].pages : p.after, nullptr});
    return out;
}

std::string choice_text(const Placement &p, const PlacementStep &s) { // "sysmes-sel-0001" : « Oui », « Non »
    return "sysmes-sel-" + std::to_string(p.choice_number(s));
}

std::string game_text(const std::string &s) { // le jeu écrit les retours à la ligne « \n » en toutes lettres
    std::string out;
    for (const char c : s) {
        if (c == '\n') out += "\\n";
        else if (c != '\r') out += c;
    }
    return out;
}

std::string base_name(const std::string &file) { return file.substr(file.find_last_of('/') + 1); }
bool contains(const std::string &s, const char *part) { return s.find(part) != std::string::npos; }

// --- personnages ------------------------------------------------------------------------------------
int npc_set(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    const uint32_t id = p.key_of("personnage"), appear = rows_named(cfg, "NPC_APPEAR");
    // genre 3 : Yo-kai, 2 : humain (les plus courants parmi ceux du jeu à qui l'on parle)
    size_t model;
    uint32_t type = 3;
    if (!has(cfg, "NPC_BASE", 11, model)) return why = "table des personnages inconnue", -1;
    if (placement_is_human(p.who)) type = 2;
    if (p.kind == Placement::npc && rows_named(cfg, "NPC_PRESET") >= kMapPeople)
        return why = "cette carte a déjà tous les personnages que le jeu sait traiter (" + std::to_string(kMapPeople) + ")", -1;
    if (!append(cfg, "NPC_BASE",
                {make("NPC_BASE", "iiiiiiiiiii",
                      {id, p.name.empty() || !p.talks() ? 0 : p.key_of("nom"), p.who, 0, type, 0, 0, 0, 0, 0, p.talks() && p.kind == Placement::npc ? 1u : 0u})}, track, why))
        return -1;
    if (p.kind == Placement::zone) return 1; // il parle sans être sur la carte, comme certains du jeu
    if (!append(cfg, "NPC_PRESET", {make("NPC_PRESET", "iii", {id, appear, 1})}, track, why))
        return -1;
    const bool hides = p.vanish && p.can_finish();
    const uint32_t file = cfg.add_text(npc_file(p)), cond = hides ? cfg.add_text(run_trigger(p.visible_key(), true)) : 0;
    if (!append(cfg, "NPC_APPEAR", {make("NPC_APPEAR", hides ? "tiitiii" : "tiiiiii", {file, kNone, kNone, cond, kNone, 0, kNone})}, track, why))
        return -1;
    return 3;
}

// Une TALK_CONFIG par réplique ; le jeu prend la première dont la condition est vraie. À la fin, le chargeur est
// prévenu par l'action de la réplique, ou par celle de la réponse choisie (TALK_SELECT).
int npc_talk(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    const std::vector<Say> all = says(p);
    const bool chained = p.chained();
    const uint32_t config = rows_named(cfg, "TALK_CONFIG");
    if (!append(cfg, "TALK_INFO", {make("TALK_INFO", "iii", {p.speaker_key(), config, static_cast<uint32_t>(all.size())})}, track, why)) return -1;
    int added = 1;
    for (const Say &say : all) {
        const uint32_t page = rows_named(cfg, "TALK_PAGE"), count = static_cast<uint32_t>(say.pages.size());
        const PlacementStep *s = chained ? say.step : nullptr;
        const uint32_t answers = s ? static_cast<uint32_t>(s->choices.size()) : 0;
        uint32_t select = 0;
        if (answers) {
            if (!need_list(cfg, "TALK_SELECT", track, why)) return -1;
            select = rows_named(cfg, "TALK_SELECT");
            for (uint32_t i = 0; i < answers; ++i, ++added)
                if (!append(cfg, "TALK_SELECT", {make("TALK_SELECT", "iiit", {2, page, 0, cfg.add_text(run_trigger(p.end_key(*s, i), false))})}, track, why)) return -1;
        }
        const uint32_t when = s ? cfg.add_text(run_trigger(p.say_key(*s), true)) : 0;
        const uint32_t then = s && !answers ? cfg.add_text(run_trigger(p.end_key(*s, 0), false)) : 0;
        if (!append(cfg, "TALK_CONFIG", {make("TALK_CONFIG", !s ? "iiiiiiiiii" : answers ? "iiiiiiiiti" : "iiiiiiiitt",
                                              {1, s ? static_cast<uint32_t>(p.icon_of(*s)) : 0, page, count, select, answers, kNone, kNone, when, then})}, track, why))
            return -1;
        ++added;
        for (uint32_t i = 0; i < count; ++i, ++added)
            if (!append(cfg, "TALK_PAGE", {make("TALK_PAGE", "ii", {p.key_of(say.key + std::to_string(i)), kNone})}, track, why)) return -1;
    }
    return added;
}

int npc_text(CfgBin &cfg, const std::string &file, const Placement &p, PatchTrack &track, std::string &why) {
    const bool speakers = contains(file, "_npc_text_map_");
    int added = 0;
    if (!speakers && !need_list(cfg, "TEXT_INFO", track, why)) return -1;
    for (const Say &say : says(p))
        for (size_t i = 0; i < say.pages.size(); ++i, ++added) {
            const uint32_t id = p.key_of(say.key + std::to_string(i));
            std::string shown = game_text(say.pages[i]);
            if (say.step && !say.step->choices.empty() && i + 1 == say.pages.size()) // B : la dernière réponse
                shown += "<SEL" + std::to_string(p.choice_number(*say.step)) + "/1/" + std::to_string(say.step->choices.size()) + ">";
            if (speakers ? !append(cfg, "TEXT_WASHA_MAP", {make("TEXT_WASHA_MAP", "iiiiii", {id, 0, p.speaker_key(), 0, kNone, 0})}, track, why)
                         : !append(cfg, "TEXT_INFO", {make("TEXT_INFO", "iiti", {id, 0, cfg.add_text(shown), 0})}, track, why))
                return -1;
        }
    if (!speakers && !p.name.empty()) {
        if (!need_list(cfg, "NOUN_INFO", track, why)) return -1;
        const uint32_t n = cfg.add_text(p.name);
        if (!append(cfg, "NOUN_INFO", {make("NOUN_INFO", "iittttttttiiii", {p.key_of("nom"), 0, kNone, kNone, kNone, n, kNone, kNone, kNone, kNone, 0, 0, 0, 0})}, track, why))
            return -1;
        ++added;
    }
    return added;
}

int choice_texts(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    int added = 0;
    for (const PlacementStep &s : p.steps)
        for (size_t i = 0; i < s.choices.size(); ++i, ++added)
            if (!append(cfg, "TEXT_INFO", {make("TEXT_INFO", "iit", {crc32_text(choice_text(p, s).c_str()), static_cast<uint32_t>(i), cfg.add_text(game_text(s.choices[i]))})}, track, why))
                return -1;
    return added;
}

// --- coffres ----------------------------------------------------------------------------------------
constexpr float kPi = 3.14159265f;

int chest_position(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    // pas une liste X_BEGIN / X_END : SHAPE_DATA_COUNT [n], puis n lignes
    size_t count, first;
    if (!has(cfg, "SHAPE_DATA_COUNT", 1, count) || !has(cfg, "SHAPE_DATA_ITEM", 9, first)) return why = "pas de positions à prendre pour modèle", -1;
    size_t end = first;
    while (end < cfg.rows.size() && cfg.rows[end].key == cfg.rows[first].key) ++end;
    CfgRow r = make("SHAPE_DATA_ITEM", "iffffiiii", {p.key_of("position"), bits(p.x), bits(p.y), bits(p.z), bits(p.angle * kPi / 180), 2, 10, 16, 0});
    track.adopt(r);
    cfg.rows.insert(cfg.rows.begin() + static_cast<std::ptrdiff_t>(end), r);
    ++cfg.rows[count].values[0];
    return 1;
}

int chest_point(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    std::set<uint32_t> used;
    const uint32_t key = crc32_text("OP_TBOX_POINT");
    for (const CfgRow &r : cfg.rows)
        if (r.key == key && r.values.size() >= 7) used.insert(r.values[6]);
    uint32_t flag = 0;
    while (used.count(flag)) ++flag;
    if (flag >= kChestFlags) return why = "cette carte a déjà tous les coffres que le jeu sait retenir (" + std::to_string(kChestFlags) + ")", -1;
    const uint32_t at = p.key_of("position");
    return append(cfg, "OP_TBOX_POINT", {make("OP_TBOX_POINT", "iiiiiii", {at, at, 0, 2, p.key_of("contenu"), 0, flag})}, track, why) ? 1 : -1;
}

int chest_reward(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    return append(cfg, "REWARD_INFO",
                  {make("REWARD_INFO", "i", {p.key_of("contenu")}), make("REWARD_INFO_DATA_LIST_BEG", "i", {1}),
                   make("REWARD_INFO_DATA", "iiiiii", {1, p.item, 0, static_cast<uint32_t>(p.count), 100, 0}),
                   make("REWARD_INFO_DATA_LIST_END", "", {})}, track, why) ? 1 : -1;
}

// --- déplacements -----------------------------------------------------------------------------------
bool target_is_position(const Placement &p) { return p.target.starts_with("0x"); }

int move_rows(CfgBin &cfg, const Placement &p, PatchTrack &track, std::string &why) {
    int moved = 0;
    if (target_is_position(p)) {
        const uint32_t id = static_cast<uint32_t>(std::strtoul(p.target.c_str() + 2, nullptr, 16));
        const uint32_t shape = crc32_text("SHAPE_DATA_ITEM"), point = crc32_text("POINT_DATA_ITEM");
        for (CfgRow &r : cfg.rows) {
            if ((r.key != shape && r.key != point) || r.values.size() < 5 || r.values[0] != id) continue;
            set_real(r, 1, p.x), set_real(r, 2, p.y), set_real(r, 3, p.z);
            if (p.turned) set_real(r, 4, p.angle * kPi / 180);
            for (size_t c = 1; c <= (p.turned ? 4u : 3u); ++c) track.wrote(r, c, false);
            ++moved;
        }
        if (!moved) why = "position " + p.target + " introuvable";
        return moved ? moved : -1;
    }
    // un personnage : tout son trajet se décale avec son premier point
    float dx = 0, dy = 0, dz = 0;
    const uint32_t key = crc32_text("POINT");
    for (CfgRow &r : cfg.rows) {
        if (r.key != key || r.values.size() < 3) continue; // parfois sans angle
        if (!moved) dx = p.x - real(r, 0), dy = p.y - real(r, 1), dz = p.z - real(r, 2);
        const float to[3] = {real(r, 0) + dx, real(r, 1) + dy, real(r, 2) + dz};
        for (size_t c = 0; c < 3; ++c) set_real(r, c, to[c]), track.wrote(r, c, false);
        if (!moved && p.turned && r.values.size() > 3) set_real(r, 3, p.angle), track.wrote(r, 3, false);
        ++moved;
    }
    if (!moved) why = "aucun point";
    return moved ? moved : -1;
}

bool in_rom(const std::string &path) {
    std::vector<RomEntry> found;
    rom_list(path.c_str(), found);
    return !found.empty();
}

} // namespace

bool placement_is_human(uint32_t who) {
    static const std::set<uint32_t> humans = [] {
        std::set<uint32_t> ids;
        std::vector<RomEntry> all;
        rom_list("data/res/character/chara_base_0", all);
        const uint32_t key = crc32_text("CHARA_BASE_INFO");
        for (const RomEntry &f : all) {
            Bytes b;
            CfgBin cfg;
            std::string why;
            if (!f.path.ends_with(".cfg.bin") || !rom_file(f.path.c_str(), b) || !cfg.read(b.data(), b.size(), why)) continue;
            for (const CfgRow &r : cfg.rows)
                if (r.key == key && !r.values.empty()) ids.insert(r.values[0]);
        }
        return ids;
    }();
    return humans.count(who) != 0;
}

std::vector<std::pair<std::string, std::string>> placement_files(const Placement &p, std::string &why) {
    const std::string dir = "data/res/map/" + p.map + "/", start = dir + p.map;
    std::vector<std::pair<std::string, std::string>> out;
    const auto need = [&](const std::string &path, const char *what) {
        if (!why.empty()) return;
        if (in_rom(path)) return;
        why = "la carte " + p.map + " n'a pas de " + what + " dans le jeu";
    };
    why.clear();
    switch (p.kind) {
    case Placement::npc:
    case Placement::zone: { // une zone n'a rien dans les tables, sauf si l'on y parle
        const bool talks = p.talks();
        if (p.kind == Placement::npc) {
            need(dir + "npc.pck", "personnages");
            out.emplace_back(dir + "npc.pck", "");
        } else if (!talks) break;
        need(start + "_npc_set_0", "personnages");
        out.emplace_back(start + "_npc_set_0*.cfg.bin", "");
        if (!talks) break;
        need(start + "_npc_talk_0", "dialogues");
        need(start + "_npc_text_a_", "textes de personnages");
        need(start + "_npc_text_map_", "textes de personnages");
        out.insert(out.end(), {{start + "_npc_talk_0*.cfg.bin", ""}, {start + "_npc_text_a_*.cfg.bin", ""}, {start + "_npc_text_b_*.cfg.bin", ""},
                               {start + "_npc_text_c_*.cfg.bin", ""}, {start + "_npc_text_map_*.cfg.bin", ""}});
        if (std::any_of(p.steps.begin(), p.steps.end(), [](const PlacementStep &s) { return !s.choices.empty(); }))
            out.emplace_back("data/res/text/system_text_*.cfg.bin", "");
        break;
    }
    case Placement::chest:
        need(start + ".pck", "coffres");
        out = {{start + ".pck", "*_oneplace_pos_*.cfg.bin"}, {start + ".pck", "*_oneplace_0*.cfg.bin"}, {start + ".pck", "*_tbox_*.cfg.bin"}};
        break;
    case Placement::move:
        if (target_is_position(p)) out = {{start + ".pck", "*_oneplace_pos_*.cfg.bin"}};
        else out = {{dir + "npc.pck", p.target + ".npcbin"}};
        need(out[0].first, "ce fichier");
        break;
    }
    for (const PlacementStep &s : p.steps)
        if (s.kind == PlacementStep::scene && !in_rom("seq/event/" + s.text + ".xq")) why = "étape \"" + s.name + "\" : la scène " + s.text + " n'existe pas";
    if (!why.empty()) out.clear();
    return out;
}

int placement_apply(CfgBin &cfg, const std::string &file, const Placement &p, PatchTrack &track, std::string &why) {
    const std::string f = base_name(file);
    if (p.kind == Placement::move) return move_rows(cfg, p, track, why);
    if (p.kind == Placement::chest)
        return contains(f, "_oneplace_pos_") ? chest_position(cfg, p, track, why)
             : contains(f, "_tbox_") ? chest_reward(cfg, p, track, why) : chest_point(cfg, p, track, why);
    return f.starts_with("system_text_") ? choice_texts(cfg, p, track, why)
         : contains(f, "_npc_set_") ? npc_set(cfg, p, track, why)
         : contains(f, "_npc_talk_") ? npc_talk(cfg, p, track, why) : npc_text(cfg, f, p, track, why);
}

bool placement_add_files(Bytes &pck, const Placement &p, std::string &why) {
    // la fin du fichier vient d'un personnage du jeu ; toutes les lignes sont les nôtres
    for (const std::string &name : xpck_names(pck)) {
        Bytes b;
        CfgBin cfg;
        if (!name.ends_with(".npcbin") || !xpck_find(pck, name, b) || !cfg.read(b.data(), b.size(), why)) continue;
        if (!cfg.add_names({"BASE_STATE", "ROUTE_TYPE", "SET_FLAG", "POINT_MAX", "POINT"})) continue;
        cfg.rows = {make("BASE_STATE", "i", {1}), make("ROUTE_TYPE", "i", {0}), make("SET_FLAG", "ii", {1024, 12}),
                    make("POINT_MAX", "i", {1}), make("POINT", "ffff", {bits(p.x), bits(p.y), bits(p.z), bits(p.angle)})};
        why.clear();
        if (xpck_add(pck, npc_file(p) + ".npcbin", cfg.write())) return true;
        return why = "archive des personnages pleine", false;
    }
    return why = "aucun personnage à prendre pour modèle", false;
}
