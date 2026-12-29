#ifndef YW3MODLOADER_WARP_H
#define YW3MODLOADER_WARP_H

// Téléportation (api->warp, api->warp_to) : une demande de changement de carte, comme celles du jeu.
//
//   descripteur (76 octets, dans la mémoire du jeu, api_game_scratch) :
//     +0  nom de la carte (pointeur ARM, YW3_MAP_NAME_PTR)
//     +8  x, +12 y, +16 z, +20 angle en degrés (flottants)
//     +24 1 = pas de position (le jeu pose le joueur à l'entrée de la carte)
//     +28 -1 (changement ordinaire), +68 1
//   YW3_WARP_REQUEST(*YW3_WARP_REQUEST_PTR, descripteur, 0, 0) -> 0 si refusée
//
// api->warp(carte) prend la position du point du voyage rapide de la carte s'il y en a un
// (data/res/map/warp_config*.cfg.bin de la ROM), sinon demande la carte sans position.
#include <cstdint>

int api_warp(uint32_t map);
int api_warp_to(uint32_t map, float x, float y, float z, float angle);

#endif // YW3MODLOADER_WARP_H
