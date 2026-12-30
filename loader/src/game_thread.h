#ifndef YW3MODLOADER_GAME_THREAD_H
#define YW3MODLOADER_GAME_THREAD_H

// Le thread du jeu : celui qui exécute le code ARM recompilé.
//
// Les fonctions du jeu ne s'appellent que dans ce thread, avec une pile ARM valable (ctx->r[13]).
// Le chargeur garde le contexte ARM « en cours » de ce thread :
//   - dans YW3_EVENT_GAME_TICK : à chaque tour de la boucle principale du jeu (f_001042e4), après
//     l'image (détour de f_001154c0, voir game_thread.cpp) ;
//   - dans tout détour posé avec api->hook (le relais de hook_chain le note) ;
//   - dans api->run_on_game et les minuteurs (api->after / every), exécutés au tick.
// api->game_call s'en sert : il copie ce contexte, place les arguments et appelle la fonction.
//
// Sauvegardes : YW3_EVENT_SAVE_WRITTEN vient de la surveillance du dossier Data\games\...\save
// (fichiers game<N>.yw). YW3_EVENT_SAVE_LOADED vient d'un détour de f_007614dc, qui lit une partie
// (appelée au choix de la sauvegarde, constaté en jeu) ; son nom de fichier donne le numéro.
#include "recomp.h"
#include "yw3mod.h"

#include <functional>
#include <string>

// Contexte ARM en cours dans ce thread (pile d'appels imbriqués).
struct GameCtxScope {
    explicit GameCtxScope(Ctx *ctx);
    ~GameCtxScope();
    GameCtxScope(const GameCtxScope &) = delete;
    GameCtxScope &operator=(const GameCtxScope &) = delete;
    Ctx *prev;
    uint32_t prev_scratch; // place prise par api_game_scratch dans la portée englobante
};
Ctx *game_ctx_current(); // NULL hors du thread du jeu (ou hors détour / tick)
uint8_t *game_mem();      // mémoire 3DS (mem + adresse ARM), NULL avant game_thread_install

// Pose les détours du chargeur (tick, sauvegarde) et lance la surveillance des sauvegardes.
// find : recherche d'une fonction recompilée par adresse ARM.
void game_thread_install(RecompFn (*find)(uint32_t), uint8_t *mem);

// Travail du chargeur lui-même à faire dans le thread du jeu, au prochain tick (game_call y marche,
// et chaque travail a sa propre zone game_scratch). Sans protection contre les plantages.
void game_thread_post(std::function<void()> work);

// Comme game_call, pour les fonctions qui prennent un flottant (s0) ou plus de quatre arguments (pile).
uint32_t game_call_stack(uint32_t arm_addr, const uint32_t (&args)[4], float s0, const uint32_t *stack, uint32_t count);

// Oublie les tâches et minuteurs d'un mod (mod planté).
void game_thread_forget(const std::string &mod);

// --- fonctions de Yw3Api ---
uint32_t api_game_call(uint32_t arm_addr, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
int api_run_on_game(Yw3EventFn fn, void *user);
int api_after(uint32_t ms, Yw3EventFn fn, void *user);
int api_every(uint32_t ms, Yw3EventFn fn, void *user);
void api_cancel(int timer);
int api_on_game_thread(void);
uint32_t api_game_scratch(uint32_t size);

#endif // YW3MODLOADER_GAME_THREAD_H
