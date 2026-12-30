#ifndef YW3MODLOADER_DATAPATCH_H
#define YW3MODLOADER_DATAPATCH_H

// Modifications des données du jeu par les mods, sans code : patches\*.json et images\ d'un mod.
// Le format est décrit dans data/packaging/sdk/PATCHS.md.
//
// Le jeu applique les mods de données au démarrage, avant que le code tourne : le lanceur prépare
// donc, avant chaque lancement, un mod généré Data\mods\yw3\~patches\include\... qui contient les
// fichiers modifiés. « ~ » le range après les autres mods : il gagne, et part de leurs versions
// (include\) quand ils remplacent déjà le même fichier.
//
//   data_patch.cpp    lit les patchs, trouve les fichiers visés, applique et écrit
//   patchValues.h     valeurs, calculs, comparaisons, options ("$cle", "if")
//   gameColumns.h     noms des tables et des colonnes (data/colonnes.txt)
//   gameNames.h       "item:Riz à la prune" -> identifiant
//   cfgBin.h          tables .cfg.bin ; imagePatch.h : images .xi
//   patchConflicts.h  fusion : deux mods qui changent la même chose
//   addedContent.h    contenu ajouté puis retiré : copie des sauvegardes et avertissement
//   patchReport.h     compte rendu par mod, montré dans la fenêtre « Mods »
#include <filesystem>

// Recrée Data\mods\yw3\~patches à partir des mods activés de `game_dir`. Renvoie le nombre de fichiers
// modifiés (0 : dossier supprimé). Tout est écrit dans le journal et dans yw3_modloader_patchs.txt.
// `mods_dir` : un autre dossier de mods que celui du jeu (essais : YW3Mods.exe --patchs --mods ...).
int apply_data_patches(const std::filesystem::path &game_dir, const std::filesystem::path &mods_dir = {});

#endif // YW3MODLOADER_DATAPATCH_H
