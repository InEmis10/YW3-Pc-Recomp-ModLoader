#include "placements.h"

#include "json.h"

#include <cmath>
#include <cstdlib>
#include <set>

namespace {

float number(const Json &j, const char *key, float fallback) {
    const Json *v = j.get(key);
    return v && v->type == Json::number && std::isfinite(v->num) ? static_cast<float>(v->num) : fallback;
}

std::string text(const Json &j, const char *key) {
    const Json *v = j.get(key);
    return v && v->is_text() ? v->str : "";
}

bool yes(const Json &j, const char *key) {
    const Json *v = j.get(key);
    return v && v->type == Json::boolean && v->b;
}

uint32_t ident(const Json &j, const char *key) {
    const std::string s = text(j, key);
    if (s.starts_with("0x")) return static_cast<uint32_t>(std::strtoul(s.c_str() + 2, nullptr, 16));
    if (s.starts_with("crc:")) return placement_crc(s.substr(4));
    return 0;
}

std::vector<std::string> texts(const Json &j, const char *key) {
    std::vector<std::string> out;
    if (const Json *l = j.get(key); l && l->type == Json::list)
        for (const Json &one : l->items)
            if (one.is_text() && !one.str.empty()) out.push_back(one.str);
    return out;
}

bool scene_name(const std::string &s) { // ev10_2200
    static const char shape[] = "ev00_0000";
    if (s.size() != sizeof shape - 1) return false;
    for (size_t i = 0; i < s.size(); ++i)
        if (shape[i] == '0' ? s[i] < '0' || s[i] > '9' : s[i] != shape[i]) return false;
    return true;
}

// Une étape, ou une ancienne « action » (mêmes champs). Les sorties viennent après.
bool read_step(const Json &j, PlacementStep &s, std::string &why) {
    using S = PlacementStep;
    static const std::pair<const char *, S::Kind> kinds[] = {
        {"dialogue", S::talk}, {"combat", S::battle}, {"scene", S::scene}, {"yokai", S::yokai}, {"objet", S::item}, {"argent", S::money},
        {"teleportation", S::warp}, {"message", S::message}, {"drapeau", S::flag}, {"quete", S::quest},
        {"proposer", S::offer}, {"terminer", S::complete}, {"si", S::test}, {"fin", S::finish}};
    static const std::pair<const char *, S::Test> tests[] = {
        {"objet", S::has_item}, {"argent", S::has_money}, {"drapeau", S::has_flag}, {"yokai", S::has_yokai}, {"quete", S::has_quest}};
    const std::string kind = text(j, "genre"), test = text(j, "test");
    bool found = false;
    for (const auto &[name, k] : kinds)
        if (kind == name) s.kind = k, found = true;
    if (!found) return why = "genre \"" + kind + "\" inconnu", false;
    s.id = s.kind == S::warp ? placement_crc(text(j, "carte")) : ident(j, "id");
    s.count = static_cast<int>(number(j, "nombre", 1));
    s.text = text(j, s.kind == S::scene ? "scene" : "texte");
    s.placed = j.get("x") && j.get("z");
    s.pos[0] = number(j, "x", 0), s.pos[1] = number(j, "y", 0), s.pos[2] = number(j, "z", 0), s.pos[3] = number(j, "angle", 0);
    bool needs_id = s.kind == S::battle || s.kind == S::yokai || s.kind == S::item || s.kind == S::flag || s.kind == S::quest ||
                    s.kind == S::offer || s.kind == S::complete;
    bool positive = s.kind == S::yokai;
    switch (s.kind) {
    case S::talk:
        s.pages = texts(j, "pages");
        if (s.pages.empty()) return why = "il faut \"pages\" (au moins un texte)", false;
        s.icon = static_cast<int>(number(j, "icone", -1));
        if (s.icon < -1 || s.icon > 33) return why = "\"icone\" : de 0 à 33", false; // le jeu en connaît 34
        break;
    case S::warp:
        if (text(j, "carte").empty()) return why = "téléportation sans \"carte\"", false;
        break;
    case S::scene:
        if (!scene_name(s.text)) return why = "\"scene\" : un nom comme \"ev10_2200\"", false;
        break;
    case S::test:
        found = false;
        for (const auto &[name, t] : tests)
            if (test == name) s.what = t, found = true;
        if (!found) return why = "\"test\" : objet, argent, drapeau, yokai ou quete", false;
        needs_id = s.what != S::has_money;
        positive = s.what == S::has_item || s.what == S::has_money || s.what == S::has_quest;
        break;
    default: break;
    }
    if (needs_id && !s.id) return why = "\"" + kind + "\" sans \"id\" (\"0x...\")", false;
    if (positive ? s.count < 1 : s.count == 0 && (s.kind == S::item || s.kind == S::money)) return why = "\"nombre\" : au moins 1", false;
    if ((s.kind == S::quest || (s.kind == S::test && s.what == S::has_quest)) && (s.count < 0 || s.count > 255))
        return why = "\"nombre\" : une étape de quête va de 0 à 255", false;
    return true;
}

bool read_steps(const Json &list, Placement &p, std::string &why) {
    using S = PlacementStep;
    struct Exit { size_t step; std::string to; };
    std::vector<Exit> exits;
    for (const Json &j : list.items) {
        S s;
        s.name = text(j, "nom");
        const std::string at = "étape \"" + s.name + "\" : ";
        if (j.type != Json::object || s.name.empty()) return why = "chaque étape doit avoir un \"nom\"", false;
        for (const S &other : p.steps)
            if (other.name == s.name) return why = at + "nom déjà pris", false;
        if (!read_step(j, s, why)) return why = at + why, false;
        const size_t n = p.steps.size();
        const Json *choices = j.get("choix");
        if (s.kind == S::talk && choices && choices->type == Json::list && !choices->items.empty()) {
            for (const Json &c : choices->items) {
                s.choices.push_back(text(c, "texte"));
                if (s.choices.back().empty()) return why = at + "une réponse est vide", false;
                exits.push_back({n, text(c, "suite")});
            }
            if (s.choices.size() < 2 || s.choices.size() > 5) return why = at + "2 à 5 réponses", false;
        } else if (s.kind == S::battle) {
            exits.push_back({n, text(j, "gagne")}), exits.push_back({n, text(j, "perdu")});
        } else if (s.kind == S::offer) {
            exits.push_back({n, text(j, "accepte")}), exits.push_back({n, text(j, "refuse")});
        } else if (s.kind == S::test) {
            exits.push_back({n, text(j, "oui")}), exits.push_back({n, text(j, "non")});
        } else {
            exits.push_back({n, text(j, "suite")});
        }
        p.steps.push_back(std::move(s));
    }
    if (p.steps.empty()) return why = "\"etapes\" est vide", false;
    for (const Exit &e : exits) {
        int to = -1;
        for (size_t i = 0; i < p.steps.size(); ++i)
            if (p.steps[i].name == e.to) to = static_cast<int>(i);
        if (to < 0 && !e.to.empty()) return why = "étape \"" + p.steps[e.step].name + "\" : la suite \"" + e.to + "\" n'existe pas", false;
        p.steps[e.step].next.push_back(to);
    }
    return true;
}

// "dialogue" + "action" + "une_fois" : la même chose, en étapes.
bool old_steps(const Json &j, Placement &p, std::string &why) {
    using S = PlacementStep;
    const auto add = [&](S s, size_t exits) {
        s.name = std::to_string(p.steps.size() + 1);
        s.next.assign(exits, -1);
        if (!p.steps.empty()) p.steps.back().next[0] = static_cast<int>(p.steps.size());
        p.steps.push_back(std::move(s));
    };
    if (p.kind == Placement::npc) {
        S talk;
        talk.pages = texts(j, "dialogue");
        if (!talk.pages.empty()) add(talk, 1);
    }
    const Json *a = j.get("action");
    if (!a || a->type != Json::object || text(*a, "genre") == "rien") return true;
    S s;
    if (!read_step(*a, s, why)) return why = "action : " + why, false;
    if (s.kind == S::talk || s.kind == S::finish || s.kind == S::test) return why = "action \"" + text(*a, "genre") + "\" inconnue", false;
    if (p.kind == Placement::npc && p.steps.empty()) return why = "un personnage qui a une action doit avoir un \"dialogue\"", false;
    const std::string said = s.kind == S::message ? "" : s.text;
    add(s, s.kind == S::battle || s.kind == S::offer ? 2 : 1);
    if (!said.empty()) {
        S m;
        m.kind = S::message, m.text = said;
        add(m, 1);
    }
    if (yes(j, "une_fois") || p.vanish) {
        S f;
        f.kind = S::finish;
        add(f, 1);
    }
    return true;
}

// Ce qui ne marcherait pas en jeu : un personnage qui n'a rien à dire au départ, un dialogue sur une autre carte.
bool check_steps(const Placement &p, std::string &why) {
    using S = PlacementStep;
    std::set<std::pair<int, bool>> seen;
    std::vector<std::pair<int, bool>> todo = {{0, false}}; // étape, ailleurs
    while (!todo.empty()) {
        const auto [n, away] = todo.back();
        todo.pop_back();
        if (n < 0 || !seen.insert({n, away}).second) continue;
        const S &s = p.steps[static_cast<size_t>(n)];
        if (s.kind == S::talk && away)
            return why = "étape \"" + s.name + "\" : ce dialogue arrive après une téléportation, il ne marche que sur la carte " + p.map, false;
        for (const int to : s.next) todo.push_back({to, s.kind == S::warp ? s.id != placement_crc(p.map) : away});
    }
    if (p.kind != Placement::npc) return p.who || !p.talks() || (why = "un dialogue dans une zone demande \"qui\" parle", false);
    seen.clear();
    todo = {{0, false}};
    while (!todo.empty()) {
        const int n = todo.back().first;
        todo.pop_back();
        if (n < 0 || !seen.insert({n, false}).second) continue;
        const S &s = p.steps[static_cast<size_t>(n)];
        if (s.kind == S::talk) continue;
        if (s.kind != S::test) return why = "un personnage commence par un dialogue (ou des « si » qui y mènent), pas par l'étape \"" + s.name + "\"", false;
        for (const int to : s.next) todo.push_back({to, false});
    }
    return p.talks() || (why = "un personnage doit avoir au moins un dialogue", false);
}

bool read_one(const Json &j, Placement &p, std::string &why) {
    const std::string type = text(j, "type");
    if (type == "personnage") p.kind = Placement::npc;
    else if (type == "zone") p.kind = Placement::zone;
    else if (type == "coffre") p.kind = Placement::chest;
    else if (type == "deplace") p.kind = Placement::move;
    else return why = "type \"" + type + "\" inconnu", false;
    p.id = text(j, "id");
    p.map = text(j, "carte");
    if (p.id.empty()) return why = "il faut un \"id\"", false;
    if (p.map.empty() || p.map.find_first_of("/\\*") != std::string::npos) return why = "il faut une \"carte\", comme \"t101g00\"", false;
    if (!j.get("x") || !j.get("y") || !j.get("z")) return why = "il faut \"x\", \"y\" et \"z\"", false;
    p.x = number(j, "x", 0), p.y = number(j, "y", 0), p.z = number(j, "z", 0);
    p.angle = number(j, "angle", 0);
    p.turned = j.get("angle") != nullptr;
    p.vanish = yes(j, "disparait");
    p.name = text(j, "nom");
    if (p.kind == Placement::npc || p.kind == Placement::zone) {
        p.who = ident(j, "qui");
        p.after = texts(j, "apres");
        const Json *steps = j.get("etapes");
        if (steps && steps->type == Json::list ? !read_steps(*steps, p, why) : !old_steps(j, p, why)) return false;
        if (!p.steps.empty() && !check_steps(p, why)) return false;
    }
    switch (p.kind) {
    case Placement::npc:
        if (!p.who) return why = "il faut \"qui\" (\"0x...\", identifiant dans chara_base)", false;
        break;
    case Placement::zone:
        p.radius = number(j, "rayon", 30);
        p.key = yes(j, "touche");
        if (p.radius <= 0) return why = "\"rayon\" : plus de 0", false;
        if (p.steps.empty()) return why = "une zone doit avoir une \"action\"", false;
        break;
    case Placement::chest:
        p.item = ident(j, "objet");
        p.count = static_cast<int>(number(j, "nombre", 1));
        if (!p.item) return why = "il faut \"objet\" (\"0x...\")", false;
        if (p.count < 1) return why = "\"nombre\" : au moins 1", false;
        break;
    case Placement::move:
        p.target = text(j, "cible");
        if (p.target.empty()) return why = "il faut \"cible\"", false;
        break;
    }
    return true;
}

} // namespace

