#ifndef YW3MODLOADER_MOD_ORDER_H
#define YW3MODLOADER_MOD_ORDER_H

// Ordre de chargement des mods, d'après Dependencies et LoadAfter (info.json).
//   - un mod est chargé après ses dépendances et après les mods de LoadAfter présents ;
//   - à égalité, ordre alphabétique ;
//   - une dépendance absente ou désactivée, ou une dépendance circulaire : le mod passe en
//     ModState::failed, avec la raison dans ModInfo::error (et ceux qui dépendent de lui aussi).
#include "mod_info.h"

#include <vector>

// Renvoie les indices (dans `mods`) des mods à charger, dans l'ordre. Ne touche qu'aux mods pending.
std::vector<size_t> mod_load_order(std::vector<ModInfo> &mods);

#endif // YW3MODLOADER_MOD_ORDER_H
