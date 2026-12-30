#include "look_alias.h"

#include <algorithm>
#include <fstream>

namespace fs = std::filesystem;

namespace {
std::string clean(const std::string &s) { // sans espaces autour, en minuscules
    const size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    std::string out = a == std::string::npos ? "" : s.substr(a, b - a + 1);
    for (char &c : out)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32);
    return out;
}

// "y152000" : une lettre et six chiffres, comme tous les noms de personnages du jeu.
bool is_look(const std::string &s) {
    return s.size() == 7 && s[0] >= 'a' && s[0] <= 'z' &&
           std::all_of(s.begin() + 1, s.end(), [](char c) { return c >= '0' && c <= '9'; });
}
} // namespace

std::vector<LookAlias> look_aliases(const std::vector<fs::path> &mods, std::vector<std::string> &errors) {
    std::vector<LookAlias> out;
    for (const fs::path &dir : mods) {
        const std::string mod = dir.filename().string();
        std::ifstream f(dir / L"apparences.txt", std::ios::binary);
        bool first = true;
        for (std::string line; std::getline(f, line); first = false) {
            if (first && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3); // écrit par le Bloc-notes
            const std::string text = clean(line.substr(0, line.find('#')));
            if (text.empty()) continue;
            const size_t eq = text.find('=');
            const LookAlias a{clean(text.substr(0, eq)), eq == std::string::npos ? "" : clean(text.substr(eq + 1)), mod};
            if (!is_look(a.name) || !is_look(a.like) || a.name == a.like) {
                errors.push_back(mod + "/apparences.txt : « " + text + " » : « y813000 = y152000 » attendu");
                continue;
            }
            const auto same = std::find_if(out.begin(), out.end(), [&](const LookAlias &o) { return o.name == a.name; });
            if (same == out.end()) out.push_back(a);
            else {
                if (same->mod != mod) errors.push_back(mod + "/apparences.txt : " + a.name + " est déjà pris par " + same->mod);
                *same = a; // le dernier mod gagne, comme pour les fichiers
            }
        }
    }
    return out;
}

bool look_alias_path(const std::vector<LookAlias> &aliases, std::string &path) {
    for (const LookAlias &a : aliases) {
        bool found = false;
        for (size_t at = 0; (at = path.find(a.name, at)) != std::string::npos; at += a.like.size()) {
            path.replace(at, a.name.size(), a.like);
            found = true;
        }
        if (found) return true;
    }
    return false;
}
