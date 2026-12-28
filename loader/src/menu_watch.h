#ifndef YW3MODLOADER_MENU_WATCH_H
#define YW3MODLOADER_MENU_WATCH_H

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

#endif // YW3MODLOADER_MENU_WATCH_H
