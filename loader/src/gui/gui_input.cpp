// Entrées et cycle d'une image.
//
// Les événements arrivent dans feed (détour de SDL_PollEvent) entre deux images. feed décide tout de
// suite s'il les prend au jeu, d'après ce que l'image précédente a déclaré (zones bloquées, fenêtre
// modale, raccourcis). Ils sont ensuite rejoués à l'image suivante, quand les éléments sont dessinés.
#include "gui_internal.h"

#include <algorithm>
#include <atomic>
#include <cmath>

namespace gui {
namespace detail {

State &state() {
    static State s;
    return s;
}

SDL_Renderer *renderer() { return state().renderer; }

} // namespace detail

namespace {

using detail::state;

std::atomic<bool> g_captured{false}; // copie de modal || focus, pour input_captured()

bool over_blocked(const detail::State &s, SDL_FPoint p) {
    return std::any_of(s.blocked.begin(), s.blocked.end(), [&](const SDL_FRect &r) { return contains(r, p); });
}

// Navigation à la manette dans une fenêtre modale : les boutons deviennent des touches.
// Disposition Xbox (SDL) : A = bas, B = droite. Sur une manette Nintendo, A et B sont inversés.
SDL_Keycode pad_nav_key(int button) {
    switch (button) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return SDLK_UP;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return SDLK_DOWN;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return SDLK_LEFT;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return SDLK_RIGHT;
    case SDL_GAMEPAD_BUTTON_SOUTH: return SDLK_RETURN;
    case SDL_GAMEPAD_BUTTON_EAST: return SDLK_ESCAPE;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return SDLK_PAGEUP;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return SDLK_PAGEDOWN;
    default: return SDLK_UNKNOWN;
    }
}

} // namespace

const Metrics &metrics() { return state().metrics; }

void begin_frame(SDL_Renderer *r, float density) {
    detail::State &s = state();
    s.mutex.lock(); // relâché dans end_frame : feed attend la fin du dessin
    s.renderer = r;
    s.density = density > 0 ? density : 1;

    int w = 0, h = 0;
    sdl.SDL_GetRenderOutputSize(r, &w, &h);
    Metrics &m = s.metrics;
    m.w = static_cast<float>(w);
    m.h = static_cast<float>(h);
    m.scale = std::max(1.0f, std::floor(m.h / 400.0f));
    m.pad = 6 * m.scale;
    m.line = 12 * m.scale;
    m.char_w = 8 * m.scale;
    m.button_h = 27 * m.scale;
    m.outline = std::max(2.0f, 2 * m.scale);

    s.frame = s.pending;
    s.pending = {};
    s.pending.mouse = s.frame.mouse;
    s.blocked_next.clear();
    s.modal_next = false;
    s.hotkeys_next.clear();
}

void end_frame() {
    detail::State &s = state();

    // infobulle : après un court moment au même endroit, par-dessus tout le reste
    if (!s.tip.empty() && s.tip == s.tip_last) ++s.tip_frames;
    else s.tip_frames = 0;
    if (!s.tip.empty() && s.tip_frames > 25) detail::draw_tooltip(s.tip, s.frame.mouse);
    s.tip_last.swap(s.tip);
    s.tip.clear();

    // champ de saisie : perd la main s'il n'est plus dessiné ; saisie de texte SDL selon le besoin
    if (!s.focus_drawn) s.focus = 0;
    s.focus_drawn = false;
    const bool want_text = s.focus != 0;
    if (want_text != s.text_input_on) {
        if (SDL_Window *win = sdl.SDL_GetRenderWindow(s.renderer)) {
            if (want_text) sdl.SDL_StartTextInput(win);
            else sdl.SDL_StopTextInput(win);
        }
        s.text_input_on = want_text;
    }
    ++s.frame_no;

    if (s.frame.up) s.active = 0; // un clic se termine : plus d'élément actif
    s.blocked.swap(s.blocked_next);
    s.modal = s.modal_next;
    g_captured = s.modal || s.focus != 0;
    s.hotkeys.swap(s.hotkeys_next);
    s.mutex.unlock();
}

