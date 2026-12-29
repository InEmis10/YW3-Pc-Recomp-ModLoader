#ifndef YW3MODLOADER_BATTLE_H
#define YW3MODLOADER_BATTLE_H

// Combats : YW3_EVENT_BATTLE_START / YW3_EVENT_BATTLE_END et api->battle_current.
//
//   - Début : le jeu crée sa boucle de combat (classe ywCLoopBattle, table virtuelle 0x008d80fc)
//     avec f_0010e4a4. L'événement part au tick suivant (le combat est alors en place).
//   - Fin : le jeu quitte la carte du combat (ex. t121b21), ou une autre boucle de combat la remplace.
//   - Combat : [[0x009061f8] + 556], écrit par f_003f69a4 (load_battle_ev, rencontres sur la carte...).
//   - Résultat : victoire / défaite si la bannière battle_win.xi / battle_lose.xi a été lue pendant le
//     combat (menu_watch) ; aucune des deux : fuite.
#include "recomp.h"
#include "yw3mod.h"

void battle_install(RecompFn (*find)(uint32_t));
void battle_tick(); // à chaque tick du jeu, avant YW3_EVENT_GAME_TICK

int api_battle_current(Yw3BattleState *out);

#endif // YW3MODLOADER_BATTLE_H
