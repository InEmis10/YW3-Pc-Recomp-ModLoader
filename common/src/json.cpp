#include "json.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>

namespace {

class JsonReader {
public:
    explicit JsonReader(const std::string &s) : s_(s) {}

    bool read(Json &out, std::string &error) {
        if (!value(out, 0) || (skip(), p_ != s_.size())) {
            error = error_.empty() ? "texte en trop" : error_;
            error += " (octet " + std::to_string(p_) + ")";
            return false;
        }
        return true;
    }

private:
    void skip() {
        while (p_ < s_.size() && (s_[p_] == ' ' || s_[p_] == '\t' || s_[p_] == '\r' || s_[p_] == '\n')) ++p_;
    }
    bool fail(const char *why) {
        if (error_.empty()) error_ = why;
        return false;
    }
    bool word(const char *w) {
        const size_t n = std::strlen(w);
        if (s_.compare(p_, n, w) != 0) return false;
        p_ += n;
        return true;
    }
    bool string(std::string &out) {
        if (p_ >= s_.size() || s_[p_] != '"') return fail("texte attendu");
        ++p_;
        while (p_ < s_.size() && s_[p_] != '"') {
            char c = s_[p_++];
            if (c == '\\' && p_ < s_.size()) {
                c = s_[p_++];
                switch (c) {
                case 'n': c = '\n'; break;
                case 't': c = '\t'; break;
                case 'r': c = '\r'; break;
                case 'u': { // \uXXXX -> UTF-8
                    if (p_ + 4 > s_.size()) return fail("\\u incomplet");
                    const unsigned cp = static_cast<unsigned>(std::strtoul(s_.substr(p_, 4).c_str(), nullptr, 16));
                    p_ += 4;
                    if (cp < 0x80) out += static_cast<char>(cp);
                    else if (cp < 0x800) out += static_cast<char>(0xC0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 63));
                    else
                        out += static_cast<char>(0xE0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 63)),
                            out += static_cast<char>(0x80 | (cp & 63));
                    continue;
                }
                default: break; // \" \\ \/
                }
            }
            out += c;
        }
        if (p_ >= s_.size()) return fail("texte non fermé");
        ++p_;
        return true;
    }
    bool value(Json &out, int depth) {
        if (depth > 64) return fail("trop imbriqué");
        skip();
        if (p_ >= s_.size()) return fail("fin du fichier inattendue");
        const char c = s_[p_];
        if (c == '{') {
            out.type = Json::object;
            ++p_;
            skip();
            if (p_ < s_.size() && s_[p_] == '}') return ++p_, true;
            for (;;) {
                std::string key;
                skip();
                if (!string(key)) return false;
                skip();
                if (p_ >= s_.size() || s_[p_] != ':') return fail("« : » attendu");
                ++p_;
                Json v;
                if (!value(v, depth + 1)) return false;
                out.fields.emplace_back(std::move(key), std::move(v));
                skip();
                if (p_ < s_.size() && s_[p_] == ',') { ++p_; continue; }
                if (p_ < s_.size() && s_[p_] == '}') return ++p_, true;
                return fail("« , » ou « } » attendu");
            }
        }
        if (c == '[') {
            out.type = Json::list;
            ++p_;
            skip();
            if (p_ < s_.size() && s_[p_] == ']') return ++p_, true;
            for (;;) {
                Json v;
                if (!value(v, depth + 1)) return false;
                out.items.push_back(std::move(v));
                skip();
                if (p_ < s_.size() && s_[p_] == ',') { ++p_; continue; }
                if (p_ < s_.size() && s_[p_] == ']') return ++p_, true;
                return fail("« , » ou « ] » attendu");
            }
        }
        if (c == '"') return out.type = Json::text, string(out.str);
        if (word("true")) return out.type = Json::boolean, out.b = true, true;
        if (word("false")) return out.type = Json::boolean, true;
        if (word("null")) return true;
        const size_t start = p_;
        while (p_ < s_.size() && std::strchr("+-0123456789.eE", s_[p_])) ++p_;
        if (p_ == start) return fail("valeur inconnue");
        out.type = Json::number;
        out.str = s_.substr(start, p_ - start);
        out.num = std::strtod(out.str.c_str(), nullptr);
        out.integer = out.str.find_first_of(".eE") == std::string::npos;
        return true;
    }

    const std::string &s_;
    size_t p_ = 0;
    std::string error_;
};

bool valid_utf8(const std::string &s) {
    for (size_t i = 0; i < s.size();) {
        const unsigned char c = static_cast<unsigned char>(s[i++]);
        int more = c < 0x80 ? 0 : (c & 0xE0) == 0xC0 ? 1 : (c & 0xF0) == 0xE0 ? 2 : (c & 0xF8) == 0xF0 ? 3 : -1;
        if (more < 0) return false;
        for (; more > 0; --more, ++i)
            if (i >= s.size() || (static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) return false;
    }
    return true;
}

} // namespace

const Json *Json::get(const char *key) const {
    for (const auto &[k, v] : fields)
        if (k == key) return &v;
    return nullptr;
}

const Json *Json::get_any_case(const std::string &key) const {
    const auto same = [](char a, char b) {
        return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
    };
    for (const auto &[k, v] : fields)
        if (std::equal(k.begin(), k.end(), key.begin(), key.end(), same)) return &v;
    return nullptr;
}

Json Json::of_text(std::string s) {
    Json j;
    j.type = text;
    j.str = std::move(s);
    return j;
}

Json Json::of_int(long long v) {
    Json j;
    j.type = number;
    j.num = static_cast<double>(v);
    j.integer = true;
    j.str = std::to_string(v);
    return j;
}

Json Json::of_bool(bool v) {
    Json j;
    j.type = boolean;
    j.b = v;
    return j;
}

bool json_parse(const std::string &s, Json &out, std::string &error) { return JsonReader(s).read(out, error); }

bool json_file(const std::filesystem::path &path, Json &out, std::string &error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return error = "fichier introuvable", false;
    std::string text(std::istreambuf_iterator<char>(f), {});
    if (text.starts_with("\xEF\xBB\xBF")) text.erase(0, 3); // marque UTF-8 du Bloc-notes
    if (!valid_utf8(text)) return error = "enregistre ce fichier en UTF-8 (accents illisibles)", false;
    return json_parse(text, out, error);
}