namespace {
std::mutex g_game_keys_mutex;
std::vector<SDL_Keycode> g_game_keys;
void note_game_key(SDL_Keycode k) {
    std::lock_guard<std::mutex> lock(g_game_keys_mutex);
    if (g_game_keys.size() < 64) g_game_keys.push_back(k);
}
} // namespace

std::vector<SDL_Keycode> take_game_keys() {
    std::lock_guard<std::mutex> lock(g_game_keys_mutex);
    std::vector<SDL_Keycode> out;
    out.swap(g_game_keys);
    return out;
}

bool feed(const SDL_Event &e) {
    detail::State &s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    detail::Input &in = s.pending;
    switch (e.type) {
    case SDL_EVENT_MOUSE_MOTION:
        in.mouse = {e.motion.x * s.density, e.motion.y * s.density};
        return s.modal;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        const SDL_FPoint p{e.button.x * s.density, e.button.y * s.density};
        in.mouse = p;
        if (e.button.button != SDL_BUTTON_LEFT) return s.modal || over_blocked(s, p);
        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            if (!in.down) { in.down = true; in.down_pos = p; }
            s.press_ours = s.modal || over_blocked(s, p);
            return s.press_ours;
        }
        in.up = true;
        in.up_pos = p;
        const bool ours = s.press_ours || s.modal; // relâchement d'un clic commencé chez nous
        s.press_ours = false;
        return ours;
    }
    case SDL_EVENT_MOUSE_WHEEL:
        if (!(s.modal || over_blocked(s, in.mouse))) return false;
        in.wheel += e.wheel.y;
        return true;
    case SDL_EVENT_KEY_DOWN: {
        if (!e.key.repeat || s.modal || s.focus) in.keys.push_back(e.key.key);
        const bool ours = s.modal || s.focus || s.hotkeys.count(e.key.key) != 0;
        if (!ours && !e.key.repeat) note_game_key(e.key.key);
        return ours;
    }
    case SDL_EVENT_KEY_UP:
        return s.modal || s.focus || s.hotkeys.count(e.key.key) != 0;
    case SDL_EVENT_TEXT_INPUT:
        if (!s.focus || !e.text.text) return false;
        in.text += e.text.text;
        return true;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    case SDL_EVENT_GAMEPAD_BUTTON_UP: {
        const auto always = s.pad_always.find(e.gbutton.button);
        if (always != s.pad_always.end() && s.hotkeys.count(always->second)) { // ex. R3 -> F10
            if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) in.keys.push_back(always->second);
            return true;
        }
        if (!s.modal) {
            if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH)
                note_game_key(SDLK_RETURN);
            return false;
        }
        const SDL_Keycode k = pad_nav_key(e.gbutton.button);
        if (k != SDLK_UNKNOWN && e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) in.keys.push_back(k);
        return true; // fenêtre modale : le jeu ne voit pas la manette
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        return s.modal;
    default:
        return false;
    }
}

SDL_FPoint mouse() { return state().frame.mouse; }

bool hovered(const SDL_FRect &r) { return contains(r, state().frame.mouse); }

bool key_pressed(SDL_Keycode key) {
    const auto &k = state().frame.keys;
    return std::find(k.begin(), k.end(), key) != k.end();
}

bool hotkey(SDL_Keycode key) {
    state().hotkeys_next.insert(key);
    return key_pressed(key);
}

float wheel(const SDL_FRect &r) { return hovered(r) ? state().frame.wheel : 0; }

bool clicked_outside(const SDL_FRect &r) {
    const detail::State &s = state();
    return s.frame.down && !contains(r, s.frame.down_pos) && s.active == 0;
}

void block(const SDL_FRect &r) { state().blocked_next.push_back(r); }

void capture_all() { state().modal_next = true; }

void tooltip(const SDL_FRect &r, const std::string &text) {
    if (!text.empty() && hovered(r)) state().tip = text;
}

void pad_bind(int button, SDL_Keycode key) { state().pad_always[button] = key; }

bool input_captured() { return g_captured.load(); }

} // namespace gui
