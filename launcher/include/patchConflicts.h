#ifndef YW3MODLOADER_PATCHCONFLICTS_H
#define YW3MODLOADER_PATCHCONFLICTS_H

// Fusion des patchs de plusieurs mods : qui a écrit quoi, et qui efface le travail de qui.
//
// Pas un conflit : deux mods qui changent des lignes ou des colonnes différentes, la même valeur, ou un
// calcul ("x1.5") sur la valeur laissée par un autre mod : les deux comptent.
// Un conflit : une valeur fixe posée sur celle d'un autre mod, une ligne changée puis retirée, deux images
// sur la même zone, deux mods qui remplacent le même fichier entier. Le dernier mod (ordre alphabétique)
// gagne ; les deux mods sont prévenus dans le compte rendu.
#include "cfgBin.h"

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <utility>
#include <vector>

// Suivi d'une table pendant que les patchs s'y appliquent l'un après l'autre. Les lignes changent de
// numéro quand un mod en ajoute ou en retire : chacune porte donc une étiquette (CfgRow::tag).
class PatchTrack {
public:
    std::string mod;  // le mod qui écrit en ce moment
    std::string file; // le fichier, pour les messages

    void open(CfgBin &cfg);        // après chaque lecture : rend leurs étiquettes aux lignes
    void close(const CfgBin &cfg); // avant chaque écriture
    void adopt(CfgRow &row) { row.tag = ++last_; } // ligne ajoutée

    // Une case vient d'être écrite. Renvoie le mod dont la valeur est effacée, vide si aucun.
    std::string wrote(const CfgRow &row, size_t col, bool erases);
    // Des lignes vont être retirées : le mod qui les avait changées ou ajoutées, vide si aucun.
    std::string removes(const CfgRow &row) const;

private:
    uint32_t last_ = 0;
    std::vector<uint32_t> tags_; // dans l'ordre des lignes
    std::map<std::pair<uint32_t, size_t>, std::string> owner_; // (étiquette, colonne) -> dernier mod
};

// `winner` efface une modif de `loser`. `what` : ce qui est effacé, montré en exemple.
void conflict_add(const std::string &winner, const std::string &loser, const std::string &file, const std::string &what);

// Fichiers entiers (include\, romfs\, loose\, textures\) fournis par plusieurs mods activés, dans leur ordre.
void conflict_scan_files(const std::vector<std::filesystem::path> &mods);

void conflict_clear();
void conflict_report(); // un avertissement par paire de mods, chez les deux

#endif // YW3MODLOADER_PATCHCONFLICTS_H
