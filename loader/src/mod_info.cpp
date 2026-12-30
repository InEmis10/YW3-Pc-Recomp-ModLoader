#include "mod_info.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <vector>

namespace {

// Lecteur JSON minimal : un objet { "clé": valeur, ... } dont on garde les valeurs texte et les
// listes de textes. Suffisant pour info.json ; le reste (nombres, objets imbriqués...) est sauté.
class Json {
public:
    explicit Json(const std::string &s) : s_(s) {}

    template <class F, class G> bool object(F &&on_string, G &&on_list) {
        skip();
        if (!eat('{')) return false;
        skip();
        if (eat('}')) return true;
        for (;;) {
            std::string key, value;
            skip();
            if (!string(key)) return false;
            skip();
            if (!eat(':')) return false;
            skip();
            if (peek() == '"') {
                if (!string(value)) return false;
                on_string(key, value);
            } else if (peek() == '[') {
                std::vector<std::string> items;
                if (!list(items)) return false;
                on_list(key, items);
            } else if (!skip_value()) {
                return false;
            }
            skip();
            if (eat(',')) continue;
            return eat('}');
        }
    }

private:
    // [ "a", "b", ... ] : les textes sont gardés, les autres valeurs sautées
    bool list(std::vector<std::string> &out) {
        if (!eat('[')) return false;
        skip();
        if (eat(']')) return true;
        for (;;) {
            skip();
            if (peek() == '"') {
                std::string v;
                if (!string(v)) return false;
                out.push_back(v);
            } else if (!skip_value()) {
                return false;
            }
            skip();
            if (eat(',')) continue;
            return eat(']');
        }
    }

    char peek() const { return i_ < s_.size() ? s_[i_] : '\0'; }
    bool eat(char c) {
        if (peek() != c) return false;
        ++i_;
        return true;
    }
    void skip() {
        while (i_ < s_.size() && std::isspace(static_cast<unsigned char>(s_[i_]))) ++i_;
    }

    static void utf8(std::string &out, unsigned cp) {
        if (cp < 0x80) out += static_cast<char>(cp);
        else if (cp < 0x800) out += static_cast<char>(0xC0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 0x3F));
        else out += static_cast<char>(0xE0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 0x3F)),
             out += static_cast<char>(0x80 | (cp & 0x3F));
    }

    bool string(std::string &out) {
        if (!eat('"')) return false;
        while (i_ < s_.size()) {
            const char c = s_[i_++];
            if (c == '"') return true;
            if (c != '\\') { out += c; continue; }
            if (i_ >= s_.size()) return false;
            switch (const char e = s_[i_++]) {
            case 'n': out += '\n'; break;
            case 't': out += '\t'; break;
            case 'r': break;
            case 'b': case 'f': break;
            case 'u': {
                if (i_ + 4 > s_.size()) return false;
                utf8(out, static_cast<unsigned>(std::stoul(s_.substr(i_, 4), nullptr, 16)));
                i_ += 4;
                break;
            }
            default: out += e; // \" \\ \/
            }
        }
        return false;
    }

    bool skip_value() { // nombre, true/false/null, tableau ou objet
        int depth = 0;
        while (i_ < s_.size()) {
            const char c = peek();
            if (c == '"') { std::string ignored; if (!string(ignored)) return false; continue; }
            if (c == '[' || c == '{') ++depth;
            else if (c == ']' || c == '}') { if (depth == 0) return true; --depth; }
            else if (c == ',' && depth == 0) return true;
            ++i_;
        }
        return false;
    }

    const std::string &s_;
    size_t i_ = 0;
};

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

} // namespace

bool read_mod_info(const std::filesystem::path &json, ModInfo &info) {
    std::ifstream f(json, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    std::string text = ss.str();
    if (text.rfind("\xEF\xBB\xBF", 0) == 0) text.erase(0, 3); // BOM UTF-8

    Json parser(text);
    const bool ok = parser.object([&](const std::string &key, const std::string &value) {
        const std::string k = lower(key);
        if (k == "author") info.author = value;
        else if (k == "version") info.version = value;
        else if (k == "description") info.description = value;
    }, [&](const std::string &key, const std::vector<std::string> &items) {
        const std::string k = lower(key);
        if (k == "dependencies") info.dependencies = items;
        else if (k == "loadafter") info.load_after = items;
    });
    info.has_json = ok;
    return ok;
}

std::vector<std::string> read_patch_report(const std::filesystem::path &file, std::vector<ModInfo> &mods) {
    std::vector<std::string> general;
    std::ifstream f(file, std::ios::binary);
    for (std::string line; std::getline(f, line);) { // "E<tab>mon_mod<tab>message"
        const size_t end = line.find('\t', 2);
        if (line.size() < 3 || line[1] != '\t' || end == std::string::npos) continue;
        if (line.compare(2, end - 2, "*") == 0) general.push_back(line.substr(end + 1));
        for (ModInfo &m : mods)
            if (line.compare(2, end - 2, m.id) == 0) m.patch_lines.push_back({line[0], line.substr(end + 1)});
    }
    return general;
}

bool mod_disabled_on_disk(const ModInfo &mod) {
    std::error_code ec;
    return std::filesystem::exists(mod.dir / L"disabled", ec);
}

bool mod_set_disabled(const ModInfo &mod, bool disabled) {
    const std::filesystem::path flag = mod.dir / L"disabled";
    std::error_code ec;
    if (!disabled) return std::filesystem::remove(flag, ec) || !std::filesystem::exists(flag, ec);
    std::ofstream f(flag, std::ios::binary);
    f << "Mod desactive depuis la fenetre Mods. Supprime ce fichier pour le reactiver.\n";
    return static_cast<bool>(f);
}
