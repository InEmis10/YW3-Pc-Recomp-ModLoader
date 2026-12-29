#ifndef YW3MODLOADER_SCRIPT_H
#define YW3MODLOADER_SCRIPT_H

// Commandes des scripts du jeu (.xq), appelées depuis un mod (API version 9).
//
// Le jeu remplit au démarrage une table {numéro de commande, fonction} à 0x00933ddc (1678 entrées
// de 8 octets, voir yw3_script.h).
// Une commande est appelée ainsi :
//   fonction(r0 = résultat, r1 = état de l'interpréteur, r2 = arguments, r3 = nombre d'arguments)
// Un argument ou le résultat = 8 octets : u16 type, u16 0, u32 valeur.
//   type 1 = entier (ou empreinte CRC32), 3 = flottant, 8 = chaîne (valeur = pointeur ARM).
// L'état de l'interpréteur ne sert qu'aux variables des scripts (type 4) et aux chaînes de leur
// table : le chargeur passe une zone vide. Les commandes qui attendent (« wait », coroutines) ou
// qui lisent l'état directement ne marchent donc pas toutes.
#include <cstdarg>
#include <cstdint>

// --- fonctions de Yw3Api ---
int32_t api_script_call(uint32_t command, const char *args, ...);
void api_script_run(uint32_t command, const char *args, ...);
uint32_t api_script_handler(uint32_t command);
int api_yokai_give(uint32_t yokai, uint32_t level);
int api_battle_start(uint32_t battle, uint32_t map);

// À appeler à chaque tick du jeu (combat demandé après une téléportation).
void script_tick();

#endif // YW3MODLOADER_SCRIPT_H
