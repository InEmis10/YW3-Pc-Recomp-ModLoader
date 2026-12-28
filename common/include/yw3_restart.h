#ifndef YW3MODLOADER_RESTART_H
#define YW3MODLOADER_RESTART_H

// Redémarrage du jeu (bouton « Redémarrer » de la fenêtre « Mods »).
//
// Le chargeur arrête Engine.exe avec ce code de sortie ; le lanceur (YW3Mods.exe), qui attend la fin
// du jeu, le reconnaît et relance le jeu avec les mêmes arguments. Les mods activés / désactivés
// (fichiers "disabled") sont alors pris en compte.
constexpr unsigned long YW3_RESTART_EXIT_CODE = 0x59573352; // "YW3R"

#endif // YW3MODLOADER_RESTART_H
