#ifndef YW3MODLOADER_MOD_SETTINGS_H
#define YW3MODLOADER_MOD_SETTINGS_H

// Réglages des mods : déclarés par le mod (api->setting_*), enregistrés dans
// Data\mods\yw3\<mod>\settings.json, modifiables dans l'onglet « Réglages » de la fenêtre « Mods ».
//
// settings.json est un objet à plat, lisible et modifiable à la main :
//   { "vitesse": 2, "actif": true, "mode": "Rapide" }
// (un choix est écrit par son texte : il reste valable si le mod réordonne ses choix)
#include <filesystem>
#include <string>
#include <vector>

struct Setting {
    enum Kind { boolean, integer, choice } kind = boolean;
    std::string key, label;
    int value = 0, def = 0;
    int min = 0, max = 1, step = 1;        // integer
    std::vector<std::string> choices;      // choice
    bool at_launch = false;                // option d'info.json : lue par les patchs, au lancement seulement
    int start = 0;                         // sa valeur au lancement
};

std::vector<Setting> settings_of(const std::string &mod);

// Déclare les options d'info.json ("Options", voir mod_options.h) : elles se règlent comme les autres.
// Un mod de code qui demande la même clé avec api->setting_* obtient cette option.
void settings_declare_options(const std::string &mod, const std::filesystem::path &dir);

// Une option d'info.json a changé depuis le lancement : elle comptera après un redémarrage.
bool settings_need_restart();

// Change un réglage (fenêtre « Mods ») : enregistre le fichier, puis prévient le mod
// (YW3_EVENT_SETTINGS_CHANGED). À appeler sans tenir de verrou du chargeur.
void settings_set(const std::string &mod, const std::string &key, int value);

void settings_forget(const std::string &mod);

// --- fonctions de Yw3Api ---
int api_setting_bool(const char *key, const char *label, int def);
int api_setting_int(const char *key, const char *label, int def, int min, int max, int step);
int api_setting_choice(const char *key, const char *label, const char *choices, int def);

#endif // YW3MODLOADER_MOD_SETTINGS_H
