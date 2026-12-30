#include "patchValues.h"

#include "cfgBin.h"
#include "gameNames.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace {

bool digit(char c) { return c >= '0' && c <= '9'; }

double as_number(uint32_t raw, uint8_t type) {
    if (type != CfgBin::kFloat) return static_cast<int32_t>(raw);
    float f;
    std::memcpy(&f, &raw, 4);
    return f;
}

uint32_t to_bits(double v, uint8_t type) {
    if (type == CfgBin::kFloat) {
        const float f = static_cast<float>(v);
        uint32_t raw;
        std::memcpy(&raw, &f, 4);
        return raw;
    }
    constexpr double low = std::numeric_limits<int32_t>::min(), high = std::numeric_limits<int32_t>::max();
    return static_cast<uint32_t>(static_cast<int32_t>(std::llround(std::clamp(v, low, high))));
}

void skip_spaces(const char *&p) { while (*p == ' ') ++p; }

// Lit un nombre décimal (« . » seulement) ; avance `p`.
bool number(const char *&p, double &out) {
    skip_spaces(p);
    const char *start = p;
    if (*p == '-' || *p == '+') ++p;
    const char *digits = p;
    while (digit(*p) || *p == '.') ++p;
    if (p == digits) return p = start, false;
    char *end = nullptr;
    const std::string text(start, p);
    out = std::strtod(text.c_str(), &end);
    return *end == '\0';
}

std::string comparison(const std::string &s) { // ">=", "<=", "!=", ">", "<", "=" ; vide si aucun
    for (const char *op : {">=", "<=", "!=", ">", "<", "="})
        if (s.starts_with(op)) return op;
    return {};
}

bool compare(double a, const std::string &op, double b) {
    return op == ">=" ? a >= b : op == "<=" ? a <= b : op == ">" ? a > b : op == "<" ? a < b : op == "!=" ? a != b : a == b;
}

// Un texte écrit après un opérateur : nombre si c'en est un, sinon texte.
Json literal(const std::string &s) {
    const size_t a = s.find_first_not_of(' '), b = s.find_last_not_of(' ');
    const std::string t = a == std::string::npos ? "" : s.substr(a, b - a + 1);
    const char *p = t.c_str();
    double v;
    if (!number(p, v) || *p) return Json::of_text(t);
    Json j;
    j.type = Json::number;
    j.num = v;
    j.str = t;
    j.integer = t.find('.') == std::string::npos;
    return j;
}

bool is_key(char c) { return c == '_' || digit(c) || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

std::string shown(const Json &v) {
    return v.type == Json::boolean ? (v.b ? "1" : "0") : v.str;
}

} // namespace

bool value_raw(const Json &v, uint8_t type, const Column *column, uint32_t &raw, std::string &why) {
    if (v.type == Json::boolean) return raw = to_bits(v.b, type), true;
    if (v.is_text()) {
        if (v.str.starts_with("0x")) return raw = static_cast<uint32_t>(std::strtoul(v.str.c_str() + 2, nullptr, 16)), true;
        if (v.str.starts_with("crc:")) return raw = crc32_text(v.str.substr(4)), true;
        if (is_game_name(v.str)) {
            GameName g;
            if (!find_game_name(v.str, g, why)) return false;
            return raw = g.id, true;
        }
        if (column && !column->values.empty()) {
            const std::string wanted = normalize_name(v.str);
            std::string names;
            for (const auto &[n, name] : column->values) {
                if (normalize_name(name) == wanted) return raw = to_bits(n, type), true;
                names += (names.empty() ? "" : ", ") + name;
            }
            return why = "\"" + v.str + "\" inconnu, valeurs possibles : " + names, false;
        }
    }
    if (v.type != Json::number)
        return why = "valeur attendue : nombre, calcul (\"x1.5\", \"+10\"), \"0x...\", \"crc:...\", \"item:...\", "
                     "\"yokai:...\", \"base:...\", \"skill:...\" ou \"ability:...\"", false;
    if (type == CfgBin::kFloat) return raw = to_bits(v.num, type), true;
    if (!v.integer || v.num != std::floor(v.num)) return why = "colonne entière : nombre sans virgule attendu", false;
    return raw = static_cast<uint32_t>(static_cast<int64_t>(v.num)), true;
}

bool is_math(const Json &v) {
    if (!v.is_text() || v.str.size() < 2 || !std::strchr("+-x*/", v.str[0])) return false;
    const char *p = v.str.c_str() + 1;
    skip_spaces(p);
    return digit(*p) || (*p == '.' && digit(p[1]));
}

