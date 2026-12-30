#ifndef YW3MODLOADER_OVERLAY_H
#define YW3MODLOADER_OVERLAY_H

// Surcouche PC du chargeur, dessinée par-dessus l'image du jeu : un bouton "Mods" en haut à droite
// de la fenêtre, qui ouvre une grande fenêtre centrée : liste des mods à gauche (défilante),
// informations du mod choisi à droite (info.json).
//
//   - dessin  : détour de SDL_RenderPresent (on dessine, puis on laisse l'Engine afficher)
//   - entrées : détour de SDL_PollEvent (les clics sur la surcouche ne vont pas au jeu)
//   - F10 (réglable : Data\mods\yw3_modloader.ini) ouvre / ferme la liste, Échap la ferme.
#include <string>
#include <vector>

#include "mod_info.h"

// À appeler dans DllMain : pose les deux détours. false si l'un d'eux n'a pas pu être posé.
bool overlay_install();

// La liste affichée dans la fenêtre "Mods" (copiée : la liste d'origine peut disparaître).
void overlay_set_mods(const std::vector<ModInfo> &mods);

// Un message du chargeur, montré en bas à droite à l'arrivée sur l'écran titre.
void overlay_note(const std::string &text);

#endif // YW3MODLOADER_OVERLAY_H
