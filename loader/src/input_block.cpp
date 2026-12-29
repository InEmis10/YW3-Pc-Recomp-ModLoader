#include "input_block.h"
#include "gui/gui.h"
#include "logger.h"
#include "loader_config.h"
#include "mod_runtime.h"
#include "pe_patch.h"
#include "yw3mod.h"

#include <atomic>
#include <cstdlib>
#include <map>
#include <mutex>
#include <set>
#include <utility>

namespace {

std::mutex g_mutex; // l'Engine peut lire les entrées depuis plusieurs threads

// --- verrous des mods --------------------------------------------------------------------------------
std::mutex g_lock_mutex;
std::set<std::string> g_owners[2]; // [InputLock] : mods qui tiennent ce verrou
std::atomic<bool> g_locked[2] = {false, false};

// ce que voient les fonctions d'état : faut-il cacher les entrées au jeu ?
bool hide_from_game() { return input_game_blocked(); }

// --- clavier ---------------------------------------------------------------------------------------
using GetKeyboardStateFn = const bool *(*)(int *numkeys);
GetKeyboardStateFn real_keyboard = nullptr;
bool g_key_latched[SDL_SCANCODE_COUNT] = {}; // appuyée pendant la capture, pas encore relâchée
bool g_key_out[SDL_SCANCODE_COUNT] = {};     // ce que le jeu voit

const bool *my_keyboard(int *numkeys) {
    int n = 0;
    const bool *real = real_keyboard(&n);
    if (numkeys) *numkeys = n;
    if (!real) return real;
    const int count = n < SDL_SCANCODE_COUNT ? n : SDL_SCANCODE_COUNT;
    const bool captured = hide_from_game();

    // la touche de la fenêtre « Mods » n'est jamais pour le jeu (ex. F10 = vidage des textures de
    // Clockwork) : l'événement est déjà retiré (gui::feed), on la retire aussi de l'état du clavier
    const int ours = config_mods_scancode();

    std::lock_guard<std::mutex> lock(g_mutex);
    bool any_latched = false;
    for (int k = 0; k < count; ++k) {
        if (captured && real[k]) g_key_latched[k] = true;
        if (!real[k]) g_key_latched[k] = false;
        any_latched |= g_key_latched[k];
        g_key_out[k] = captured ? false : real[k] && !g_key_latched[k];
    }
    const bool hide_ours = ours < count && real[ours];
    if (hide_ours) g_key_out[ours] = false;
    // tableau de SDL tel quel quand rien n'est caché (le jeu peut garder le pointeur)
    return captured || any_latched || hide_ours ? g_key_out : real;
}

// --- manette ---------------------------------------------------------------------------------------
using GetGamepadButtonFn = bool (*)(SDL_Gamepad *, SDL_GamepadButton);
using GetGamepadAxisFn = Sint16 (*)(SDL_Gamepad *, SDL_GamepadAxis);
GetGamepadButtonFn real_button = nullptr;
GetGamepadAxisFn real_axis = nullptr;
std::map<std::pair<SDL_Gamepad *, int>, bool> g_button_latched;
std::map<std::pair<SDL_Gamepad *, int>, bool> g_axis_latched;
constexpr int kAxisDeadZone = 8000; // en dessous : stick au repos / gâchette relâchée

bool my_button(SDL_Gamepad *pad, SDL_GamepadButton button) {
    const bool real = real_button(pad, button);
    const bool captured = hide_from_game();
    std::lock_guard<std::mutex> lock(g_mutex);
    bool &latched = g_button_latched[{pad, static_cast<int>(button)}];
    if (captured && real) latched = true;
    if (!real) latched = false;
    return !captured && real && !latched;
}

Sint16 my_axis(SDL_Gamepad *pad, SDL_GamepadAxis axis) {
    const Sint16 real = real_axis(pad, axis);
    const bool active = std::abs(static_cast<int>(real)) >= kAxisDeadZone;
    const bool captured = hide_from_game();
    std::lock_guard<std::mutex> lock(g_mutex);
    bool &latched = g_axis_latched[{pad, static_cast<int>(axis)}];
    if (captured && active) latched = true;
    if (!active) latched = false;
    return captured || latched ? 0 : real;
}

// --- souris (l'écran tactile de la 3DS) : la position passe, les boutons non --------------------------
using GetMouseStateFn = SDL_MouseButtonFlags (*)(float *x, float *y);
GetMouseStateFn real_mouse = nullptr, real_global_mouse = nullptr;
SDL_MouseButtonFlags g_mouse_latched = 0, g_global_latched = 0;

SDL_MouseButtonFlags filter_mouse(SDL_MouseButtonFlags real, SDL_MouseButtonFlags &latched) {
    const bool captured = hide_from_game();
    std::lock_guard<std::mutex> lock(g_mutex);
    if (captured) latched |= real;
    latched &= real; // relâché : plus verrouillé
    return captured ? 0 : real & ~latched;
}

SDL_MouseButtonFlags my_mouse(float *x, float *y) { return filter_mouse(real_mouse(x, y), g_mouse_latched); }
SDL_MouseButtonFlags my_global_mouse(float *x, float *y) {
    return filter_mouse(real_global_mouse(x, y), g_global_latched);
}

template <class F> bool patch(const char *name, F mine, F &real) {
    return patch_import("SDL3.dll", name, reinterpret_cast<void *>(mine), reinterpret_cast<void **>(&real));
}

} // namespace

