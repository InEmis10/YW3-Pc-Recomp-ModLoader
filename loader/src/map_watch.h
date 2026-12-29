#ifndef YW3MODLOADER_MAP_WATCH_H
#define YW3MODLOADER_MAP_WATCH_H

// Sait sur quelle carte est le joueur, en lisant la mémoire du jeu (aucun appel de fonction du jeu).
//
//   gestionnaire = *(u32 *)(mem + YW3_MAP_MANAGER_PTR)          (0 : aucune carte)
//   poignée      = *(u32 *)(mem + gestionnaire + 0x3adf4)        (bits 16-23 = 2 si valide)
//   identifiant  = *(u32 *)(mem + gestionnaire + 8 + case * 0x12e8), case = bits 0-15
//
// L'identifiant est le CRC32 du nom de la carte (« t101g00 »). Voir yw3_addrs_user.h.
#include <cstdint>

// À appeler une fois, avec la mémoire 3DS donnée par l'Engine.
void map_watch_init(uint8_t *mem);

// À appeler à chaque image. Renvoie true quand la carte vient de changer (YW3_EVENT_MAP_CHANGED).
bool map_watch_poll();

// Carte en cours et précédente (0 : aucune), telles que vues au dernier changement.
uint32_t api_map_id();
uint32_t api_map_previous();

// Nom d'une carte (« t101g00 ») d'après les dossiers data/map/ de la ROM ; NULL si inconnue.
const char *api_map_name(uint32_t id);

#endif // YW3MODLOADER_MAP_WATCH_H
