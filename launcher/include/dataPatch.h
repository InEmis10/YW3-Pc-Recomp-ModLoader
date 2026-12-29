#ifndef YW3MODLOADER_DATAPATCH_H
#define YW3MODLOADER_DATAPATCH_H

// Modifications ciblées des .cfg.bin par les mods (dossier patches\ d'un mod).
//
// Le jeu applique les mods de données au démarrage, avant que le code tourne : le lanceur prépare
// donc, avant chaque lancement, un mod généré Data\mods\yw3\~patches\include\... qui contient les
// fichiers modifiés. « ~ » le range après les autres mods : il gagne, et part de leurs versions
// (include\) quand ils remplacent déjà le même fichier.
//
// Un fichier patches\*.json (un objet ou une liste d'objets) :
//   {
//     "file":  "data/res/map/t101g00/t101g00.pck",      chemin dans les archives .fa
//     "inner": "t101g00_enc_0.01.cfg.bin",               facultatif : fichier dans ce .pck (XPCK)
//     "edits": [
//       { "row": "ENCOUNT_CHARA",                        nom de la ligne, ou "0x1234abcd"
//         "where": { "0": "0xA3A68AA8" },                facultatif : valeurs que la ligne doit avoir
//         "nth": 0,                                      facultatif : la n-ième (0 = la première) ; sinon toutes
//         "set":   { "1": 50 } }                         colonne -> nouvelle valeur
//     ]
//   }
// Valeurs : nombre (entier ou flottant selon la colonne), "0x..." (32 bits bruts), "crc:texte"
// (CRC32 du texte, comme les identifiants du jeu). Les colonnes texte ne se comparent qu'à du texte,
// et ne peuvent pas encore être changées (la taille du fichier changerait).
#include <filesystem>

// Recrée Data\mods\yw3\~patches à partir des mods activés de `game_dir`. Renvoie le nombre de fichiers
// modifiés (0 : dossier supprimé). Tout est écrit dans le journal.
int apply_data_patches(const std::filesystem::path &game_dir);

#endif // YW3MODLOADER_DATAPATCH_H
