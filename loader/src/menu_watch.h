#ifndef YW3MODLOADER_MENU_WATCH_H
#define YW3MODLOADER_MENU_WATCH_H
#include <cstdint>

// Sait si le jeu est sur l'écran titre, en regardant quelles archives de menu il lit dans la ROM.
//
// L'Engine lit le .3ds avec fopen / _wfopen + fread (CRT, importés par Engine.exe) : on intercepte
// ces fonctions, et à chaque lecture on regarde quel fichier de data/menu/ se trouve à cette position.
//   - data/menu/title_*        -> écran titre
//   - un autre menu (sauf *_cmn*, communs à tous les menus) -> plus sur l'écran titre
//     (sélecteur de sauvegarde mm_save_*, menus du jeu, bustup des dialogues...)

// À appeler dans DllMain, avant que l'Engine n'ouvre la ROM.
bool menu_watch_install();

// true si l'écran titre est affiché.
bool menu_watch_on_title();

// false si la ROM n'a jamais été vue s'ouvrir : la détection ne marche pas (on ne sait rien).
bool menu_watch_active();

// Nombre de lectures de la bannière de victoire (data/menu/battle_telop/<langue>/battle_win.xi) depuis le
// lancement : elle n'est lue qu'après un combat gagné (constaté en jeu). Sert à YW3_EVENT_BATTLE_END.
uint32_t menu_watch_victories();
// Pareil pour la bannière de défaite (battle_lose.xi).
uint32_t menu_watch_defeats();

#endif // YW3MODLOADER_MENU_WATCH_H
