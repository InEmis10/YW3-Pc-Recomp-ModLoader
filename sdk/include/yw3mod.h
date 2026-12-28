/*
 * API des mods de code pour Yo-kai Watch 3 (Clockwork).
 * C pur : Engine.exe est compilé avec MSVC, le chargeur et les mods avec MinGW.
 * Ne fais passer aucun objet C++ par cette frontière.
 *
 * Proposition de départ : change-la librement.
 */
#ifndef YW3MOD_H
    #define YW3MOD_H

    #define EXIT_ERROR 84
    #define EXIT 0

#include "recomp.h" /* Ctx, RecompFn, RecompEntry */
#include "yw3_addrs.h"      /* YW3_EVT_GET_MONEY... : adresses nommées (générées) */
#include "yw3_addrs_user.h" /* tes propres noms d'adresses */

#ifdef __cplusplus
extern "C" {
#endif

/* Historique : 1 = log, find, hook, call. 2 = événements, interface (gui), réglages, journal par mod.
 * Les nouveaux champs sont toujours ajoutés à la fin de Yw3Api : un mod compilé pour une version
 * plus ancienne marche avec un chargeur plus récent. L'inverse est refusé par le chargeur
 * (voir YW3MOD_DECLARE_API_VERSION) : inutile de tester api->version dans le mod. */
#define YW3MOD_API_VERSION 3 /* 3 : input_lock */

typedef struct Yw3ModInfo {
    const char *author;
    const char *version;
    const char *description;
} Yw3ModInfo;

/* ------------------------------------------------------------------------------------------------
 * Événements (api->on)
 * ---------------------------------------------------------------------------------------------- */
enum {
    YW3_EVENT_FRAME = 0,            /* à chaque image, dans le thread de rendu : SEUL moment où api->gui dessine */
    YW3_EVENT_TITLE_ENTER = 1,      /* le jeu arrive sur l'écran titre */
    YW3_EVENT_TITLE_LEAVE = 2,      /* le jeu quitte l'écran titre (sélecteur de sauvegarde, partie...) */
    YW3_EVENT_SETTINGS_CHANGED = 3, /* le joueur a changé un réglage de CE mod dans la fenêtre « Mods » */
    YW3_EVENT_COUNT
};
typedef void (*Yw3EventFn)(void *user);

/* ------------------------------------------------------------------------------------------------
 * Interface (api->gui) : la même bibliothèque que la fenêtre « Mods ».
 * Mode immédiat : on décrit l'interface à chaque image, dans un rappel YW3_EVENT_FRAME. En dehors de
 * ce rappel, les fonctions de dessin ne font rien. Coordonnées en pixels de la fenêtre du jeu.
 *
 *   static int ouvert;
 *   static void frame(void *user) {
 *       const Yw3Gui *g = api->gui;
 *       if (g->hotkey(YW3_KEY_F(9))) ouvert = !ouvert;
 *       if (!ouvert) return;
 *       Yw3Rect corps = g->panel(g->centered(500, 300), "Mon mod");
 *       if (g->button("fermer", g->cut_bottom(&corps, 40, 6), "Fermer", 0)) ouvert = 0;
 *   }
 *   ... dans Yw3ModInit : api->on(YW3_EVENT_FRAME, frame, NULL);
 *
 * Les noms des éléments ("fermer") sont propres à chaque mod : deux mods peuvent utiliser le même.
 * ---------------------------------------------------------------------------------------------- */
typedef struct Yw3Rect { float x, y, w, h; } Yw3Rect;
typedef struct Yw3Color { uint8_t r, g, b, a; } Yw3Color;
typedef struct Yw3Texture Yw3Texture; /* image chargée (opaque) ; gardée en cache par le chargeur */
typedef struct Yw3ListState { float scroll; int selected; } Yw3ListState; /* à mettre à zéro au départ */
typedef const char *(*Yw3ListLabelFn)(int index, void *user);

typedef struct Yw3Metrics {
    float w, h;      /* taille de la fenêtre */
    float scale;     /* agrandissement du texte (1 en 400p, 2 en 720p, 3 en 1080p...) */
    float pad;       /* marge standard */
    float line;      /* hauteur d'une ligne de texte */
    float char_w;    /* largeur d'un caractère */
    float button_h;  /* hauteur d'un bouton */
    float outline;   /* épaisseur du contour noir des fenêtres */
} Yw3Metrics;

/* options de texte, à combiner avec | */
#define YW3_TEXT_OUTLINE 1  /* contour sombre, comme les libellés du jeu */
#define YW3_TEXT_BIG     2  /* un cran plus grand */
#define YW3_TEXT_CENTER  4  /* x = centre du texte */
#define YW3_TEXT_RIGHT   8  /* x = bord droit du texte */

/* Texte : police du jeu, lue dans la ROM (accents et japonais acceptés, UTF-8).
 * Touches (codes SDL) : lettres et chiffres = le caractère en minuscule, ex. 'a', '1'.
 * Dans une fenêtre (panel), la manette donne : croix = flèches, A = Entrée, B = Échap,
 * L / R = YW3_KEY_PAGEUP / YW3_KEY_PAGEDOWN. */
#define YW3_KEY_F(n)     (0x40000039 + (n)) /* F1 à F12 */
#define YW3_KEY_ESCAPE   0x1b
#define YW3_KEY_RETURN   0x0d
#define YW3_KEY_SPACE    0x20
#define YW3_KEY_UP       0x40000052
#define YW3_KEY_DOWN     0x40000051
#define YW3_KEY_LEFT     0x40000050
#define YW3_KEY_RIGHT    0x4000004f
#define YW3_KEY_PAGEUP   0x4000004b
#define YW3_KEY_PAGEDOWN 0x4000004e

static inline Yw3Color yw3_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    Yw3Color c;
    c.r = r; c.g = g; c.b = b; c.a = a;
    return c;
}
#define YW3_WHITE     yw3_rgba(255, 255, 255, 255)
#define YW3_TEXT_DIM  yw3_rgba(160, 165, 180, 255)
#define YW3_ACCENT    yw3_rgba(240, 190, 70, 255)  /* or : titres, étiquettes */
#define YW3_ERROR     yw3_rgba(255, 120, 100, 255)
#define YW3_GOOD      yw3_rgba(140, 230, 120, 255)
#define YW3_SHADE     yw3_rgba(0, 0, 0, 110)       /* fond sombre transparent des cadres */

