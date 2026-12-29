#ifndef YW3MODLOADER_SAFE_CALL_H
#define YW3MODLOADER_SAFE_CALL_H

// Appels protégés : on appelle du code de mod en rattrapant un plantage (accès mémoire invalide,
// division par zéro...). Le mod fautif est alors coupé et le jeu continue.
//
// GCC (MinGW) n'a pas __try / __except : on capture l'état des registres avant l'appel, et un
// gestionnaire d'exceptions « vectoriel » y revient si l'appel plante (même principe que setjmp).
// Seules les vraies fautes du processeur sont rattrapées, pas les exceptions C++ (le mod les gère).
//
// Les protections s'empilent, par thread : un rappel protégé peut appeler du code du jeu qui passe
// par le détour protégé d'un autre mod ; un plantage revient à la protection la plus récente.
#include "yw3mod.h"

#include <string>

// Appelle fn(arg). true : fn est revenue normalement. false : elle a planté ; `error` décrit le
// plantage (nature, module, position), ex. "acces memoire invalide (0xc0000005) dans mod.dll+0x1a2b".
bool safe_run(void (*fn)(void *), void *arg, std::string &error);

// Yw3ModInit protégé. true : revenu normalement, résultat dans `result`. false : planté (`error`).
bool safe_init(Yw3ModInitFn init, const Yw3Api *api, int &result, std::string &error);

#endif // YW3MODLOADER_SAFE_CALL_H
