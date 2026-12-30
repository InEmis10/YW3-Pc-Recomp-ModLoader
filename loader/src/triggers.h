#ifndef YW3MODLOADER_TRIGGERS_H
#define YW3MODLOADER_TRIGGERS_H

// Déclencheurs posés par les mods sur une carte : zone sphérique (centre, rayon) testée à chaque tick
// avec la position du joueur. Rappels dans le thread du jeu (game_call, script_call y marchent) :
//   YW3_TRIGGER_ENTER : le joueur entre dans la zone ; YW3_TRIGGER_LEAVE : il en sort (ou change de carte) ;
//   YW3_TRIGGER_TALK  : il appuie sur la touche du déclencheur dans la zone (0 = aucune).
// Invisibles : rien n'est affiché sur la carte (pas de PNJ).
#include "yw3mod.h"

#include <string>

void triggers_tick();                         // thread du jeu, à chaque tick
void triggers_forget(const std::string &mod); // mod planté ou arrêté

int triggers_add(const std::string &mod, const Yw3Trigger &trigger); // pour le compte de `mod`
int api_trigger_add(const Yw3Trigger *trigger);
void api_trigger_remove(int id);

#endif // YW3MODLOADER_TRIGGERS_H
