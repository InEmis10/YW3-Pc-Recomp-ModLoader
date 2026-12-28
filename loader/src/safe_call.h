#ifndef YW3MODLOADER_SAFE_CALL_H
#define YW3MODLOADER_SAFE_CALL_H

// Appelle Yw3ModInit en rattrapant un plantage (accès mémoire invalide, division par zéro...).
// Le mod est alors marqué en erreur et le jeu continue.
//
// GCC (MinGW) n'a pas __try / __except : on capture l'état des registres avant l'appel, et un
// gestionnaire d'exceptions « vectoriel » y revient si l'appel plante (même principe que setjmp).
// Seules les vraies fautes du processeur sont rattrapées, pas les exceptions C++ (le mod les gère).
#include "yw3mod.h"

#include <string>

// true : la fonction est revenue normalement, son résultat est dans `result`.
// false : elle a planté ; `error` décrit le plantage (code, module, position).
bool safe_init(Yw3ModInitFn init, const Yw3Api *api, int &result, std::string &error);

#endif // YW3MODLOADER_SAFE_CALL_H
