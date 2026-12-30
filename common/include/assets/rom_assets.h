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
    std::filesystem::path host; // vide : position dans le .3ds ; sinon dans cette copie d'archive
    uint8_t raw[16] = {};       // l'entrée de la table des fichiers de l'archive (telle que le jeu la garde)
};

// Tous les fichiers dont le chemin commence par `prefix`, dans toutes les archives de la ROM.
bool rom_list(const char *prefix, std::vector<RomEntry> &out);

// Copies d'archives entières sur le disque, dans Data\mods\<programme>\romfs\ : le lanceur Clockwork
// y installe Infinite Inferno (yw_a.fa et yw_lg_<langue>.fa modifiés). Le jeu les applique après les
// mods, donc elles écrasent les fichiers include\ des mods. rom_file lit ces copies en premier.
bool rom_has_copies();
// Comme rom_list, dans ces copies (RomEntry::host = la copie, offset dans ce fichier).
bool rom_list_copies(const char *prefix, std::vector<RomEntry> &out);

// Une archive entière : de quoi reconnaître la table que le jeu en garde, et y placer un fichier de plus.
struct RomArchive {
    std::string name;           // "yw_a.fa"
    std::filesystem::path host; // vide : dans le .3ds ; sinon la copie
    uint64_t data = 0;          // position absolue de ses fichiers
    uint64_t data_size = 0;     // jusqu'à la fin du dernier
    uint32_t data_offset = 0, dirs = 0, files = 0; // comme dans son en-tête
};
// Les copies sur le disque d'abord : ce sont elles que le jeu ouvre.
std::vector<RomArchive> rom_archives();

// Dossier du jeu, pour trouver ces copies (défaut : dossier courant, celui du jeu pour le chargeur).
void rom_set_game_dir(const std::filesystem::path &dir);

// Le .3ds que le jeu lit (argument --play, sinon Data\LastGame.txt).
std::filesystem::path rom_location();

// Impose le .3ds à lire (le lanceur, qui n'a pas d'argument --play). À appeler avant toute lecture.
void rom_set_location(const std::filesystem::path &path);

// Une image .xi rangée dans une archive .xa de yw_a.fa, ex. ("data/menu/title_d00_a.xa", "000.xi").
bool rom_image(const char *xa_path, const char *xi_name, Image &out);

#endif // YW3MODLOADER_ROM_ASSETS_H
