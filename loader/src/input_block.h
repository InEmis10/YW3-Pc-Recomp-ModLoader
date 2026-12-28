#ifndef YW3MODLOADER_INPUT_BLOCK_H
#define YW3MODLOADER_INPUT_BLOCK_H

#include <string>

// Coupe au jeu l'état du clavier, de la souris et de la manette pendant qu'une fenêtre de
// l'interface est ouverte (gui::input_captured()).
//
// La superposition retire déjà les événements (SDL_PollEvent). Mais l'Engine lit aussi l'état
// courant à chaque image : SDL_GetKeyboardState, SDL_GetGamepadButton / Axis, SDL_GetMouseState,
// SDL_GetGlobalMouseState. On détourne ces 5 fonctions (table d'imports d'Engine.exe).
//
// Touches « verrouillées » : tout ce qui est appuyé pendant que la fenêtre est ouverte reste caché
// au jeu jusqu'à son relâchement, même après la fermeture. Sinon la touche qui ferme la fenêtre
// (Échap, B) serait encore vue appuyée quelques images, et ouvrirait le menu du jeu.
bool input_block_install();

// Verrous demandés par les mods (BASE_GAME_INPUT_LOCK / INPUT_LOCK dans yw3mod.h). Chaque mod a
// les siens : verrouiller deux fois puis déverrouiller une fois suffit, et le verrou d'un mod ne
// lève pas celui d'un autre.
//   game : le jeu ne reçoit plus rien, l'interface (fenêtres, F10, mods) si ;
//   all  : personne ne reçoit plus rien, ni le jeu ni l'interface.
enum class InputLock { game = 0, all = 1 };
void input_lock_set(const std::string &owner, InputLock kind, bool on);
bool input_game_blocked(); // fenêtre ouverte, champ actif, ou un verrou game / all
bool input_all_locked();

union SDL_Event;
bool input_is_device_event(const SDL_Event &e); // clavier, texte, souris, manette, tactile, stylet

// pour la table Yw3Api : what = YW3_INPUT_LOCK_GAME ou YW3_INPUT_LOCK_ALL, on = 1 / 0
void api_input_lock(int what, int on);

#endif // YW3MODLOADER_INPUT_BLOCK_H
