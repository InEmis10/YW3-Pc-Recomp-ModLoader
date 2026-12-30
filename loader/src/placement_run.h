#ifndef YW3MODLOADER_PLACEMENT_RUN_H
#define YW3MODLOADER_PLACEMENT_RUN_H

// placements.json (common/include/placements.h) pendant la partie : zones, et étapes des enchaînements. Les
// personnages, leurs répliques et les coffres sont dans les tables du jeu, faites par le lanceur.
//
// Les tables appellent RunTrigger(identifiant) (f_00528fc0, fonction des CExpression) avec des identifiants
// inconnus du jeu : le détour y répond, et laisse passer tous les autres.
//   visible : condition d'apparition, 0 quand l'enchaînement est terminé ;
//   dit     : condition d'une réplique, 1 si c'est à elle de se dire ;
//   fin     : action à la fin d'une réplique (une par réponse), qui fait passer à l'étape suivante.
//
// Ce qui est fait suit la partie, comme un drapeau : lu quand une partie est chargée, écrit quand elle est
// sauvegardée (Data\mods\yw3_modloader_placements.txt).
#include "recomp.h"

#include <cstdint>
#include <filesystem>
#include <vector>

// Lit les placements des mods activés et pose le détour (s'il y en a).
void placement_install(const std::vector<std::filesystem::path> &mods, RecompFn (*find)(uint32_t));
void placement_tick(); // thread du jeu, à chaque tick

void placement_title();                             // écran titre : plus de partie
void placement_save_loaded(int slot);
void placement_save_written(int slot);
void placement_battle_end(uint32_t battle, bool won);

#endif // YW3MODLOADER_PLACEMENT_RUN_H
