#ifndef YW3MODLOADER_MOD_OPTIONS_H
#define YW3MODLOADER_MOD_OPTIONS_H

// Options réglables d'un mod, déclarées dans son info.json (utile surtout aux mods sans code) :
//   "Options": [
//     { "Key": "actif",  "Label": "Prix réduits", "Type": "bool",   "Default": true },
//     { "Key": "niveau", "Label": "Niveau",       "Type": "int",    "Default": 5, "Min": 1, "Max": 99, "Step": 1 },
//     { "Key": "mode",   "Label": "Difficulté",   "Type": "choice", "Choices": ["Facile", "Normal"], "Default": "Normal" }
//   ]
// Le chargeur les montre dans la fenêtre « Mods », onglet « Réglages », et les enregistre dans
// settings.json. Le lanceur les lit au lancement pour les patchs : "$niveau", "if": "mode=Facile".
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "json.h"

struct ModOption {
    enum Kind { boolean, integer, choice } kind = boolean;
    std::string key, label;
    int def = 0;                      // choix : son numéro
    int min = 0, max = 1, step = 1;   // integer
    std::vector<std::string> choices; // choice
};

// Options de `mod_dir`\info.json. Celles mal écrites sont laissées de côté, avec un message dans `why`.
std::vector<ModOption> mod_options(const std::filesystem::path &mod_dir, std::string &why);

// Valeurs actuelles : settings.json, sinon la valeur par défaut. Oui / non : booléen ; nombre ; choix : son texte.
std::map<std::string, Json> mod_option_values(const std::filesystem::path &mod_dir, const std::vector<ModOption> &options);

#endif // YW3MODLOADER_MOD_OPTIONS_H
