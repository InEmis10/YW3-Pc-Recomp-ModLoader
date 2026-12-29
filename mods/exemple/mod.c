/* Mod d'exemple : à poser dans Data\mods\yw3\exemple\mod.dll. Montre l'API :
 *   - un détour sur GetMoney (écrit l'argent lu dans le journal, si le réglage le demande)
 *   - des réglages, modifiables dans la fenêtre « Mods » > exemple > onglet « Réglages »
 *   - les événements de l'écran titre
 *   - une petite fenêtre à lui, ouverte avec F9
 * Version 5 :
 *   - un minuteur (thread du jeu) qui lit l'argent avec api->game_call toutes les 2 secondes
 *   - F8 : +100 d'argent, demandé depuis l'interface avec api->run_on_game (réglage « triche »)
 *   - notifications à l'écran quand une partie est chargée ou écrite (YW3_EVENT_SAVE_*)
 *   - un compteur de lancements gardé dans data.json (api->store_get / store_set)
 */
#include "yw3mod.h"

#include <stdio.h>
#include <stdlib.h>

YW3MOD_DECLARE_API_VERSION();

static const Yw3Api *api;
static RecompFn original_get_money;
static int window_open;
static unsigned money_seen;
static char player_name[32] = "Nathan";
static float volume = 0.5f;
static int launches;

static void my_get_money(Ctx *ctx) {
    original_get_money(ctx); /* toujours : d'autres mods peuvent être enchaînés derrière */
    money_seen = ctx->r[0];
    if (api->setting_bool("log_money", NULL, 0)) api->log("GetMoney -> %u", ctx->r[0]);
}

static void on_title(void *user) {
    (void)user;
    api->log("ecran titre");
}

static void on_title_leave(void *user) {
    (void)user;
    api->log("sortie de l'ecran titre");
}

static void on_settings(void *user) {
    (void)user;
    api->log("reglages changes : taille %d %%, theme %d", api->setting_int("size", NULL, 50, 30, 90, 10),
             api->setting_choice("theme", NULL, NULL, 0));
}

/* --- version 5 ------------------------------------------------------------------------------- */

/* minuteur : thread du jeu, game_call marche. Hors partie (écran titre), pas de données du joueur. */
static void read_money(void *user) {
    (void)user;
    if (api->map_id()) money_seen = api->game_call(YW3_PLAYER_GET_MONEY, 0, 0, 0, 0);
}

/* demandée depuis l'interface (thread de rendu) avec run_on_game : exécutée au tick suivant */
static void give_money(void *user) {
    (void)user;
    if (!api->map_id()) return;
    api->game_call(YW3_PLAYER_ADD_MONEY, 0, 100, 0, 0);
    api->notify("+100 d'argent", 0);
}

static void on_save_loaded(void *user) {
    char text[64];
    (void)user;
    snprintf(text, sizeof text, "Partie %u chargee", (unsigned)api->event_value());
    api->notify(text, 0);
}

static void on_save_written(void *user) {
    char text[64];
    (void)user;
    snprintf(text, sizeof text, "Partie %u sauvegardee", (unsigned)api->event_value());
    api->notify(text, 0);
}

/* appelée à chaque image : c'est ici, et seulement ici, qu'on dessine */
static void frame(void *user) {
    const Yw3Gui *g = api->gui;
    Yw3Metrics m;
    Yw3Rect body, footer, text_area;
    char line[32];
    float size, y;
    (void)user;

    if (g->hotkey(YW3_KEY_F(8)) && api->setting_bool("triche", NULL, 0)) api->run_on_game(give_money, NULL);
    if (g->hotkey(YW3_KEY_F(9))) window_open = !window_open;
    if (!window_open) return;

    g->metrics(&m);
    size = api->setting_int("size", NULL, 50, 30, 90, 10) / 100.0f;
    body = g->panel(g->centered(m.w * size, m.h * size), "Mod exemple");
    footer = g->cut_bottom(&body, m.button_h, m.pad);
    if (g->button("fermer", g->cut_right(&footer, m.button_h * 3, 0), "Fermer", 0) || g->hotkey(YW3_KEY_ESCAPE))
        window_open = 0;

    y = body.y;
    snprintf(line, sizeof line, "%u", money_seen);
    g->field(body.x, &y, "Argent lu :", line);
    g->field(body.x, &y, "Theme     :", api->setting_choice("theme", NULL, NULL, 0) == 0 ? "Clair" : "Sombre");
    snprintf(line, sizeof line, "%d", launches);
    g->field(body.x, &y, "Lancements :", line);
    y += m.line * 0.5f;

    /* éléments de la version 2 : champ de saisie, curseur, infobulle */
    {
        Yw3Rect name_box = {body.x, y, body.w * 0.6f, m.button_h};
        Yw3Rect vol_box = {body.x, y + m.button_h + m.pad, body.w * 0.6f, m.button_h};
        g->text_field("nom", name_box, player_name, sizeof player_name, "Ton nom...");
        g->tooltip(name_box, "Un champ de saisie : clique, écris, puis Entrée.");
        if (g->slider("volume", vol_box, &volume, 0.0f, 1.0f, 0.1f)) api->log("volume : %d %%", (int)(volume * 100 + 0.5f));
        y += (m.button_h + m.pad) * 2;
    }
    text_area = body;
    g->cut_top(&text_area, y - body.y, 0);
    g->paragraph(text_area, "Change la taille et le thème dans Mods > exemple > Réglages. F9 ou Échap pour fermer.",
                 YW3_TEXT_DIM);
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;

    /* réglages : déclarés une fois ici (libellés), relus ensuite avec le même appel */
    api->setting_bool("log_money", "Ecrire l'argent dans le journal", 0);
    api->setting_int("size", "Taille de la fenetre (%)", 50, 30, 90, 10);
    api->setting_choice("theme", "Theme", "Clair|Sombre", 0);
    api->setting_bool("triche", "F8 donne 100 d'argent", 0);

    /* données gardées d'un lancement à l'autre (Data\mods\yw3\exemple\data.json) */
    {
        char value[16];
        if (api->store_get("lancements", value, sizeof value) > 0) launches = atoi(value);
        snprintf(value, sizeof value, "%d", ++launches);
        api->store_set("lancements", value);
    }
    api->every(2000, read_money, NULL);
    api->on(YW3_EVENT_SAVE_LOADED, on_save_loaded, NULL);
    api->on(YW3_EVENT_SAVE_WRITTEN, on_save_written, NULL);

    api->on(YW3_EVENT_FRAME, frame, NULL);
    api->on(YW3_EVENT_TITLE_ENTER, on_title, NULL);
    api->on(YW3_EVENT_TITLE_LEAVE, on_title_leave, NULL);
    api->on(YW3_EVENT_SETTINGS_CHANGED, on_settings, NULL);

    if (!api->hook(YW3_EVT_GET_MONEY, my_get_money, &original_get_money)) api->log("hook de GetMoney refuse");
    api->log("charge (%s), F9 pour ouvrir sa fenetre", api->mod_id());
    return 1;
}
