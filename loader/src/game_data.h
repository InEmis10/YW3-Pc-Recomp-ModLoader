#ifndef YW3MODLOADER_GAME_DATA_H
#define YW3MODLOADER_GAME_DATA_H

// Données de la partie (API version 8) : position du joueur, drapeaux d'histoire, argent, objets,
// équipe. Chaque fonction appelle une fonction du jeu (adresses de yw3_addrs_user.h).
//
// Lectures : seulement dans le thread du jeu (sinon 0). Écritures : de partout ; dans le thread du
// jeu elles se font tout de suite, ailleurs au prochain tick (game_thread_post). Chaque écriture
// laisse une ligne dans le journal, au nom du mod.
#include <cstdint>

int api_player_pos(float *out_xyz);
uint32_t api_flag_get(uint32_t id);
void api_flag_set(uint32_t id, uint32_t value);
uint32_t api_flag_byte_get(uint32_t id);
void api_flag_byte_set(uint32_t id, uint32_t value);
uint32_t api_money_get(void);
void api_money_add(int32_t delta);
uint32_t api_item_count(uint32_t item);
int api_item_give(uint32_t item, uint32_t count);
void api_item_remove(uint32_t item, uint32_t count);
uint32_t api_party_count(void);
int api_party_has(uint32_t yokai);

#endif // YW3MODLOADER_GAME_DATA_H
