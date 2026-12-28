#ifndef YW3MODLOADER_ROM_ASSETS_H
#define YW3MODLOADER_ROM_ASSETS_H

// Lecture des fichiers du jeu directement dans la ROM que le jeu utilise (lecture seule) :
//   .3ds (NCSD) -> NCCH -> RomFS -> /yw_a.fa (archive ARC0 Level-5) -> fichier
//
// Rien n'est extrait sur le disque : les images sont lues et décodées en mémoire.
#include "l5_format.h"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

// Un fichier par son chemin complet, ex. "data/menu/title_d00_a.xa". Cherché dans yw_a.fa,
// puis dans l'archive de la langue (yw_lg_fr.fa...), qui contient les textures traduites.
bool rom_file(const char *path, Bytes &out);

// Où se trouve un fichier dans le .3ds : sa position absolue et sa taille.
struct RomEntry {
    std::string path; // ex. "data/menu/title_d00_c_fr.xa"
    uint64_t offset = 0, size = 0;
};

// Tous les fichiers dont le chemin commence par `prefix`, dans toutes les archives.
bool rom_list(const char *prefix, std::vector<RomEntry> &out);

// Le .3ds que le jeu lit (argument --play, sinon Data\LastGame.txt).
std::filesystem::path rom_location();

// Une image .xi rangée dans une archive .xa de yw_a.fa, ex. ("data/menu/title_d00_a.xa", "000.xi").
bool rom_image(const char *xa_path, const char *xi_name, Image &out);

#endif // YW3MODLOADER_ROM_ASSETS_H
