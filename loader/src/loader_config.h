#ifndef YW3MODLOADER_LOADER_CONFIG_H
#define YW3MODLOADER_LOADER_CONFIG_H

// Réglages du chargeur lui-même : Data\mods\yw3_modloader.ini, créé avec ses valeurs par défaut au
// premier lancement. Lignes « clé = valeur », « # » pour un commentaire.
//
//   touche_mods = F10    # F1 à F12 : ouvre / ferme la fenêtre « Mods »
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_scancode.h>

// Touche de la fenêtre « Mods » (lue une fois).
SDL_Keycode config_mods_key();
SDL_Scancode config_mods_scancode();
const char *config_mods_key_name(); // "F10"

#endif // YW3MODLOADER_LOADER_CONFIG_H
