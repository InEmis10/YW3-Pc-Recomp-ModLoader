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
#include "placement_run.h"
#include "save_ext.h"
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
std::vector<std::string> g_notes;  // messages à montrer sur l'écran titre (overlay_note)
bool g_open = false;
// Onglets de la liste : les mods de code, ceux de données (patchs, images, fichiers), et les désactivés.
enum Group { kCode, kData, kOff, kGroupCount };
int g_group = kCode;
gui::ListState g_lists[kGroupCount]; // chaque onglet garde sa sélection et son défilement
enum Tab { kInfos, kSettings, kPatches, kJournal };
Tab g_tab = kInfos;
int g_setting_row = 0;  // réglage sélectionné au clavier / à la manette
std::string g_search;   // filtre de la liste
bool g_confirm_restart = false; // fenêtre « Redémarrer le jeu ? » ouverte

// Un mod activé ou désactivé, ou une option de ses patchs changée, depuis le lancement : il faut
// redémarrer pour l'appliquer.
bool restart_pending() {
    for (size_t i = 0; i < g_mods.size(); ++i)
        if ((g_disabled_next[i] != 0) != (g_mods[i].state == ModState::disabled)) return true;
    return settings_need_restart();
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
    for (const ModInfo &m : g_mods) n += !m.builtin && (m.state == ModState::loaded || m.state == ModState::data); // actifs
    return n;
}

// Onglet d'un mod. Un mod activé ou désactivé change d'onglet tout de suite, avant le redémarrage.
Group group_of(size_t i) {
    return g_disabled_next[i] ? kOff : g_mods[i].has_code ? kCode : kData;
}

bool has_problem(const ModInfo &m) { // pas chargé, planté, ou patch en erreur
    return m.state == ModState::failed || m.patch_errors() || (m.state == ModState::loaded && !runtime_fault(m.id).empty());
}

