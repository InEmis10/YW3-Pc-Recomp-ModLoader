#ifndef YW3MODLOADER_QUESTPHOTOS_H
#define YW3MODLOADER_QUESTPHOTOS_H

// L'image d'une quête ajoutée : la vignette du journal et la photo de sa fiche.
//
// Le jeu prend `data/menu/quest_img/qsa<numéro>.xi` (Nathan, qsb pour Hailey) et une vignette dans la planche
// `mm_quest_d02` (d03). Ses quêtes ont les numéros 1 à 86 (50) ; celles des mods ont une image à partir de 100 :
//   100                                 l'image de BaseMods (data/basemods/quete.png), pour toutes celles qui n'en ont pas
//   101, 102...                         `images/quetes/<nom de la quête>.png` d'un mod
// Le cadre blanc est ajouté ici. Le chargeur donne ensuite à chaque quête son numéro d'image (loader/src/save_ext.cpp).
#include <filesystem>
#include <vector>

// `mods` : dossiers des mods actifs ; écrit dans `out_root`\include. Renvoie le nombre de fichiers écrits.
int quest_photos_write(const std::filesystem::path &out_root, const std::vector<std::filesystem::path> &mods);

#endif // YW3MODLOADER_QUESTPHOTOS_H
