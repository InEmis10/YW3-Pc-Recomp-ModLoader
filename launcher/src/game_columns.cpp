#include "gameColumns.h"

#include "gameNames.h"

#include <cstdlib>
#include <map>
#include <sstream>

extern const char *const kColumnText; // data/colonnes.txt, voir launcher/src/colonnes.cpp.in

namespace {

struct Schema {
    std::map<std::string, std::map<unsigned, Column>> rows;
    std::vector<std::pair<std::string, std::string>> tables;
};

// "{feu|eau}" ou "{1=feu|3=eau}"
void read_values(const std::string &s, Column &c) {
    std::stringstream ss(s);
    int next = 0;
    for (std::string one; std::getline(ss, one, '|');) {
        if (const size_t eq = one.find('='); eq != std::string::npos) {
            next = std::atoi(one.c_str());
            one.erase(0, eq + 1);
        }
        c.values.emplace_back(next++, one);
    }
}

Schema read_schema() {
    Schema out;
    std::vector<std::string> current;
    std::stringstream text(kColumnText);
    for (std::string line; std::getline(text, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (const size_t about = line.find(" : "); about != std::string::npos) line.resize(about); // description : pour les moddeurs
        std::stringstream ss(line);
        std::string word;
        if (!(ss >> word) || word[0] == '#') continue;
        if (word == "table") {
            std::string name, eq, path;
            if (ss >> name >> eq >> path) out.tables.emplace_back(name, path);
        } else if (word == "ligne") {
            current.clear();
            while (ss >> word) current.push_back(word);
        } else {
            Column c;
            c.index = static_cast<unsigned>(std::strtoul(word.c_str(), nullptr, 10));
            if (!(ss >> c.name)) continue;
            if (c.name.back() == '?') c.probable = true, c.name.pop_back();
            if (ss >> word && word.size() > 2 && word.front() == '{') read_values(word.substr(1, word.size() - 2), c);
            for (const std::string &row : current) out.rows[row][c.index] = c;
        }
    }
    return out;
}

const Schema &schema() {
    static const Schema s = read_schema();
    return s;
}

} // namespace

bool find_column(const std::string &row, const std::string &key, unsigned &index) {
    char *end = nullptr;
    index = static_cast<unsigned>(std::strtoul(key.c_str(), &end, 10));
    if (!key.empty() && *end == 0) return true; // numéro
    const auto r = schema().rows.find(row);
    if (r == schema().rows.end()) return false;
    const std::string wanted = normalize_name(key);
    for (const auto &[i, c] : r->second)
        if (normalize_name(c.name) == wanted) return index = i, true;
    return false;
}

const Column *column_at(const std::string &row, unsigned index) {
    const auto r = schema().rows.find(row);
    if (r == schema().rows.end()) return nullptr;
    const auto c = r->second.find(index);
    return c == r->second.end() ? nullptr : &c->second;
}

std::string column_names(const std::string &row) {
    std::string out;
    if (const auto r = schema().rows.find(row); r != schema().rows.end())
        for (const auto &[i, c] : r->second) out += (out.empty() ? "" : ", ") + c.name;
    return out;
}

std::string table_path(const std::string &name) {
    for (const auto &[n, path] : schema().tables)
        if (n == name) return path;
    return {};
}

std::string table_names() {
    std::string out;
    for (const auto &[n, path] : schema().tables) out += (out.empty() ? "" : ", ") + n;
    return out;
}
