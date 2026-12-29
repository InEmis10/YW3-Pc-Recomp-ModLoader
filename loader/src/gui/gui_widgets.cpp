// Éléments tout faits : bouton, fenêtre, liste défilante, ligne « étiquette : valeur ».
#include "gui_internal.h"

#include <algorithm>
#include <vector>
#include <cmath>

namespace gui {
namespace {

using detail::state;

// Pilules du menu titre (data/menu/title_d00_a.xa / 000.xi), 54 x 36.
constexpr SDL_FRect kPillBlue{377, 130, 54, 36};
constexpr SDL_FRect kPillOrange{321, 130, 54, 36};
constexpr float kPillCap = 18;  // bords gauche / droit qui ne s'étirent pas
constexpr float kPillEdge = 12; // bords haut / bas

constexpr Color kFlat{24, 28, 40, 200}, kFlatHover{50, 60, 90, 230};

SDL_FRect intersect(const SDL_FRect &a, const SDL_FRect &b) {
    const float x0 = std::max(a.x, b.x), y0 = std::max(a.y, b.y);
    const float x1 = std::min(a.x + a.w, b.x + b.w), y1 = std::min(a.y + a.h, b.y + b.h);
    return {x0, y0, std::max(0.0f, x1 - x0), std::max(0.0f, y1 - y0)};
}

// Bouton dessiné dans `r`, cliquable dans `hit` (la partie visible quand il est découpé).
bool button_impl(Id id, const SDL_FRect &r, const SDL_FRect &hit, const std::string &label, bool selected) {
    detail::State &s = state();
    const Metrics &m = s.metrics;
    block(hit);
    if (s.frame.down && contains(hit, s.frame.down_pos)) s.active = id;
    const bool clicked = s.frame.up && s.active == id && contains(hit, s.frame.up_pos);
    const bool hover = contains(hit, s.frame.mouse);
    const bool pressed = s.active == id && hover && !s.frame.up;

    if (SDL_Texture *skin = from_rom(YW3_BG_TITLE_PILLS)) {
        const Uint8 shade = pressed ? 200 : 255;
        image_9grid(skin, selected || hover ? kPillOrange : kPillBlue, r, kPillCap, kPillCap, kPillEdge, kPillEdge,
                    {shade, shade, shade, 255});
    } else {
        box(r, selected || hover ? kFlatHover : kFlat, r.h / 2, std::max(1.0f, m.scale - 1));
    }

    // libellé centré ; trop large : réduit (jusqu'à 65 %), puis raccourci s'il dépasse encore
    const float room = r.w - r.h * 0.7f;
    const float full = text_width(label);
    TextStyle st;
    st.outline = true;
    st.align = Align::center;
    std::string text_ = label;
    if (full > room && full > 0) {
        st.shrink = std::max(0.65f, room / full);
        if (full * st.shrink > room) text_ = fit(label, room / st.shrink);
    }
    text(r.x + r.w / 2, r.y + (r.h - text_height() * st.shrink) / 2 + (pressed ? m.scale : 0), text_, st);
    return clicked;
}

} // namespace

Id id(const char *name, int index) {
    uint64_t h = 1469598103934665603ull; // FNV-1a
    for (const char *c = name; c && *c; ++c) h = (h ^ static_cast<unsigned char>(*c)) * 1099511628211ull;
    return (h ^ static_cast<uint64_t>(index + 1)) * 1099511628211ull;
}

bool button(Id id, const SDL_FRect &r, const std::string &label, bool selected) {
    return button_impl(id, r, r, label, selected);
}

SDL_FRect panel(const SDL_FRect &r, const std::string &title, const Background &bg) {
    const Metrics &m = metrics();
    capture_all();
    block(r);
    background(r, bg);
    const float header = bg.header > 0 ? bg.header * m.button_h : text_height(1) + m.pad * 3;
    TextStyle st;
    st.outline = true;
    st.bigger = 1;
    text(r.x + m.button_h * 0.6f, r.y + (bg.header > 0 ? header * 0.22f : m.pad * 1.5f), title, st);
    return {r.x + m.pad * 3, r.y + header + m.pad, r.w - m.pad * 6, r.h - header - m.pad * 2};
}

bool list(const char *name, const SDL_FRect &r, int count, ListState &st, const std::function<std::string(int)> &label,
          bool keyboard) {
    const Metrics &m = metrics();
    bool changed = false;
    block(r);
    box(r);

    const float row_h = m.button_h * 0.85f, step = row_h + m.pad * 0.6f;
    const float content = count * step;
    const float max_scroll = std::max(0.0f, content - r.h + m.pad);

    st.scroll -= wheel(r) * step;
    if (keyboard && count > 0 && (key_pressed(SDLK_UP) || key_pressed(SDLK_DOWN))) {
        st.selected = (st.selected + (key_pressed(SDLK_DOWN) ? 1 : count - 1)) % count;
        const float top = st.selected * step;
        if (top < st.scroll) st.scroll = top;
        if (top + step > st.scroll + r.h) st.scroll = top + step - r.h;
        changed = true;
    }
    st.scroll = std::clamp(st.scroll, 0.0f, max_scroll);
    st.selected = count > 0 ? std::clamp(st.selected, 0, count - 1) : 0;

    const bool bar = max_scroll > 0;
    const float bar_w = bar ? std::max(3.0f, m.scale * 3) : 0;
    clip(r);
    for (int i = 0; i < count; ++i) {
        const SDL_FRect row{r.x + m.pad * 0.5f, r.y + m.pad * 0.5f + i * step - st.scroll, r.w - m.pad - bar_w, row_h};
        const SDL_FRect hit = intersect(row, r);
        if (hit.h <= 0) continue;
        if (button_impl(id(name, i), row, hit, label(i), i == st.selected) && st.selected != i) {
            st.selected = i;
            changed = true;
        }
    }
    unclip();

    if (bar) { // ascenseur
        const float track = r.h - m.pad;
        const float thumb = std::max(m.button_h * 0.5f, track * r.h / content);
        const float y = r.y + m.pad * 0.5f + (track - thumb) * (st.scroll / max_scroll);
        fill({r.x + r.w - bar_w - 2, r.y + m.pad * 0.5f, bar_w, track}, {255, 255, 255, 40});
        fill({r.x + r.w - bar_w - 2, y, bar_w, thumb}, color::accent);
    }
    return changed;
}

// --- interrupteur ---------------------------------------------------------------------------------
bool toggle(Id id, const SDL_FRect &r, const std::string &label, bool &value) {
    detail::State &s = state();
    const Metrics &m = s.metrics;
    block(r);
    if (s.frame.down && contains(r, s.frame.down_pos)) s.active = id;
    const bool clicked = s.frame.up && s.active == id && contains(r, s.frame.up_pos);
    if (clicked) value = !value;

    // interrupteur : piste arrondie (verte si oui) et bouton rond qui glisse
    const float th = std::min(r.h, m.button_h * 0.8f), tw = th * 1.9f;
    const SDL_FRect track{r.x + r.w - tw, r.y + (r.h - th) / 2, tw, th};
    box(track, value ? Color{70, 170, 60, 255} : Color{40, 44, 60, 230}, th / 2, std::max(1.0f, m.scale));
    const float k = th - m.scale * 4;
    const SDL_FRect knob{value ? track.x + track.w - k - m.scale * 2 : track.x + m.scale * 2, track.y + m.scale * 2, k, k};
    rounded(knob, k / 2, hovered(r) ? Color{255, 230, 160, 255} : color::white);

    TextStyle st;
    st.outline = true;
    text(r.x, r.y + (r.h - text_height()) / 2, fit(label, r.w - tw - m.pad * 2), st);
    return clicked;
}

// --- curseur ---------------------------------------------------------------------------------------
bool slider(Id id, const SDL_FRect &r, float &value, float min, float max, float step) {
    detail::State &s = state();
    const Metrics &m = s.metrics;
    if (max <= min) return false;
    block(r);
    const float old = value;

    const float knob = std::min(r.h, m.button_h * 0.8f);
    const float x0 = r.x + knob / 2, x1 = r.x + r.w - knob / 2;
    if (s.frame.down && contains(r, s.frame.down_pos)) s.active = id;
    if (s.active == id) { // glissé (jusqu'au relâchement, même hors du curseur)
        const float t = std::clamp((s.frame.mouse.x - x0) / std::max(1.0f, x1 - x0), 0.0f, 1.0f);
        value = min + t * (max - min);
    }
    const float nudge = step > 0 ? step : (max - min) / 20;
    if (hovered(r)) {
        value += wheel(r) * nudge;
        if (key_pressed(SDLK_RIGHT)) value += nudge;
        if (key_pressed(SDLK_LEFT)) value -= nudge;
    }
    if (step > 0) value = min + std::round((value - min) / step) * step;
    value = std::clamp(value, min, max);

    // piste, partie remplie, bouton
    const float th = std::max(4.0f, knob * 0.35f);
    const SDL_FRect track{x0, r.y + (r.h - th) / 2, x1 - x0, th};
    box(track, {30, 34, 48, 230}, th / 2, std::max(1.0f, m.scale - 1));
    const float kx = x0 + (value - min) / (max - min) * (x1 - x0);
    rounded({x0, track.y, kx - x0, th}, th / 2, color::accent);
    const SDL_FRect k{kx - knob / 2, r.y + (r.h - knob) / 2, knob, knob};
    box(k, s.active == id || hovered(r) ? Color{255, 230, 160, 255} : color::white, knob / 2, std::max(1.0f, m.scale));
    return value != old;
}

bool slider(Id id, const SDL_FRect &r, int &value, int min, int max, int step) {
    float v = static_cast<float>(value);
    slider(id, r, v, static_cast<float>(min), static_cast<float>(max), static_cast<float>(std::max(1, step)));
    const int out = static_cast<int>(std::lround(v));
    const bool changed = out != value;
    value = out;
    return changed;
}

// --- onglets -----------------------------------------------------------------------------------------
bool tabs(const char *name, const SDL_FRect &r, const std::vector<std::string> &names, int &current, bool keyboard) {
    const Metrics &m = metrics();
    const int n = static_cast<int>(names.size());
    if (n == 0) return false;
    const int old = current;
    if (keyboard && key_pressed(SDLK_PAGEDOWN)) current = (current + 1) % n;
    if (keyboard && key_pressed(SDLK_PAGEUP)) current = (current + n - 1) % n;

    // largeur naturelle de chaque onglet ; s'ils ne tiennent pas tous, ils se partagent la ligne
    // (les boutons réduisent alors leur texte) au lieu de faire disparaître les derniers
    std::vector<float> widths(static_cast<size_t>(n));
    float total = m.pad * static_cast<float>(n - 1);
    for (int i = 0; i < n; ++i) total += widths[static_cast<size_t>(i)] = std::max(text_width(names[i]) + m.button_h, m.button_h * 3);
    if (total > r.w) std::fill(widths.begin(), widths.end(), (r.w - m.pad * static_cast<float>(n - 1)) / static_cast<float>(n));

    SDL_FRect row = r;
    for (int i = 0; i < n; ++i) {
        const float w = std::min(widths[static_cast<size_t>(i)], row.w);
        if (w <= 0) break;
        if (button(id(name, i), cut_left(row, w, m.pad), names[i], i == current)) current = i;
    }
    current = std::clamp(current, 0, n - 1);
    return current != old;
}

// --- champ de saisie -----------------------------------------------------------------------------------
bool text_field_active(Id id) { return state().focus == id; }

bool text_field(Id id, const SDL_FRect &r, std::string &value, size_t max_bytes, const std::string &hint) {
    detail::State &s = state();
    const Metrics &m = s.metrics;
    block(r);
    const std::string old = value;

    if (s.frame.down) { // un clic dedans prend la main, ailleurs la rend
        if (contains(r, s.frame.down_pos)) s.focus = id;
        else if (s.focus == id) s.focus = 0;
    }
    const bool active = s.focus == id;
    if (active) {
        s.focus_drawn = true;
        for (char c : s.frame.text)
            if (value.size() < max_bytes && static_cast<unsigned char>(c) >= 0x20) value += c;
        for (SDL_Keycode k : s.frame.keys) {
            if (k == SDLK_BACKSPACE && !value.empty()) {
                size_t n = value.size() - 1;
                while (n > 0 && (static_cast<unsigned char>(value[n]) & 0xC0) == 0x80) --n; // caractère UTF-8 entier
                value.erase(n);
            } else if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_ESCAPE) {
                s.focus = 0;
            }
        }
        // ne pas couper au milieu d'un caractère UTF-8 à la limite de taille
        while (!value.empty() && (static_cast<unsigned char>(value.back()) & 0xC0) == 0xC0) value.pop_back();
    }

    box(r, active ? Color{10, 12, 20, 200} : color::shade, -1, std::max(1.0f, m.scale - (active ? 0 : 1)));
    if (active) highlight(r);
    const SDL_FRect in = inset(r, m.pad);
    const float y = r.y + (r.h - text_height()) / 2;
    clip(in);
    if (value.empty() && !active) {
        text(in.x, y, hint, {color::text_dim});
    } else {
        // le bout du texte reste visible quand il dépasse
        const float w = text_width(value);
        const float x = w > in.w - m.char_w ? in.x + in.w - m.char_w - w : in.x;
        text(x, y, value);
        if (active && (s.frame_no / 30) % 2 == 0) fill({x + w + 1, y, std::max(1.0f, m.scale), text_height()}, color::white);
    }
    unclip();
    return value != old;
}

void field(float x, float &y, const std::string &name, const std::string &value) {
    const Metrics &m = metrics();
    text(x, y, name, {color::accent});
    text(x + text_width(name) + m.char_w, y, value.empty() ? "-" : value);
    y += m.line;
}

} // namespace gui
