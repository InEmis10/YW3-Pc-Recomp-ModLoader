#ifndef YW3MODLOADER_HOOK_CHAIN_H
#define YW3MODLOADER_HOOK_CHAIN_H

// Détours des fonctions du jeu, à plusieurs mods par fonction.
//
// MinHook ne pose qu'un détour par adresse. Pour en enchaîner plusieurs, le premier mod détourne la
// fonction du jeu ; le suivant détourne le détour du premier, et ainsi de suite :
//
//   jeu -> fonction -> relais B -> détour du mod B -> (original de B) relais A -> détour du mod A -> ...
//
// Le dernier mod chargé passe donc en premier. Chaque mod appelle son « original » comme avant.
//
// Relais : MinHook ne pointe pas directement sur le détour du mod, mais sur une petite fonction du
// chargeur (une par détour) qui :
//   - protège l'appel : si le détour plante, l'état des registres est remis comme à l'entrée, le
//     détour est coupé pour de bon et la fonction d'origine est appelée à sa place ; le mod est
//     signalé « planté » (journal, fenêtre Mods) ;
//   - note le contexte ARM du thread du jeu (game_thread.h) : api->game_call marche dans un détour.
#include "recomp.h"

#include <string>

bool hooks_init();

// Mod en cours d'initialisation : ses détours lui sont attribués (journal, annulation).
void hooks_set_owner(const std::string &mod);

// Pose un détour (implémentation de api->hook). 0 si refusé.
int hooks_add(uint32_t arm_addr, RecompFn target, RecompFn detour, RecompFn *original);

// Retire les détours posés par `mod` (mod qui refuse de se charger ou qui plante à l'initialisation).
void hooks_undo(const std::string &mod);

// Coupe les détours de `mod` sans les retirer : ils laissent passer vers la fonction d'origine
// (mod planté pendant la partie : retirer un détour pendant que le jeu tourne n'est pas sûr).
void hooks_disable(const std::string &mod);

#endif // YW3MODLOADER_HOOK_CHAIN_H