typedef struct Yw3Gui {
    /* tailles adaptées à la résolution */
    void (*metrics)(Yw3Metrics *out);

    /* disposition : cut_* retire une bande de *r et la renvoie */
    Yw3Rect (*centered)(float w, float h);
    Yw3Rect (*top_right)(float w, float h);
    Yw3Rect (*inset)(Yw3Rect r, float d);
    Yw3Rect (*cut_top)(Yw3Rect *r, float h, float gap);
    Yw3Rect (*cut_bottom)(Yw3Rect *r, float h, float gap);
    Yw3Rect (*cut_left)(Yw3Rect *r, float w, float gap);
    Yw3Rect (*cut_right)(Yw3Rect *r, float w, float gap);

    /* images : NULL si introuvable. Jamais d'image du jeu dans un mod : on la lit dans la ROM.
     * from_rom : macros de yw3_gui_paths.h, ex. from_rom(YW3_BG_SHOP_GRADIENT)
     * from_mod : PNG du dossier du mod, ex. from_mod("gui/fond.png") */
    Yw3Texture *(*from_rom)(const char *archive, const char *image);
    Yw3Texture *(*from_mod)(const char *path);
    void (*texture_size)(Yw3Texture *tex, float *w, float *h);
    void (*image)(Yw3Texture *tex, Yw3Rect dst, const Yw3Rect *src /* NULL = toute l'image */, Yw3Color tint);

    /* dessin */
    void (*fill)(Yw3Rect r, Yw3Color c);
    void (*box)(Yw3Rect r, Yw3Color inside);    /* cadre arrondi à contour noir */
    void (*text)(float x, float y, const char *s, Yw3Color c, int flags);
    float (*text_width)(const char *s, int flags);
    float (*text_height)(int flags);
    float (*paragraph)(Yw3Rect area, const char *s, Yw3Color c); /* renvoie la hauteur utilisée */

    /* entrées */
    int (*hotkey)(int key);           /* touche appuyée cette image ; elle ne va plus au jeu */
    int (*key_pressed)(int key);      /* touche appuyée cette image, laissée au jeu */
    int (*hovered)(Yw3Rect r);
    int (*clicked_outside)(Yw3Rect r);
    void (*block)(Yw3Rect r);         /* la souris au-dessus de r ne va pas au jeu */

    /* éléments */
    int (*button)(const char *name, Yw3Rect r, const char *label, int selected);
    Yw3Rect (*panel)(Yw3Rect r, const char *title); /* fenêtre modale, fond de boutique ; renvoie l'intérieur */
    int (*list)(const char *name, Yw3Rect r, int count, Yw3ListState *state, Yw3ListLabelFn label, void *user);
    void (*field)(float x, float *y, const char *name, const char *value); /* "Nom : valeur", avance *y */

    /* interrupteur oui / non (*value = 0 ou 1) ; renvoie 1 si la valeur a changé */
    int (*toggle)(const char *name, Yw3Rect r, const char *label, int *value);
    /* curseur : glisser, molette, flèches au survol. step = 0 : continu. Renvoie 1 si changé */
    int (*slider)(const char *name, Yw3Rect r, float *value, float min, float max, float step);
    /* rangée d'onglets ; L / R (Page préc. / suiv.) les changent. Renvoie 1 si l'onglet a changé */
    int (*tabs)(const char *name, Yw3Rect r, const char *const *names, int count, int *current);
    /* champ de saisie dans `buffer` (UTF-8, `size` octets avec le zéro final). Renvoie 1 si changé */
    int (*text_field)(const char *name, Yw3Rect r, char *buffer, int size, const char *hint);
    /* infobulle affichée si la souris reste un instant sur r */
    void (*tooltip)(Yw3Rect r, const char *text);
    /* contour de couleur autour de r (élément sélectionné au clavier ou à la manette) */
    void (*highlight)(Yw3Rect r, Yw3Color c);
} Yw3Gui;

