// Superposition : branche la bibliothèque gui sur le jeu (détours SDL) et décrit la fenêtre « Mods ».
#define NOMINMAX // windows.h ne doit pas définir min / max (std::max)
#include <windows.h>

#include "overlay.h"
#include "pe_patch.h"
#include "sdl_api.h"
#include "logger.h"
#include "menu_watch.h"
#include "gui/gui.h"
#include "yw3_restart.h"
#include "api_gui.h"
#include "mod_runtime.h"
#include "mod_settings.h"
#include "input_block.h"
#include "map_watch.h"
#include "loader_config.h"
#include "toasts.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <string>
#include <mutex>

namespace {

// --- la fenêtre « Mods » --------------------------------------------------------------------------
std::mutex g_mods_mutex;           // overlay_set_mods peut venir d'un autre thread
std::vector<ModInfo> g_mods;
std::vector<char> g_disabled_next; // état du fichier "disabled" : appliqué au prochain lancement
bool g_open = false;
gui::ListState g_list;
int g_tab = 0;          // 0 = infos, 1 = réglages, 2 = journal
int g_setting_row = 0;  // réglage sélectionné au clavier / à la manette
std::string g_search;   // filtre de la liste
bool g_confirm_restart = false; // fenêtre « Redémarrer le jeu ? » ouverte

// Un mod a été activé ou désactivé depuis le lancement : il faut redémarrer pour l'appliquer.
bool restart_pending() {
    for (size_t i = 0; i < g_mods.size(); ++i)
        if ((g_disabled_next[i] != 0) != (g_mods[i].state == ModState::disabled)) return true;
    return false;
}

// Quitte le jeu avec YW3_RESTART_EXIT_CODE : le lanceur (YW3Mods.exe) le relance aussitôt.
// TerminateProcess plutôt qu'ExitProcess : on est dans le rendu, avec des verrous tenus ; la
// sauvegarde du jeu n'est écrite qu'au moment où le joueur sauvegarde.
[[noreturn]] void restart_game() {
    log("redemarrage demande depuis la fenetre Mods");
    TerminateProcess(GetCurrentProcess(), YW3_RESTART_EXIT_CODE);
    for (;;) Sleep(INFINITE);
}

// Petite fenêtre de confirmation, seule à l'écran (rien en dessous ne réagit aux clics).
void restart_dialog() {
    const gui::Metrics &m = gui::metrics();
    const SDL_FRect win = gui::centered(std::max(m.w * 0.4f, m.button_h * 10), m.button_h * 6);
    SDL_FRect body = gui::panel(win, "Redémarrer le jeu ?", gui::shop_background());
    SDL_FRect footer = gui::cut_bottom(body, m.button_h, m.pad);
    if (gui::button("restart.no", gui::cut_right(footer, m.button_h * 3), "Annuler") || gui::hotkey(SDLK_ESCAPE))
        g_confirm_restart = false;
    if (gui::button("restart.yes", gui::cut_right(footer, m.button_h * 4, m.pad * 2), "Redémarrer", true) ||
        gui::hotkey(SDLK_RETURN))
        restart_game();
    gui::paragraph(body, "Le jeu va se fermer puis se relancer avec les mods choisis. "
                         "Ce qui n'est pas sauvegardé sera perdu.");
}

int loaded_count() {
    int n = 0;
    for (const ModInfo &m : g_mods) n += m.state == ModState::loaded || m.state == ModState::data; // actifs
    return n;
}

std::string row_label(const ModInfo &m) {
    switch (m.state) {
    case ModState::disabled: return "(off) " + m.id;
    case ModState::failed: return "(!) " + m.id;
    case ModState::data: return m.id + " (données)";
    default: return runtime_fault(m.id).empty() ? m.id : "(!) " + m.id; // planté pendant la partie
    }
}

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string join(const std::vector<std::string> &v) {
    std::string out;
    for (const std::string &s : v) out += (out.empty() ? "" : ", ") + s;
    return out;
}

void info_tab(const ModInfo &mod, const SDL_FRect &area) {
    const gui::Metrics &m = gui::metrics();
    float y = area.y;
    // police proportionnelle : les valeurs sont alignées sur une colonne commune
    const float col = gui::text_width("Requiert : ");
    auto row = [&](const std::string &label, const std::string &value, gui::Color c = gui::color::text) {
        gui::text(area.x, y, label, {gui::color::accent});
        gui::text(area.x + col, y, gui::fit(value.empty() ? "-" : value, area.w - col), {c});
        y += m.line;
    };
    const std::string fault = mod.state == ModState::loaded ? runtime_fault(mod.id) : std::string();
    switch (mod.state) {
    case ModState::loaded:
        if (fault.empty()) {
            row("État :", "chargé (" + std::to_string(mod.load_order + 1) + "e)", gui::color::good);
            break;
        }
        row("État :", "planté, coupé jusqu'au prochain lancement", gui::color::error);
        y += gui::paragraph({area.x, y, area.w, m.line * 3}, fault, {gui::color::error});
        break;
    case ModState::disabled: row("État :", "désactivé"); break;
    case ModState::data: row("État :", "actif, appliqué par le jeu", gui::color::good); break;
    default:
        row("État :", "erreur", gui::color::error);
        y += gui::paragraph({area.x, y, area.w, m.line * 3}, mod.error, {gui::color::error});
        break;
    }
    row("Type :", mod.has_code ? (mod.data_parts.empty() ? "code" : "code + données") : "données");
    if (!mod.data_parts.empty()) row("Contenu :", join(mod.data_parts));
    row("Auteur :", mod.author);
    row("Version :", mod.version);
    if (!mod.dependencies.empty()) row("Requiert :", join(mod.dependencies));
    if (!mod.load_after.empty()) row("Après :", join(mod.load_after));
    y += m.line * 0.5f;
    gui::text(area.x, y, "Description", {gui::color::accent});
    y += m.line;
    if (!mod.has_json) gui::text(area.x, y, "(pas d'info.json)", {gui::color::text_dim});
    else gui::paragraph({area.x, y, area.w, area.y + area.h - y}, mod.description);
}

// Une ligne par réglage : interrupteur (oui / non), curseur (nombre) ou < choix > (liste).
// Clavier / manette : haut / bas choisit la ligne, gauche / droite change la valeur, Entrée (A) inverse.
void settings_tab(const ModInfo &mod, const SDL_FRect &area) {
    const gui::Metrics &m = gui::metrics();
    const std::vector<Setting> settings = settings_of(mod.id);
    if (settings.empty()) {
        gui::text(area.x, area.y, "Ce mod n'a pas de réglages.", {gui::color::text_dim});
        return;
    }
    const int n = static_cast<int>(settings.size());
    const float row = m.button_h + m.pad;
    if (gui::key_pressed(SDLK_DOWN)) g_setting_row = (g_setting_row + 1) % n;
    if (gui::key_pressed(SDLK_UP)) g_setting_row = (g_setting_row + n - 1) % n;
    g_setting_row = std::clamp(g_setting_row, 0, n - 1);

    // la ligne choisie reste visible
    static float scroll = 0;
    const float total = row * static_cast<float>(n);
    scroll -= gui::wheel(area) * row;
    const float sel_top = row * static_cast<float>(g_setting_row);
    if (sel_top < scroll) scroll = sel_top;
    if (sel_top + row > scroll + area.h) scroll = sel_top + row - area.h;
    scroll = std::clamp(scroll, 0.0f, std::max(0.0f, total - area.h));

    const float ctl_w = std::min(area.w * 0.5f, m.button_h * 7);
    gui::clip(area);
    for (int i = 0; i < n; ++i) {
        const Setting &s = settings[static_cast<size_t>(i)];
        const SDL_FRect line{area.x, area.y + row * static_cast<float>(i) - scroll, area.w, m.button_h};
        if (line.y + line.h < area.y || line.y > area.y + area.h) continue;
        const bool selected = i == g_setting_row;
        const bool left = selected && gui::key_pressed(SDLK_LEFT), right = selected && gui::key_pressed(SDLK_RIGHT);
        const std::string base = "mods.set." + mod.id + "." + s.key;
        int v = s.value;

        if (s.kind == Setting::boolean) {
            bool b = s.value != 0;
            gui::toggle(gui::id(base.c_str()), line, s.label, b);
            if ((selected && gui::key_pressed(SDLK_RETURN)) || left || right) b = !b;
            v = b;
        } else {
            gui::text(line.x, line.y + (line.h - gui::text_height()) / 2, gui::fit(s.label, line.w - ctl_w - m.pad));
            SDL_FRect ctl{line.x + line.w - ctl_w, line.y, ctl_w, line.h};
            if (s.kind == Setting::integer) {
                const SDL_FRect value_box = gui::cut_right(ctl, gui::text_width("0000") + m.pad, m.pad);
                gui::slider(gui::id(base.c_str()), ctl, v, s.min, s.max, s.step);
                if (!gui::hovered(ctl)) v += (right ? s.step : 0) - (left ? s.step : 0); // le curseur gère déjà le survol
                gui::TextStyle st;
                st.align = gui::Align::right;
                gui::text(value_box.x + value_box.w, line.y + (line.h - gui::text_height()) / 2, std::to_string(v), st);
            } else {
                const int count = std::max(1, static_cast<int>(s.choices.size()));
                const SDL_FRect less = gui::cut_left(ctl, m.button_h * 1.4f, m.pad);
                const SDL_FRect more = gui::cut_right(ctl, m.button_h * 1.4f, m.pad);
                if (gui::button(gui::id(base.c_str(), 1), less, "<") || left) v = (s.value + count - 1) % count;
                if (gui::button(gui::id(base.c_str(), 2), more, ">") || right) v = (s.value + 1) % count;
                gui::TextStyle st;
                st.align = gui::Align::center;
                st.outline = true;
                gui::text(ctl.x + ctl.w / 2, line.y + (line.h - gui::text_height()) / 2,
                          s.choices[static_cast<size_t>(s.value)], st);
            }
        }
        if (selected) gui::highlight(gui::inset(line, -m.pad * 0.5f));
        if (v != s.value) {
            g_setting_row = i;
            settings_set(mod.id, s.key, v); // enregistré tout de suite, le mod est prévenu
        }
    }
    gui::unclip();
}

// Les dernières lignes écrites par le mod avec api->log, les plus récentes en bas.
void journal_tab(const ModInfo &mod, const SDL_FRect &area) {
    const gui::Metrics &m = gui::metrics();
    const std::vector<std::string> lines = runtime_log_lines(mod.id);
    gui::box(area);
    const SDL_FRect in = gui::inset(area, m.pad);
    if (lines.empty()) {
        gui::text(in.x, in.y, "Rien d'écrit par ce mod.", {gui::color::text_dim});
        return;
    }
    const size_t fit = static_cast<size_t>(std::max(1.0f, in.h / m.line));
    const size_t first = lines.size() > fit ? lines.size() - fit : 0;
    gui::clip(in);
    float y = in.y;
    for (size_t i = first; i < lines.size(); ++i, y += m.line) gui::text(in.x, y, lines[i]);
    gui::unclip();
}

void mods_window() {
    const gui::Metrics &m = gui::metrics();
    std::lock_guard<std::mutex> lock(g_mods_mutex);

    if (gui::hotkey(config_mods_key())) g_open = !g_open; // F10 par défaut (Data\mods\yw3_modloader.ini)

    // bouton « Mods (N) » en haut à droite, seulement sur l'écran titre
    // (si la détection de l'écran titre ne marche pas, il reste toujours visible)
    if (!menu_watch_active() || menu_watch_on_title()) {
        char label[32];
        std::snprintf(label, sizeof label, "Mods (%d)", loaded_count());
        const float w = std::max(gui::text_width(label) + m.button_h, m.button_h * 2);
        if (gui::button("mods.open", gui::top_right(w, m.button_h), label, g_open)) g_open = !g_open;
    }
    if (!g_open) {
        g_confirm_restart = false;
        return;
    }
    if (g_confirm_restart) return restart_dialog();

    // grande fenêtre centrée, fond de boutique
    char title[48];
    std::snprintf(title, sizeof title, "Mods (%d actifs sur %zu)", loaded_count(), g_mods.size());
    const SDL_FRect win = gui::centered(std::max(m.w * 0.7f, m.button_h * 8), std::max(m.h * 0.7f, m.button_h * 6));
    SDL_FRect body = gui::panel(win, title, gui::shop_background());
    if (gui::hotkey(SDLK_ESCAPE) || gui::clicked_outside(win)) g_open = false;

    // bas : « Fermer » à droite, « Activer / Désactiver » à côté ; gauche : la liste ; droite : les infos
    SDL_FRect footer = gui::cut_bottom(body, m.button_h, m.pad);
    if (gui::button("mods.close", gui::cut_right(footer, m.button_h * 3), "Fermer")) g_open = false;
    const SDL_FRect toggle = gui::cut_right(footer, m.button_h * 4, m.pad * 2);

    // « Redémarrer » : seulement si un mod a été activé ou désactivé depuis le lancement
    const bool pending = restart_pending();
    SDL_FRect restart = toggle;
    if (pending) {
        restart = gui::cut_right(footer, m.button_h * 4, m.pad * 2);
        if (gui::button("mods.restart", restart, "Redémarrer", true)) g_confirm_restart = true;
        gui::tooltip(restart, "Relance le jeu pour appliquer les mods activés ou désactivés.");
    }

    // gauche : champ de recherche, puis la liste (filtrée)
    SDL_FRect side = gui::cut_left(body, std::max(body.w * 0.34f, m.button_h * 3), m.pad * 3);
    const SDL_FRect search = gui::cut_top(side, m.button_h, m.pad);
    if (gui::text_field(gui::id("mods.search"), search, g_search, 32, "Rechercher...")) g_list = {};
    std::vector<size_t> shown;
    for (size_t i = 0; i < g_mods.size(); ++i)
        if (g_search.empty() || lower(g_mods[i].id).find(lower(g_search)) != std::string::npos) shown.push_back(i);
    // haut / bas : la liste, sauf dans l'onglet Réglages où ils choisissent le réglage ; pas pendant la saisie
    const bool list_keys = g_tab != 1 && !gui::text_field_active(gui::id("mods.search"));
    gui::list("mods.list", side, static_cast<int>(shown.size()), g_list,
              [&](int i) { return row_label(g_mods[shown[static_cast<size_t>(i)]]); }, list_keys);

    gui::box(body);
    const SDL_FRect info = gui::inset(body, m.pad * 1.5f);
    if (shown.empty()) {
        gui::text(info.x, info.y, g_mods.empty() ? "Aucun mod dans Data\\mods\\yw3." : "Aucun mod ne correspond.",
                  {gui::color::text_dim});
        return;
    }
    const size_t sel = shown[static_cast<size_t>(std::clamp(g_list.selected, 0, static_cast<int>(shown.size()) - 1))];
    const ModInfo &mod = g_mods[sel];

    // activer / désactiver : écrit ou retire le fichier "disabled", appliqué au prochain lancement
    const bool off_next = g_disabled_next[sel] != 0;
    if (gui::button("mods.toggle", toggle, off_next ? "Activer" : "Désactiver") && mod_set_disabled(mod, !off_next))
        g_disabled_next[sel] = !off_next;
    gui::tooltip(toggle, "Crée ou supprime le fichier \"disabled\" dans le dossier du mod. "
                         "Le changement compte au prochain lancement du jeu.");
    const bool off_now = mod.state == ModState::disabled;
    if ((g_disabled_next[sel] != 0) != off_now) {
        gui::TextStyle note{gui::color::accent};
        note.align = gui::Align::right;
        gui::text(restart.x - m.pad * 2, toggle.y + (toggle.h - gui::text_height()) / 2, "Au prochain lancement", note);
    }

    float y = info.y;
    gui::TextStyle name_style;
    name_style.outline = true;
    name_style.bigger = 1;
    gui::text(info.x, y, mod.id, name_style);
    y += gui::text_height(1) + m.pad * 2;

    // onglets (réglages et journal : seulement pour un mod chargé)
    const bool loaded = mod.state == ModState::loaded;
    if (!loaded) g_tab = 0;
    if (loaded) {
        const std::vector<std::string> names = {"Infos", "Réglages (" + std::to_string(settings_of(mod.id).size()) + ")",
                                                "Journal"};
        gui::tabs("mods.tab", {info.x, y, info.w, m.button_h}, names, g_tab, true); // L / R à la manette
        y += m.button_h + m.pad * 2;
    }
    const SDL_FRect content{info.x, y, info.w, info.y + info.h - y};
    if (g_tab == 1) return settings_tab(mod, content);
    if (g_tab == 2) return journal_tab(mod, content);
    info_tab(mod, content);
}

// --- état du renderer : l'Engine ne doit rien voir de nos réglages --------------------------------
struct RendererState {
    SDL_Texture *target;
    int logical_w, logical_h;
    SDL_RendererLogicalPresentation logical_mode;
    bool viewport_set;
    SDL_Rect viewport;
    bool clip_set;
    SDL_Rect clip;
    float scale_x, scale_y;
    Uint8 cr, cg, cb, ca;
    SDL_BlendMode blend;
};

RendererState save_and_reset(SDL_Renderer *r) {
    RendererState s{};
    s.target = sdl.SDL_GetRenderTarget(r);
    sdl.SDL_SetRenderTarget(r, nullptr); // la fenêtre elle-même
    sdl.SDL_GetRenderLogicalPresentation(r, &s.logical_w, &s.logical_h, &s.logical_mode);
    s.viewport_set = sdl.SDL_RenderViewportSet(r);
    sdl.SDL_GetRenderViewport(r, &s.viewport);
    s.clip_set = sdl.SDL_RenderClipEnabled(r);
    sdl.SDL_GetRenderClipRect(r, &s.clip);
    sdl.SDL_GetRenderScale(r, &s.scale_x, &s.scale_y);
    sdl.SDL_GetRenderDrawColor(r, &s.cr, &s.cg, &s.cb, &s.ca);
    sdl.SDL_GetRenderDrawBlendMode(r, &s.blend);

    // coordonnées = pixels de la fenêtre
    sdl.SDL_SetRenderLogicalPresentation(r, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
    sdl.SDL_SetRenderViewport(r, nullptr);
    sdl.SDL_SetRenderClipRect(r, nullptr);
    sdl.SDL_SetRenderScale(r, 1.0f, 1.0f);
    sdl.SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    return s;
}

void restore(SDL_Renderer *r, const RendererState &s) {
    sdl.SDL_SetRenderDrawBlendMode(r, s.blend);
    sdl.SDL_SetRenderDrawColor(r, s.cr, s.cg, s.cb, s.ca);
    sdl.SDL_SetRenderScale(r, s.scale_x, s.scale_y);
    sdl.SDL_SetRenderClipRect(r, s.clip_set ? &s.clip : nullptr);
    sdl.SDL_SetRenderViewport(r, s.viewport_set ? &s.viewport : nullptr);
    sdl.SDL_SetRenderLogicalPresentation(r, s.logical_w, s.logical_h, s.logical_mode);
    sdl.SDL_SetRenderTarget(r, s.target);
}

// --- détour de SDL_RenderPresent : on dessine juste avant que l'image ne s'affiche ----------------
using RenderPresentFn = bool (*)(SDL_Renderer *);
RenderPresentFn real_render_present = nullptr;
SDL_Renderer *g_renderer = nullptr; // le renderer de la fenêtre du jeu (le premier vu)
float g_density = 1.0f;             // pixels par point : les événements souris sont en points

bool my_render_present(SDL_Renderer *r) {
    if (r && sdl_load()) {
        if (!g_renderer) {
            if (SDL_Window *win = sdl.SDL_GetRenderWindow(r)) { // un renderer de fenêtre
                g_renderer = r;
                g_density = sdl.SDL_GetWindowPixelDensity(win);
                if (g_density <= 0) g_density = 1.0f;
                const char *name = sdl.SDL_GetRendererName(r);
                log("overlay : premier rendu (%s, densite %.2f)", name ? name : "?", g_density);
            }
        }
        if (r == g_renderer) {
            // écran titre : on prévient les mods à chaque changement
            static bool was_title = false;
            const bool title = menu_watch_active() && menu_watch_on_title();
            if (title != was_title) {
                was_title = title;
                runtime_fire(title ? YW3_EVENT_TITLE_ENTER : YW3_EVENT_TITLE_LEAVE);
            }
            if (map_watch_poll()) runtime_fire(YW3_EVENT_MAP_CHANGED, {}, api_map_id()); // carte en cours (lecture mémoire)

            const RendererState s = save_and_reset(r);
            gui::begin_frame(r, g_density);
            static const bool bound = (gui::pad_bind(SDL_GAMEPAD_BUTTON_RIGHT_STICK, config_mods_key()), true); // R3 = touche Mods
            (void)bound;
            if (!g_open) { // l'interface des mods, sous la fenêtre « Mods » (cachée quand elle est ouverte)
                api_gui_set_frame(true);
                runtime_fire(YW3_EVENT_FRAME);
                api_gui_set_frame(false);
            }
            mods_window();
            toasts_draw(); // notifications des mods (api->notify), par-dessus tout
            gui::end_frame();
            restore(r, s);
        }
    }
    return real_render_present(r);
}

// --- détour de SDL_PollEvent : les événements pour l'interface ne vont pas au jeu ------------------
using PollEventFn = bool (*)(SDL_Event *);
PollEventFn real_poll_event = nullptr;

bool my_poll_event(SDL_Event *e) {
    if (!e) return real_poll_event(e); // simple question « y a-t-il un événement ? »
    while (real_poll_event(e)) {
        const bool device = input_is_device_event(*e);
        if (device && input_all_locked()) continue;   // INPUT_LOCK : ni l'interface ni le jeu
        if (gui::feed(*e)) continue;                  // pour l'interface
        if (device && input_game_blocked()) continue; // BASE_GAME_INPUT_LOCK : pas pour le jeu
        return true;                                  // pour le jeu
    }
    return false; // tous les événements en attente ont été pris
}

} // namespace

bool overlay_install() {
    const bool present = patch_import("SDL3.dll", "SDL_RenderPresent", reinterpret_cast<void *>(&my_render_present),
                                      reinterpret_cast<void **>(&real_render_present));
    const bool poll = patch_import("SDL3.dll", "SDL_PollEvent", reinterpret_cast<void *>(&my_poll_event),
                                   reinterpret_cast<void **>(&real_poll_event));
    log("overlay : SDL_RenderPresent %s, SDL_PollEvent %s", present ? "intercepte" : "INTROUVABLE",
        poll ? "intercepte" : "INTROUVABLE");
    input_block_install(); // l'état du clavier / de la manette / de la souris, caché au jeu pendant une fenêtre
    return present && poll;
}

void overlay_set_mods(const std::vector<ModInfo> &mods) {
    std::lock_guard<std::mutex> lock(g_mods_mutex);
    g_mods = mods;
    g_disabled_next.assign(mods.size(), 0);
    for (size_t i = 0; i < mods.size(); ++i) g_disabled_next[i] = mods[i].state == ModState::disabled;
    g_list = {};
}