bool apply_math(const std::string &expr, uint8_t type, uint32_t &raw, std::string &why) {
    const char *p = expr.c_str();
    const char op = *p++;
    double by;
    const auto bad = [&] { return why = "calcul illisible : \"" + expr + "\"", false; };
    if (!number(p, by)) return bad();
    double v = as_number(raw, type);
    if (*p == '%') { // "x150%" : fois 1,5 ; "+20%" : un cinquième de plus
        ++p;
        by /= 100;
        if (op == '+' || op == '-') by *= std::abs(v);
    }
    if (op == '/' && by == 0) return why = "division par zéro : \"" + expr + "\"", false;
    v = op == '+' ? v + by : op == '-' ? v - by : op == '/' ? v / by : v * by;
    for (skip_spaces(p); *p; skip_spaces(p)) {
        const bool low = std::strncmp(p, "min", 3) == 0;
        if (!low && std::strncmp(p, "max", 3) != 0) return bad();
        p += 3;
        double limit;
        if (!number(p, limit)) return bad();
        v = low ? std::max(v, limit) : std::min(v, limit);
    }
    raw = to_bits(v, type);
    return true;
}

bool matches(const Json &want, uint8_t type, const Column *column, uint32_t raw, std::string &why) {
    if (want.type == Json::list)
        return std::any_of(want.items.begin(), want.items.end(),
                           [&](const Json &one) { return matches(one, type, column, raw, why); });
    std::string op = want.is_text() ? comparison(want.str) : "";
    uint32_t value;
    if (op.empty()) return value_raw(want, type, column, value, why) && value == raw;
    if (!value_raw(literal(want.str.substr(op.size())), type, column, value, why)) return false;
    return compare(as_number(raw, type), op, as_number(value, type));
}

bool fill_options(Json &j, const Options &options, std::string &why) {
    bool ok = true;
    for (Json &one : j.items) ok &= fill_options(one, options, why);
    for (auto &[k, v] : j.fields) ok &= fill_options(v, options, why);
    if (!j.is_text() || j.str.find('$') == std::string::npos) return ok;

    std::string out;
    for (size_t i = 0; i < j.str.size();) {
        size_t end = i + 1;
        if (j.str[i] == '$' && end < j.str.size() && !digit(j.str[end]))
            while (end < j.str.size() && is_key(j.str[end])) ++end;
        if (j.str[i] != '$' || end == i + 1) {
            out += j.str[i++];
            continue;
        }
        const std::string key = j.str.substr(i + 1, end - i - 1);
        const auto it = options.find(key);
        if (it == options.end()) return why = "option \"$" + key + "\" absente de info.json (\"Options\")", false;
        if (i == 0 && end == j.str.size()) return j = it->second, ok; // "$cle" seul : garde sa sorte
        out += shown(it->second);
        i = end;
    }
    j.str = out;
    return ok;
}

bool condition_true(const Json *condition, const Options &options, bool &result, std::string &why) {
    result = true;
    if (!condition) return true;
    if (condition->type == Json::boolean) return result = condition->b, true;
    if (condition->type == Json::list) {
        for (const Json &one : condition->items) {
            bool part;
            if (!condition_true(&one, options, part, why)) return false;
            result &= part;
        }
        return true;
    }
    if (!condition->is_text()) return why = "\"if\" : texte attendu, comme \"actif\" ou \"niveau>=3\"", false;

    std::string s = condition->str;
    const bool negated = !s.empty() && s[0] == '!';
    if (negated) s.erase(0, 1);
    if (!s.empty() && s[0] == '$') s.erase(0, 1); // "$actif" se comprend aussi
    size_t end = 0;
    while (end < s.size() && is_key(s[end])) ++end;
    const auto it = options.find(s.substr(0, end));
    if (it == options.end()) return why = "\"if\" : option \"" + s.substr(0, end) + "\" absente de info.json (\"Options\")", false;
    const Json &value = it->second;
    s.erase(0, end);
    s.erase(0, std::min(s.find_first_not_of(' '), s.size()));
    if (s.empty()) {
        result = value.type == Json::boolean ? value.b : value.type == Json::number ? value.num != 0 : !value.str.empty();
    } else {
        const std::string op = comparison(s);
        if (op.empty()) return why = "\"if\" : \"" + condition->str + "\" illisible", false;
        const Json want = literal(s.substr(op.size()));
        if (value.is_text()) { // choix : égal ou différent
            if (op != "=" && op != "!=") return why = "\"if\" : un choix se compare avec = ou !=", false;
            result = (normalize_name(value.str) == normalize_name(want.str)) == (op == "=");
        } else {
            const double have = value.type == Json::boolean ? value.b : value.num;
            const std::string word = normalize_name(want.str);
            if (want.is_text() && word != "true" && word != "false" && word != "oui" && word != "non")
                return why = "\"if\" : nombre attendu après " + op, false;
            result = compare(have, op, want.is_text() ? word == "true" || word == "oui" : want.num);
        }
    }
    if (negated) result = !result;
    return true;
}