void input_lock_set(const std::string &owner, InputLock kind, bool on) {
    const int k = static_cast<int>(kind);
    std::lock_guard<std::mutex> lock(g_lock_mutex);
    const bool changed = on ? g_owners[k].insert(owner).second : g_owners[k].erase(owner) != 0;
    g_locked[k] = !g_owners[k].empty();
    if (changed)
        log("[%s] entrees %s %s", owner.empty() ? "?" : owner.c_str(),
            kind == InputLock::all ? "(toutes)" : "(jeu)", on ? "verrouillees" : "deverrouillees");
}

bool input_all_locked() { return g_locked[1].load(); }

bool input_game_blocked() { return gui::input_captured() || g_locked[0].load() || g_locked[1].load(); }

bool input_is_device_event(const SDL_Event &e) {
    const Uint32 t = e.type;
    return (t >= SDL_EVENT_KEY_DOWN && t < SDL_EVENT_MOUSE_MOTION) ||     // clavier, saisie de texte
           (t >= SDL_EVENT_MOUSE_MOTION && t <= SDL_EVENT_MOUSE_WHEEL) || // souris (pas ajout / retrait)
           t == SDL_EVENT_JOYSTICK_AXIS_MOTION || t == SDL_EVENT_JOYSTICK_BALL_MOTION ||
           t == SDL_EVENT_JOYSTICK_HAT_MOTION || t == SDL_EVENT_JOYSTICK_BUTTON_DOWN ||
           t == SDL_EVENT_JOYSTICK_BUTTON_UP || t == SDL_EVENT_GAMEPAD_AXIS_MOTION ||
           t == SDL_EVENT_GAMEPAD_BUTTON_DOWN || t == SDL_EVENT_GAMEPAD_BUTTON_UP ||
           (t >= SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN && t <= SDL_EVENT_GAMEPAD_SENSOR_UPDATE) ||
           (t >= SDL_EVENT_FINGER_DOWN && t <= SDL_EVENT_FINGER_LAST) ||
           (t >= SDL_EVENT_PEN_PROXIMITY_IN && t <= SDL_EVENT_PEN_LAST);
}

__attribute__((noinline)) void api_input_lock(int what, int on) {
    const std::string id = runtime_caller(__builtin_return_address(0));
    if (what != YW3_INPUT_LOCK_GAME && what != YW3_INPUT_LOCK_ALL) {
        log("[%s] input_lock(%d) refuse : verrou inconnu", id.empty() ? "?" : id.c_str(), what);
        return;
    }
    input_lock_set(id, what == YW3_INPUT_LOCK_ALL ? InputLock::all : InputLock::game, on != 0);
}

bool input_block_install() {
    struct { const char *name; bool ok; } r[] = {
        {"SDL_GetKeyboardState", patch("SDL_GetKeyboardState", &my_keyboard, real_keyboard)},
        {"SDL_GetGamepadButton", patch("SDL_GetGamepadButton", &my_button, real_button)},
        {"SDL_GetGamepadAxis", patch("SDL_GetGamepadAxis", &my_axis, real_axis)},
        {"SDL_GetMouseState", patch("SDL_GetMouseState", &my_mouse, real_mouse)},
        {"SDL_GetGlobalMouseState", patch("SDL_GetGlobalMouseState", &my_global_mouse, real_global_mouse)},
    };
    int ok = 0;
    for (const auto &e : r) {
        ok += e.ok;
        if (!e.ok) log("entrees : %s introuvable, non bloque", e.name);
    }
    log("entrees : %d/5 fonctions d'etat interceptees (clavier, manette, souris)", ok);
    return ok == 5;
}
