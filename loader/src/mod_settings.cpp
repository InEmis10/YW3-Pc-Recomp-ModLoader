#include "mod_settings.h"
#include "mod_runtime.h"
#include "logger.h"
#include "mod_options.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>

namespace {

struct ModSettings {
    std::filesystem::path dir;                 // dossier du mod (mods de données ; vide : mod de code)
    bool read = false;                         // settings.json déjà lu
    std::map<std::string, std::string> file;   // valeurs lues dans le fichier (texte brut)
    std::vector<Setting> list;                 // dans l'ordre de déclaration
};

std::mutex g_mutex;
std::map<std::string, ModSettings> g_mods;

// --- lecture d'un objet JSON à plat : "clé": texte | nombre | true | false ----------------------------
class FlatJson {
public:
    explicit FlatJson(std::string s) : s_(std::move(s)) {}

    bool parse(std::map<std::string, std::string> &out) {
        ws();
        if (!eat('{')) return false;
        ws();
        if (eat('}')) return true;
        for (;;) {
            std::string key, value;
            ws();
            if (!str(key)) return false;
            ws();
            if (!eat(':')) return false;
            ws();
            if (peek() == '"') {
                if (!str(value)) return false;
            } else {
                while (i_ < s_.size() && s_[i_] != ',' && s_[i_] != '}' && !std::isspace(static_cast<unsigned char>(s_[i_])))
                    value += s_[i_++];
            }
            out[key] = value;
            ws();
            if (eat(',')) continue;
            return eat('}');
        }
    }

private:
    char peek() const { return i_ < s_.size() ? s_[i_] : '\0'; }
    bool eat(char c) { if (peek() != c) return false; ++i_; return true; }
    void ws() { while (i_ < s_.size() && std::isspace(static_cast<unsigned char>(s_[i_]))) ++i_; }
    bool str(std::string &out) {
        if (!eat('"')) return false;
        while (i_ < s_.size()) {
            const char c = s_[i_++];
            if (c == '"') return true;
            if (c == '\\' && i_ < s_.size()) {
                const char e = s_[i_++];
                out += e == 'n' ? '\n' : e == 't' ? '\t' : e;
            } else {
                out += c;
            }
        }
        return false;
    }
    std::string s_;
    size_t i_ = 0;
};

std::string quoted(const std::string &s) {
    std::string out = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') out += '\\';
        if (c == '\n') { out += "\\n"; continue; }
        out += c;
    }
    return out + "\"";
}


std::filesystem::path file_of(const std::string &mod, const ModSettings &ms) {
    return (ms.dir.empty() ? runtime_dir(mod) : ms.dir) / L"settings.json";
}

// à appeler avec g_mutex tenu
ModSettings &mod_settings(const std::string &mod) {
    ModSettings &ms = g_mods[mod];
    if (!ms.read) {
        ms.read = true;
        std::ifstream f(file_of(mod, ms), std::ios::binary);
        if (f) {
            std::stringstream ss;
            ss << f.rdbuf();
            std::string text = ss.str();
            if (text.rfind("\xEF\xBB\xBF", 0) == 0) text.erase(0, 3);
            if (!FlatJson(text).parse(ms.file)) {
                log("[%s] settings.json mal forme : valeurs par defaut", mod.c_str());
                ms.file.clear();
            }
        }
    }
    return ms;
}

std::string to_text(const Setting &s) {
    switch (s.kind) {
    case Setting::boolean: return s.value ? "true" : "false";
    case Setting::integer: return std::to_string(s.value);
    default: return quoted(s.choices.empty() ? "" : s.choices[static_cast<size_t>(s.value)]);
    }
}

// à appeler avec g_mutex tenu. Les clés du fichier que le mod ne déclare pas (ou plus) sont gardées.
void save(const std::string &mod, ModSettings &ms) {
    for (const Setting &s : ms.list) {
        std::string t = to_text(s);
        if (s.kind == Setting::choice) t = t.substr(1, t.size() - 2); // sans guillemets, comme à la lecture
        ms.file[s.key] = t;
    }
    std::ofstream f(file_of(mod, ms), std::ios::binary | std::ios::trunc);
    if (!f) {
        log("[%s] settings.json : ecriture impossible", mod.c_str());
        return;
    }
    f << "{\n";
    size_t n = 0;
    for (const auto &[key, raw] : ms.file) {
        const auto it = std::find_if(ms.list.begin(), ms.list.end(), [&](const Setting &s) { return s.key == key; });
        std::string value;
        if (it != ms.list.end()) value = to_text(*it);
        else if (raw == "true" || raw == "false" || (!raw.empty() && (std::isdigit(static_cast<unsigned char>(raw[0])) || raw[0] == '-')))
            value = raw;
        else value = quoted(raw);
        f << "  " << quoted(key) << ": " << value << (++n < ms.file.size() ? ",\n" : "\n");
    }
    f << "}\n";
}