typedef struct Yw3Api {
    uint32_t version;  /* YW3MOD_API_VERSION */
    uint8_t *mem;      /* mémoire 3DS : mem + adresse_arm */

    /* écrit dans Data\mods\yw3_modloader.log, préfixé du nom du mod ; les dernières lignes sont
     * aussi visibles dans l'onglet « Journal » de la fenêtre « Mods » */
    void (*log)(const char *fmt, ...);

    /* fonction recompilée à cette adresse ARM, ou NULL */
    RecompFn (*find)(uint32_t arm_addr);

    /* détourne la fonction à arm_addr ; *original permet d'appeler l'ancienne. 0 si refusé.
     * Plusieurs mods peuvent détourner la même fonction : le dernier chargé passe en premier, et
     * chacun DOIT appeler *original pour laisser passer les autres (sauf s'il veut tout bloquer). */
    int (*hook)(uint32_t arm_addr, RecompFn detour, RecompFn *original);

    /* appelle une fonction du jeu : arguments dans ctx->r[0..3], résultat dans ctx->r[0] */
    void (*call)(Ctx *ctx, uint32_t arm_addr);

    /* ---------------------------------------------------------------- version 2 ------------- */

    /* appelle fn(user) à chaque YW3_EVENT_... ; 0 si l'événement n'existe pas */
    int (*on)(int event, Yw3EventFn fn, void *user);

    /* interface : à n'utiliser que dans un rappel YW3_EVENT_FRAME */
    const Yw3Gui *gui;

    /* Réglages du mod, enregistrés dans Data\mods\yw3\<mod>\settings.json et modifiables dans
     * l'onglet « Réglages » de la fenêtre « Mods ». Le premier appel déclare le réglage ; chaque
     * appel renvoie la valeur actuelle (appel rapide : on peut le faire à chaque fois).
     *   label   : texte affiché (NULL = la clé)
     *   choices : "Lent|Normal|Rapide" ; renvoie l'indice choisi */
    int (*setting_bool)(const char *key, const char *label, int def);
    int (*setting_int)(const char *key, const char *label, int def, int min, int max, int step);
    int (*setting_choice)(const char *key, const char *label, const char *choices, int def);

    /* nom (dossier) du mod qui appelle */
    const char *(*mod_id)(void);

    /* --- version 3 --- */
    /* Verrou des entrées (clavier, souris, manette, tactile) : what = YW3_INPUT_LOCK_GAME ou
     * YW3_INPUT_LOCK_ALL, on = 1 pour verrouiller, 0 pour déverrouiller. Plutôt les macros
     * BASE_GAME_INPUT_LOCK() ... ci-dessous. */
    void (*input_lock)(int what, int on);
} Yw3Api;