uint32_t placement_crc(const std::string &s) {
    uint32_t c = 0xFFFFFFFFu;
    for (const char ch : s) {
        c ^= static_cast<uint8_t>(ch);
        for (int k = 0; k < 8; ++k) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0);
    }
    return ~c;
}

bool Placement::talks() const {
    for (const PlacementStep &s : steps)
        if (s.kind == PlacementStep::talk) return true;
    return false;
}

bool Placement::can_finish() const {
    for (const PlacementStep &s : steps)
        if (s.kind == PlacementStep::finish) return true;
    return false;
}

bool Placement::chained() const { return steps.size() > 1 || (steps.size() == 1 && (kind == zone || !steps[0].choices.empty())); }

// La première étape de quête qui suit ce dialogue, de proche en proche : la proposer, ou la faire avancer.
int Placement::icon_of(const PlacementStep &s) const {
    if (s.icon >= 0) return s.icon;
    using S = PlacementStep;
    std::set<int> seen;
    std::vector<int> todo = s.next;
    for (size_t i = 0; i < todo.size(); ++i) {
        const int n = todo[i];
        if (n < 0 || !seen.insert(n).second) continue;
        const S &then = steps[static_cast<size_t>(n)];
        if (then.kind == S::offer || (then.kind == S::quest && then.count <= 2)) return 2;
        if (then.kind == S::complete || then.kind == S::quest) return 3;
        todo.insert(todo.end(), then.next.begin(), then.next.end());
    }
    return 0;
}