int clamp_value(const Setting &s, int v) {
    switch (s.kind) {
    case Setting::boolean: return v ? 1 : 0;
    case Setting::integer: return std::clamp(v, s.min, s.max);
    default: return s.choices.empty() ? 0 : std::clamp(v, 0, static_cast<int>(s.choices.size()) - 1);
    }
}

// Déclare (premier appel) ou relit un réglage ; renvoie sa valeur.
int declare(const std::string &mod, Setting proto) {
    if (mod.empty() || proto.key.empty()) return proto.def;
    std::lock_guard<std::mutex> lock(g_mutex);
    ModSettings &ms = mod_settings(mod);
    for (const Setting &s : ms.list)
        if (s.key == proto.key) return s.value;

    proto.def = clamp_value(proto, proto.def);
    proto.value = proto.def;
    const auto it = ms.file.find(proto.key);
    if (it != ms.file.end()) {
        const std::string &raw = it->second;
        switch (proto.kind) {
        case Setting::boolean: proto.value = raw == "true" || raw == "1"; break;
        case Setting::integer: proto.value = clamp_value(proto, std::atoi(raw.c_str())); break;
        case Setting::choice: {
            const auto c = std::find(proto.choices.begin(), proto.choices.end(), raw);
            if (c != proto.choices.end()) proto.value = static_cast<int>(c - proto.choices.begin());
            break;
        }
        }
    }
    const int value = proto.start = proto.value;
    const bool missing = it == ms.file.end();
    ms.list.push_back(std::move(proto));
    if (missing) save(mod, ms); // le fichier montre tous les réglages, même jamais changés
    return value;
}

} // namespace

std::vector<Setting> settings_of(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(mod);
    return it == g_mods.end() ? std::vector<Setting>{} : it->second.list;
}

void settings_set(const std::string &mod, const std::string &key, int value) {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        const auto it = g_mods.find(mod);
        if (it == g_mods.end()) return;
        ModSettings &ms = it->second;
        const auto s = std::find_if(ms.list.begin(), ms.list.end(), [&](const Setting &x) { return x.key == key; });
        if (s == ms.list.end()) return;
        value = clamp_value(*s, value);
        if (s->value == value) return;
        s->value = value;
        save(mod, ms);
    }
    runtime_fire(YW3_EVENT_SETTINGS_CHANGED, mod); // hors du verrou : le mod relit ses réglages
}

void settings_declare_options(const std::string &mod, const std::filesystem::path &dir) {
    std::string why;
    const std::vector<ModOption> options = mod_options(dir, why);
    if (!why.empty()) log("mod %s : info.json : %s", mod.c_str(), why.c_str());
    if (options.empty()) return;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_mods[mod].dir = dir;
    }
    for (const ModOption &o : options) {
        Setting s;
        s.kind = o.kind == ModOption::boolean ? Setting::boolean : o.kind == ModOption::integer ? Setting::integer : Setting::choice;
        s.key = o.key, s.label = o.label, s.def = o.def;
        s.min = o.min, s.max = o.max, s.step = o.step;
        s.choices = o.choices;
        s.at_launch = true;
        declare(mod, std::move(s));
    }
}

bool settings_need_restart() {
    std::lock_guard<std::mutex> lock(g_mutex);
    for (const auto &[mod, ms] : g_mods)
        for (const Setting &s : ms.list)
            if (s.at_launch && s.value != s.start) return true;
    return false;
}

void settings_forget(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_mods.erase(mod);
}

__attribute__((noinline)) int api_setting_bool(const char *key, const char *label, int def) {
    Setting s;
    s.kind = Setting::boolean;
    s.key = key ? key : "";
    s.label = label ? label : s.key;
    s.def = def;
    return declare(runtime_caller(__builtin_return_address(0)), std::move(s));
}

__attribute__((noinline)) int api_setting_int(const char *key, const char *label, int def, int min, int max, int step) {
    Setting s;
    s.kind = Setting::integer;
    s.key = key ? key : "";
    s.label = label ? label : s.key;
    s.min = std::min(min, max);
    s.max = std::max(min, max);
    s.step = step > 0 ? step : 1;
    s.def = def;
    return declare(runtime_caller(__builtin_return_address(0)), std::move(s));
}

__attribute__((noinline)) int api_setting_choice(const char *key, const char *label, const char *choices, int def) {
    Setting s;
    s.kind = Setting::choice;
    s.key = key ? key : "";
    s.label = label ? label : s.key;
    std::stringstream ss(choices ? choices : "");
    for (std::string c; std::getline(ss, c, '|');) s.choices.push_back(c);
    if (s.choices.empty()) s.choices.emplace_back("?");
    s.def = def;
    return declare(runtime_caller(__builtin_return_address(0)), std::move(s));
}
