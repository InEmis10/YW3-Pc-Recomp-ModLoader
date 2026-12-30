#ifndef YW3MODLOADER_GAMECOLUMNS_H
#define YW3MODLOADER_GAMECOLUMNS_H

// Noms des colonnes et des tables du jeu, tirés de data/colonnes.txt (intégré à la compilation).
#include <string>
#include <utility>
#include <vector>

struct Column {
    unsigned index = 0;
    std::string name;
    bool probable = false;                             // rôle déduit, pas encore vérifié en jouant
    std::vector<std::pair<int, std::string>> values;   // noms de ses valeurs ("feu" = 1...)
};

// Colonne d'une ligne par son nom ou son numéro ("prix", "11"). false si elle n'est pas connue.
bool find_column(const std::string &row, const std::string &key, unsigned &index);
const Column *column_at(const std::string &row, unsigned index); // nullptr si sans nom
std::string column_names(const std::string &row);                // "id, nom, prix..." ; vide si aucun

// Chemin d'une table ("objets" -> "data/res/item/item_config_*.cfg.bin") ; vide si inconnue.
std::string table_path(const std::string &name);
std::string table_names();

#endif // YW3MODLOADER_GAMECOLUMNS_H
