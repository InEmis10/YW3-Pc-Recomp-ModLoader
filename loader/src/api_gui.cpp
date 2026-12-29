#include "api_gui.h"
#include "gui/gui.h"
#include "mod_runtime.h"

#include <cstring>
#include <string>
#include <vector>

namespace {

thread_local bool t_in_frame = false;

SDL_FRect R(Yw3Rect r) { return {r.x, r.y, r.w, r.h}; }
Yw3Rect Y(SDL_FRect r) { return {r.x, r.y, r.w, r.h}; }
gui::Color C(Yw3Color c) { return {c.r, c.g, c.b, c.a}; }
SDL_Texture *T(Yw3Texture *t) { return reinterpret_cast<SDL_Texture *>(t); }
Yw3Texture *Y(SDL_Texture *t) { return reinterpret_cast<Yw3Texture *>(t); }

gui::TextStyle style(Yw3Color c, int flags) {
    gui::TextStyle st;
    st.color = C(c);
    st.outline = flags & YW3_TEXT_OUTLINE;
    st.bigger = flags & YW3_TEXT_BIG ? 1 : 0;
    st.align = flags & YW3_TEXT_CENTER ? gui::Align::center : flags & YW3_TEXT_RIGHT ? gui::Align::right : gui::Align::left;
    return st;
}

// "mod.nom" : chaque mod a ses propres noms d'éléments
std::string scoped(void *ret, const char *name) {
    return runtime_caller(ret) + "." + (name ? name : "");
}

#define CALLER_ADDR __builtin_return_address(0)
#define NEED_FRAME(ret) if (!t_in_frame) return ret

// --- disposition (sans dessin : utilisables partout) ---
void g_metrics(Yw3Metrics *o) {
    if (!o) return;
    const gui::Metrics &m = gui::metrics();
    *o = {m.w, m.h, m.scale, m.pad, m.line, m.char_w, m.button_h, m.outline};
}
Yw3Rect g_centered(float w, float h) { return Y(gui::centered(w, h)); }
Yw3Rect g_top_right(float w, float h) { return Y(gui::top_right(w, h)); }
Yw3Rect g_inset(Yw3Rect r, float d) { return Y(gui::inset(R(r), d)); }

template <SDL_FRect (*F)(SDL_FRect &, float, float)> Yw3Rect cut(Yw3Rect *r, float size, float gap) {
    if (!r) return {};
    SDL_FRect f = R(*r);
    const SDL_FRect out = F(f, size, gap);
    *r = Y(f);
    return Y(out);
}

// --- images ---
Yw3Texture *g_from_rom(const char *archive, const char *image) {
    NEED_FRAME(nullptr);
    return archive && image ? Y(gui::from_rom(archive, image)) : nullptr;
}
__attribute__((noinline)) Yw3Texture *g_from_mod(const char *path) {
    void *ret = CALLER_ADDR;
    NEED_FRAME(nullptr);
    const std::string mod = runtime_caller(ret);
    return !mod.empty() && path ? Y(gui::from_mod(mod.c_str(), path)) : nullptr;
}
void g_texture_size(Yw3Texture *t, float *w, float *h) {
    const SDL_FPoint s = t ? gui::texture_size(T(t)) : SDL_FPoint{0, 0};
    if (w) *w = s.x;
    if (h) *h = s.y;
}
void g_image(Yw3Texture *t, Yw3Rect dst, const Yw3Rect *src, Yw3Color tint) {
    NEED_FRAME();
    if (!t) return;
    const SDL_FRect s = src ? R(*src) : SDL_FRect{};
    gui::image(T(t), R(dst), src ? &s : nullptr, C(tint));
}

// --- dessin ---
void g_fill(Yw3Rect r, Yw3Color c) { NEED_FRAME(); gui::fill(R(r), C(c)); }
void g_box(Yw3Rect r, Yw3Color inside) { NEED_FRAME(); gui::box(R(r), C(inside)); }
void g_text(float x, float y, const char *s, Yw3Color c, int flags) {
    NEED_FRAME();
    if (s) gui::text(x, y, s, style(c, flags));
}
void g_text_scaled(float x, float y, const char *s, Yw3Color c, int flags, float scale) {
    NEED_FRAME();
    if (!s) return;
    gui::TextStyle st = style(c, flags);
    st.shrink = scale > 0.1f ? scale : 0.1f;
    gui::text(x, y, s, st);
}
float g_button_width(const char *label) {
    return (label ? gui::text_width(label) : 0) + gui::metrics().button_h * 0.7f + gui::metrics().pad * 2;
}
float g_text_width(const char *s, int flags) { return s ? gui::text_width(s, flags & YW3_TEXT_BIG ? 1 : 0) : 0; }
float g_text_height(int flags) { return gui::text_height(flags & YW3_TEXT_BIG ? 1 : 0); }
float g_paragraph(Yw3Rect area, const char *s, Yw3Color c) {
    NEED_FRAME(0);
    return s ? gui::paragraph(R(area), s, style(c, 0)) : 0;
}

// --- entrées ---
int g_hotkey(int key) { NEED_FRAME(0); return gui::hotkey(static_cast<SDL_Keycode>(key)); }
int g_key_pressed(int key) { NEED_FRAME(0); return gui::key_pressed(static_cast<SDL_Keycode>(key)); }
int g_hovered(Yw3Rect r) { NEED_FRAME(0); return gui::hovered(R(r)); }
int g_clicked_outside(Yw3Rect r) { NEED_FRAME(0); return gui::clicked_outside(R(r)); }
void g_block(Yw3Rect r) { NEED_FRAME(); gui::block(R(r)); }

// --- éléments ---
__attribute__((noinline)) int g_button(const char *name, Yw3Rect r, const char *label, int selected) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    return gui::button(gui::id(id.c_str()), R(r), label ? label : "", selected != 0);
}
Yw3Rect g_panel(Yw3Rect r, const char *title) {
    NEED_FRAME(r);
    return Y(gui::panel(R(r), title ? title : "", gui::shop_background()));
}
__attribute__((noinline)) int g_list(const char *name, Yw3Rect r, int count, Yw3ListState *st, Yw3ListLabelFn label,
                                     void *user) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    if (!st || !label) return 0;
    gui::ListState s{st->scroll, st->selected};
    const bool changed = gui::list(id.c_str(), R(r), count, s, [&](int i) {
        const char *text = label(i, user);
        return std::string(text ? text : "");
    });
    st->scroll = s.scroll;
    st->selected = s.selected;
    return changed;
}
void g_field(float x, float *y, const char *name, const char *value) {
    NEED_FRAME();
    if (y) gui::field(x, *y, name ? name : "", value ? value : "");
}