std::string row_label(size_t i) {
    const ModInfo &m = g_mods[i];
    if (group_of(i) == kOff) return m.id + (m.has_code ? " (code)" : " (patch)"); // les deux sortes sont mélangées
    return (has_problem(m) ? "(!) " : "") + m.id;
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

// BaseMods : la base commune à tous les mods, dans le chargeur. Montrée comme un mod, sans pouvoir la couper.
ModInfo base_mods() {
    ModInfo m;
    m.id = "BaseMods";
    m.builtin = m.has_json = m.has_code = true;
    m.state = ModState::loaded;
    m.version = YW3_VERSION;
    m.description = "La base commune à tous les mods. Elle garde leurs quêtes, leurs drapeaux et leurs données dans "
                    "leurs propres fichiers (Data\\mods\\yw3_extensions), sans toucher à la partie du jeu.";
    return m;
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
        if (mod.builtin) {
            row("État :", "toujours actif, fait partie du chargeur", gui::color::good);
            row("Version :", mod.version);
            y += m.line * 0.5f;
            y += gui::paragraph({area.x, y, area.w, m.line * 4}, mod.description) + m.line * 0.5f;
            gui::paragraph({area.x, y, area.w, area.y + area.h - y}, save_ext_status());
            return;
        }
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
    if (mod.patch_errors()) row("Patchs :", "erreurs, voir l'onglet Patchs", gui::color::error);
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

// Ce que le lanceur a fait des patchs du mod : modifications, avertissements, erreurs. Molette pour défiler.
void patches_tab(const ModInfo &mod, const SDL_FRect &area) {
    const gui::Metrics &m = gui::metrics();
    gui::box(area);
    const SDL_FRect in = gui::inset(area, m.pad);
    static float scroll = 0, height = 0; // hauteur du texte à l'image précédente
    static std::string shown;
    if (shown != mod.id) shown = mod.id, scroll = height = 0;
    scroll -= gui::wheel(area) * m.line * 2;
    scroll = std::clamp(scroll, 0.0f, std::max(0.0f, height - in.h));
    gui::clip(in);
    float y = in.y - scroll;
    for (const PatchLine &l : mod.patch_lines) {
        const gui::Color c = l.kind == 'E' ? gui::color::error : l.kind == 'A' ? gui::color::accent : gui::color::good;
        const std::string text = (l.kind == 'A' ? "Attention, " : "") + l.text;
        y += gui::paragraph({in.x, y, in.w, m.line * 8}, text, {c}) + m.pad;
    }
    height = y + scroll - in.y;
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
    std::snprintf(title, sizeof title, "Mods (%d actifs sur %zu)", loaded_count(), g_mods.empty() ? size_t{0} : g_mods.size() - 1); // sans BaseMods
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
        gui::tooltip(restart, "Relance le jeu pour appliquer les mods activés ou désactivés et les options changées.");
    }

    // gauche : champ de recherche, onglets, puis la liste de l'onglet (filtrée)
    SDL_FRect side = gui::cut_left(body, std::max(body.w * 0.38f, m.button_h * 3), m.pad * 3);
    const SDL_FRect search = gui::cut_top(side, m.button_h, m.pad);
    if (gui::text_field(gui::id("mods.search"), search, g_search, 32, "Rechercher..."))
        for (gui::ListState &l : g_lists) l = {};

    std::vector<size_t> groups[kGroupCount];
    bool problem[kGroupCount] = {};
    for (size_t i = 0; i < g_mods.size(); ++i) {
        if (!g_search.empty() && lower(g_mods[i].id).find(lower(g_search)) == std::string::npos) continue;
        const Group g = group_of(i);
        groups[g].push_back(i);
        problem[g] |= g != kOff && has_problem(g_mods[i]);
    }
    std::vector<std::string> group_names = {"Code", "Patchs", "Off"};
    for (int g = 0; g < kGroupCount; ++g) // nombre de mods, ou (!) si l'un d'eux a un problème
        group_names[static_cast<size_t>(g)] += problem[g] ? " (!)" : " (" + std::to_string(groups[g].size()) + ")";

    // flèches : haut / bas dans la liste, gauche / droite d'un onglet à l'autre. Pas dans « Réglages », où
    // elles changent les réglages, ni pendant la saisie. (L / R : onglets de droite.)
    const bool list_keys = g_tab != kSettings && !gui::text_field_active(gui::id("mods.search"));
    if (list_keys && gui::key_pressed(SDLK_RIGHT)) g_group = (g_group + 1) % kGroupCount;
    if (list_keys && gui::key_pressed(SDLK_LEFT)) g_group = (g_group + kGroupCount - 1) % kGroupCount;
    gui::tabs("mods.group", gui::cut_top(side, m.button_h, m.pad), group_names, g_group);
    const std::vector<size_t> &shown = groups[g_group];
    gui::ListState &list = g_lists[g_group];
    gui::list(("mods.list" + std::to_string(g_group)).c_str(), side, static_cast<int>(shown.size()), list,
              [&](int i) { return row_label(shown[static_cast<size_t>(i)]); }, list_keys);

    gui::box(body);
    const SDL_FRect info = gui::inset(body, m.pad * 1.5f);
    if (shown.empty()) {
        g_tab = kInfos; // sinon les flèches resteraient aux réglages d'un mod qui n'est plus affiché
        static const char *const none[] = {"Aucun mod de code actif.", "Aucun patch actif.", "Aucun mod désactivé."};
        gui::text(info.x, info.y,
                  g_mods.size() <= 1 ? "Aucun mod dans Data\\mods\\yw3." : !g_search.empty() ? "Aucun mod ne correspond." : none[g_group],
                  {gui::color::text_dim});
        return;
    }
    const size_t sel = shown[static_cast<size_t>(std::clamp(list.selected, 0, static_cast<int>(shown.size()) - 1))];
    const ModInfo &mod = g_mods[sel];

    // activer / désactiver : écrit ou retire le fichier "disabled", appliqué au prochain lancement
    const bool off_next = g_disabled_next[sel] != 0;
    if (!mod.builtin && gui::button("mods.toggle", toggle, off_next ? "Activer" : "Désactiver") && mod_set_disabled(mod, !off_next))
        g_disabled_next[sel] = !off_next;
    if (!mod.builtin) gui::tooltip(toggle, "Range le mod dans l'onglet « Off », ou l'en sort. "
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

    // onglets : seulement ceux qui ont quelque chose à montrer
    const bool loaded = mod.state == ModState::loaded && !mod.builtin;
    const size_t settings = settings_of(mod.id).size();
    std::vector<Tab> tabs = {kInfos};
    std::vector<std::string> names = {"Infos"};
    if (loaded || settings) tabs.push_back(kSettings), names.push_back("Réglages (" + std::to_string(settings) + ")");
    if (!mod.patch_lines.empty()) tabs.push_back(kPatches), names.push_back(mod.patch_errors() ? "Patchs (!)" : "Patchs");
    if (loaded) tabs.push_back(kJournal), names.push_back("Journal");
    int at = static_cast<int>(std::find(tabs.begin(), tabs.end(), g_tab) - tabs.begin());
    if (at == static_cast<int>(tabs.size())) at = 0;
    if (tabs.size() > 1) {
        gui::tabs("mods.tab", {info.x, y, info.w, m.button_h}, names, at, true); // L / R à la manette
        y += m.button_h + m.pad * 2;
    }
    g_tab = tabs[static_cast<size_t>(std::clamp(at, 0, static_cast<int>(tabs.size()) - 1))];
    const SDL_FRect content{info.x, y, info.w, info.y + info.h - y};
    if (g_tab == kSettings) return settings_tab(mod, content);
    if (g_tab == kPatches) return patches_tab(mod, content);
    if (g_tab == kJournal) return journal_tab(mod, content);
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
                if (title) placement_title(), save_ext_title();
                runtime_fire(title ? YW3_EVENT_TITLE_ENTER : YW3_EVENT_TITLE_LEAVE);
                std::lock_guard<std::mutex> lock(g_mods_mutex);
                if (title) for (const std::string &note : g_notes) toast_show("Yw3ModLoader", note, 15000);
                if (title) g_notes.clear(); // une seule fois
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

void overlay_note(const std::string &text) {
    std::lock_guard<std::mutex> lock(g_mods_mutex);
    g_notes.push_back(text);
}

void overlay_set_mods(const std::vector<ModInfo> &mods) {
    std::lock_guard<std::mutex> lock(g_mods_mutex);
    g_mods = mods;
    g_mods.insert(g_mods.begin(), base_mods());
    g_disabled_next.assign(g_mods.size(), 0);
    for (size_t i = 0; i < g_mods.size(); ++i) g_disabled_next[i] = g_mods[i].state == ModState::disabled;
    for (gui::ListState &l : g_lists) l = {};
    // premier onglet qui n'est pas vide
    g_group = kCode;
    for (int g = kGroupCount - 1; g >= 0; --g)
        for (size_t i = 0; i < g_mods.size(); ++i)
            if (!g_mods[i].builtin && group_of(i) == g) g_group = g;
}