uint32_t Placement::key_of(const std::string &what) const { return placement_crc(mod + "/" + id + "/" + what); }

std::vector<Placement> placements_read(const std::filesystem::path &mod_dir, std::vector<std::string> &errors) {
    std::vector<Placement> out;
    const std::filesystem::path file = mod_dir / L"placements.json";
    std::error_code ec;
    if (!std::filesystem::exists(file, ec)) return out;
    const std::u8string name = mod_dir.filename().u8string();
    const std::string mod(name.begin(), name.end()), at = mod + "/placements.json";
    Json doc;
    std::string why;
    if (!json_file(file, doc, why)) return errors.push_back(at + " : illisible : " + why), out;
    const Json *list = doc.get("placements");
    if (!list || list->type != Json::list) return errors.push_back(at + " : il faut \"placements\" (liste)"), out;
    std::set<std::string> seen;
    std::set<int> numbers; // choix de réponses
    for (size_t i = 0; i < list->items.size(); ++i) {
        const Json &j = list->items[i];
        Placement p;
        p.mod = mod;
        if (j.type != Json::object) why = "objet { } attendu";
        else if (read_one(j, p, why)) {
            why.clear();
            if (!seen.insert(p.id).second) why = "\"id\" déjà pris";
            for (const PlacementStep &s : p.steps)
                if (why.empty() && !s.choices.empty() && !numbers.insert(p.choice_number(s)).second)
                    why = "étape \"" + s.name + "\" : donne-lui un autre nom (numéro de choix déjà pris)";
            if (why.empty()) {
                out.push_back(std::move(p));
                continue;
            }
        }
        errors.push_back(at + " " + (p.id.empty() ? "n° " + std::to_string(i + 1) : "\"" + p.id + "\"") + " : " + why);
    }
    return out;
}
