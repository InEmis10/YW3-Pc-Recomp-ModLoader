#ifndef YW3MODLOADER_LOOK_ALIAS_H
#define YW3MODLOADER_LOOK_ALIAS_H

// Apparences empruntées : apparences.txt, dans le dossier d'un mod.
//
//     # le nouveau Yo-kai      celui dont il reprend les fichiers
//     y813000 = y152000
//
// Un Yo-kai ajouté par un mod a son propre nom de fichiers (y813000). Le mod ne fournit que ceux qui
// changent, dans include\ (data\character\y813000\y813000_p00.xc...). Pour tous les autres, le chargeur
// donne au jeu ceux du second nom, lus dans le jeu : rien n'est à recopier dans le mod.
#include <filesystem>
#include <string>
#include <vector>

struct LookAlias {
    std::string name, like; // en minuscules, de même longueur
    std::string mod;
};

// Celles des mods donnés, dans leur ordre. `errors` : une ligne par écriture refusée.
std::vector<LookAlias> look_aliases(const std::vector<std::filesystem::path> &mods, std::vector<std::string> &errors);

// Remplace dans `path` le nom d'un Yo-kai ajouté par celui dont il reprend les fichiers. Faux : rien à remplacer.
bool look_alias_path(const std::vector<LookAlias> &aliases, std::string &path);

#endif // YW3MODLOADER_LOOK_ALIAS_H
