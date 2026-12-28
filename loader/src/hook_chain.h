#ifndef YW3MODLOADER_HOOK_CHAIN_H
#define YW3MODLOADER_HOOK_CHAIN_H

// Détours des fonctions du jeu, à plusieurs mods par fonction.
//
// MinHook ne pose qu'un détour par adresse. Pour en enchaîner plusieurs, le premier mod détourne la
// fonction du jeu ; le suivant détourne le détour du premier, et ainsi de suite :
//
//   jeu -> fonction -> détour du mod B -> (original de B) détour du mod A -> (original de A) jeu
//
// Le dernier mod chargé passe donc en premier. Chaque mod appelle son « original » comme avant.
#include "recomp.h"

#include <string>

bool hooks_init();

// Mod en cours d'initialisation : ses détours lui sont attribués (journal, annulation).
void hooks_set_owner(const std::string &mod);

// Pose un détour (implémentation de api->hook). 0 si refusé.
int hooks_add(uint32_t arm_addr, RecompFn target, RecompFn detour, RecompFn *original);

// Retire les détours posés par `mod` (mod qui refuse de se charger ou qui plante à l'initialisation).
void hooks_undo(const std::string &mod);

#endif // YW3MODLOADER_HOOK_CHAIN_H