/* Verrous des entrées. Chaque mod a les siens : ils durent jusqu'à son UNLOCK (verrouiller deux
 * fois ne demande qu'un seul UNLOCK), et ne lèvent pas ceux des autres mods. Une touche tenue au
 * déverrouillage reste cachée au jeu jusqu'à son relâchement.
 *
 *   BASE_GAME_INPUT_LOCK()   : le jeu ne reçoit plus rien ; l'interface (fenêtres, F10) si
 *   BASE_GAME_INPUT_UNLOCK()
 *   INPUT_LOCK()             : plus personne ne reçoit rien, ni le jeu ni l'interface, F10 compris.
 *   INPUT_UNLOCK()             À lever soi-même (minuteur, événement) : le joueur ne peut plus rien.
 *
 * Les macros utilisent la variable « api » du mod (static const Yw3Api *api;). Autre nom :
 * #define YW3MOD_API_VAR mon_api avant d'inclure yw3mod.h. */
#define YW3_INPUT_LOCK_GAME 0
#define YW3_INPUT_LOCK_ALL  1
#ifndef YW3MOD_API_VAR
#define YW3MOD_API_VAR api
#endif
#define BASE_GAME_INPUT_LOCK()   (YW3MOD_API_VAR)->input_lock(YW3_INPUT_LOCK_GAME, 1)
#define BASE_GAME_INPUT_UNLOCK() (YW3MOD_API_VAR)->input_lock(YW3_INPUT_LOCK_GAME, 0)
#define INPUT_LOCK()             (YW3MOD_API_VAR)->input_lock(YW3_INPUT_LOCK_ALL, 1)
#define INPUT_UNLOCK()           (YW3MOD_API_VAR)->input_lock(YW3_INPUT_LOCK_ALL, 0)

/* le seul symbole qu'un mod.dll exporte ; renvoie 0 si le mod refuse de se charger */
#define YW3MOD_INIT_NAME "Yw3ModInit"
typedef int (*Yw3ModInitFn)(const Yw3Api *api);

#if defined(_WIN32)
#define YW3MOD_EXPORT __declspec(dllexport)
#else
#define YW3MOD_EXPORT
#endif

/* Version de l'API pour laquelle le mod est compilé. Le chargeur refuse (proprement) un mod compilé
 * pour une API plus récente que la sienne. À écrire une fois dans le mod, hors de toute fonction :
 *     YW3MOD_DECLARE_API_VERSION();
 * Sans cette ligne, le mod est considéré comme compilé pour la version 1. */
#define YW3MOD_API_VERSION_NAME "Yw3ModApiVersion"
#ifdef __cplusplus
#define YW3MOD_DECLARE_API_VERSION() extern "C" YW3MOD_EXPORT const int Yw3ModApiVersion = YW3MOD_API_VERSION
#else
#define YW3MOD_DECLARE_API_VERSION() YW3MOD_EXPORT const int Yw3ModApiVersion = YW3MOD_API_VERSION
#endif

#ifdef __cplusplus
}
#endif

#endif
