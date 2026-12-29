#include "loader_config.h"
#include "logger.h"

#include <cctype>
#include <cstdio>
#include <fstream>
#include <map>
#include <string>

namespace {

constexpr const char *kFile = "Data\\mods\\yw3_modloader.ini";

const char *kDefault = "# Reglages du chargeur de mods (YW3Mods). Lignes \"cle = valeur\".\n"
                       "\n"
                       "# Touche qui ouvre / ferme la fenetre \"Mods\" : F1 a F12.\n"
                       "# Elle est cachee au jeu (ex. F10 sert aussi au vidage des textures de Clockwork).\n"
                       "touche_mods = F10\n";

std::string trim(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

const std::map<std::string, std::string> &values() {
    static const std::map<std::string, std::string> v = [] {
        std::map<std::string, std::string> out;
        std::ifstream in(kFile);
        if (!in) {
            std::ofstream(kFile) << kDefault; // premier lancement : fichier commenté, à modifier
            log("config : %s cree avec les valeurs par defaut", kFile);
            return out;
        }
        std::string line;
        while (std::getline(in, line)) {
            const size_t hash = line.find('#');
            if (hash != std::string::npos) line.resize(hash);
            const size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string key = trim(line.substr(0, eq));
            for (char &c : key) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            out[key] = trim(line.substr(eq + 1));
        }
        return out;
    }();
    return v;
}

int mods_f_number() { // 1 à 12
    static const int n = [] {
        const auto it = values().find("touche_mods");
        if (it == values().end()) return 10;
        int f = 0;
        if (std::sscanf(it->second.c_str(), "%*[Ff]%d", &f) == 1 && f >= 1 && f <= 12) return f;
        log("config : touche_mods = \"%s\" invalide (F1 a F12), F10 utilisee", it->second.c_str());
        return 10;
    }();
    return n;
}

} // namespace

SDL_Keycode config_mods_key() { return SDLK_F1 + static_cast<SDL_Keycode>(mods_f_number() - 1); }
SDL_Scancode config_mods_scancode() { return static_cast<SDL_Scancode>(SDL_SCANCODE_F1 + mods_f_number() - 1); }

const char *config_mods_key_name() {
    static char name[8];
    std::snprintf(name, sizeof name, "F%d", mods_f_number());
    return name;
}