__attribute__((noinline)) int g_toggle(const char *name, Yw3Rect r, const char *label, int *value) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    if (!value) return 0;
    bool b = *value != 0;
    const bool changed = gui::toggle(gui::id(id.c_str()), R(r), label ? label : "", b);
    *value = b;
    return changed;
}
__attribute__((noinline)) int g_slider(const char *name, Yw3Rect r, float *value, float min, float max, float step) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    return value ? gui::slider(gui::id(id.c_str()), R(r), *value, min, max, step) : 0;
}
__attribute__((noinline)) int g_tabs(const char *name, Yw3Rect r, const char *const *names, int count, int *current) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    if (!names || !current || count <= 0) return 0;
    std::vector<std::string> list;
    for (int i = 0; i < count; ++i) list.emplace_back(names[i] ? names[i] : "");
    return gui::tabs(id.c_str(), R(r), list, *current, true);
}
__attribute__((noinline)) int g_text_field(const char *name, Yw3Rect r, char *buffer, int size, const char *hint) {
    const std::string id = scoped(CALLER_ADDR, name);
    NEED_FRAME(0);
    if (!buffer || size <= 1) return 0;
    std::string value(buffer, strnlen(buffer, static_cast<size_t>(size)));
    if (!gui::text_field(gui::id(id.c_str()), R(r), value, static_cast<size_t>(size - 1), hint ? hint : "")) return 0;
    std::memcpy(buffer, value.c_str(), value.size() + 1);
    return 1;
}
void g_tooltip(Yw3Rect r, const char *text) { NEED_FRAME(); if (text) gui::tooltip(R(r), text); }
void g_highlight(Yw3Rect r, Yw3Color c) { NEED_FRAME(); gui::highlight(R(r), C(c)); }

const Yw3Gui kGui = {
    g_metrics,
    g_centered, g_top_right, g_inset,
    cut<gui::cut_top>, cut<gui::cut_bottom>, cut<gui::cut_left>, cut<gui::cut_right>,
    g_from_rom, g_from_mod, g_texture_size, g_image,
    g_fill, g_box, g_text, g_text_width, g_text_height, g_paragraph,
    g_hotkey, g_key_pressed, g_hovered, g_clicked_outside, g_block,
    g_button, g_panel, g_list, g_field,
    g_toggle, g_slider, g_tabs, g_text_field, g_tooltip, g_highlight,
    g_button_width, g_text_scaled, // version 8
};

} // namespace

const Yw3Gui *api_gui() { return &kGui; }

void api_gui_set_frame(bool in_frame) { t_in_frame = in_frame; }
