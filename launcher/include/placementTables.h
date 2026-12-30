#ifndef YW3MODLOADER_PLACEMENTTABLES_H
#define YW3MODLOADER_PLACEMENTTABLES_H

// placements.json -> tables du jeu. Appelé par data_patch.cpp pour chaque fichier d'une carte où un mod a posé
// quelque chose ; les numéros de lignes sont calculés ici, donc plusieurs mods peuvent poser sur la même carte.
//
// Un personnage : <carte>_npc_set (qui, où est son fichier, condition), <nom>.npcbin dans npc.pck (position),
// <carte>_npc_talk et _npc_text_* (dialogue). Un coffre : dans <carte>.pck, _oneplace_pos (position), _oneplace
// (le coffre) et _tbox (son contenu).
#include "assets/l5_format.h"
#include "cfgBin.h"
#include "patchConflicts.h"
#include "placements.h"

#include <string>
#include <utility>
#include <vector>

// Les fichiers à changer : (chemin, fichier dans l'archive ou vide), qui peuvent avoir des « * ».
// npc.pck sans fichier intérieur : placement_add_files. Vide et `why` si la carte n'a pas ce qu'il faut.
std::vector<std::pair<std::string, std::string>> placement_files(const Placement &p, std::string &why);

// Change la table `file`. Renvoie le nombre de lignes ajoutées ou changées, -1 si elle n'a pas ce qu'il faut.
int placement_apply(CfgBin &cfg, const std::string &file, const Placement &p, PatchTrack &track, std::string &why);

bool placement_is_human(uint32_t who); // d'après chara_base ; sinon un Yo-kai

// Ajoute à npc.pck la position d'un nouveau personnage.
bool placement_add_files(Bytes &pck, const Placement &p, std::string &why);

#endif // YW3MODLOADER_PLACEMENTTABLES_H
