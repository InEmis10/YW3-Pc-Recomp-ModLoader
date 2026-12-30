#include "mod_options.h"

#include <algorithm>
#include <cctype>

namespace {

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// "$ma_cle" dans un patch : lettres sans accent, chiffres et _
bool valid_key(const std::string &k) {
    if (k.empty() || std::isdigit(static_cast<unsigned char>(k[0]))) return false;
    return std::all_of(k.begin(), k.end(), [](unsigned char c) { return c == '_' || (c < 0x80 && std::isalnum(c)); });
}

int whole(const Json *j, int def) { return j && j->type == Json::number ? static_cast<int>(j->num) : def; }

bool read_option(const Json &j, ModOption &o, std::string &why) {
    const Json *key = j.get_any_case("Key"), *label = j.get_any_case("Label"), *type = j.get_any_case("Type"),
               *def = j.get_any_case("Default");
    if (!key || !key->is_text() || !valid_key(key->str))
        return why = "\"Key\" : lettres sans accent, chiffres et _ attendus", false;
    o.key = key->str;
    o.label = label && label->is_text() ? label->str : o.key;
    const std::string t = type && type->is_text() ? lower(type->str) : "bool";
    if (t == "bool") {
        o.kind = ModOption::boolean;
        o.def = def && ((def->type == Json::boolean && def->b) || whole(def, 0));
        return true;
    }
    if (t == "int") {
        o.kind = ModOption::integer;
        o.min = whole(j.get_any_case("Min"), 0);
        o.max = whole(j.get_any_case("Max"), 100);
        if (o.min > o.max) std::swap(o.min, o.max);
        o.step = std::max(1, whole(j.get_any_case("Step"), 1));
        o.def = std::clamp(whole(def, o.min), o.min, o.max);
        return true;
    }
    if (t == "choice") {
        o.kind = ModOption::choice;
        if (const Json *c = j.get_any_case("Choices"); c && c->type == Json::list)
            for (const Json &one : c->items)
                if (one.is_text()) o.choices.push_back(one.str);
        if (o.choices.empty()) return why = "option \"" + o.key + "\" : il faut \"Choices\" (liste de textes)", false;
        o.max = static_cast<int>(o.choices.size()) - 1;
        if (def && def->is_text()) {
            const auto it = std::find(o.choices.begin(), o.choices.end(), def->str);
            if (it == o.choices.end()) return why = "option \"" + o.key + "\" : \"Default\" absent de \"Choices\"", false;
            o.def = static_cast<int>(it - o.choices.begin());
        }
        return true;
    }
    return why = "option \"" + o.key + "\" : \"Type\" doit être bool, int ou choice", false;
}

} // namespace

std::vector<ModOption> mod_options(const std::filesystem::path &mod_dir, std::string &why) {
    std::vector<ModOption> out;
    std::error_code ec;
    if (!std::filesystem::exists(mod_dir / L"info.json", ec)) return out;
    Json info;
    if (!json_file(mod_dir / L"info.json", info, why)) return out;
    const Json *list = info.get_any_case("Options");
    if (!list) return out;
    if (list->type != Json::list) return why = "\"Options\" : liste attendue", out;
    for (const Json &j : list->items) {
        ModOption o;
        if (read_option(j, o, why)) out.push_back(std::move(o));
    }
    return out;
}

std::map<std::string, Json> mod_option_values(const std::filesystem::path &mod_dir, const std::vector<ModOption> &options) {
    std::map<std::string, Json> out;
    if (options.empty()) return out;
    Json saved;
    std::string ignored; // pas encore de settings.json : valeurs par défaut
    json_file(mod_dir / L"settings.json", saved, ignored);
    for (const ModOption &o : options) {
        const Json *v = saved.get(o.key.c_str());
        switch (o.kind) {
        case ModOption::boolean:
            out[o.key] = Json::of_bool(v && v->type == Json::boolean ? v->b : o.def != 0);
            break;
        case ModOption::integer: out[o.key] = Json::of_int(std::clamp(whole(v, o.def), o.min, o.max)); break;
        case ModOption::choice: {
            const bool known = v && v->is_text() && std::find(o.choices.begin(), o.choices.end(), v->str) != o.choices.end();
            out[o.key] = Json::of_text(known ? v->str : o.choices[static_cast<size_t>(o.def)]);
        }
        }
    }
    return out;
}
