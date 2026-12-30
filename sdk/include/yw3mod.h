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
#include "yw3_maps.h"       /* YW3_MAP_T101G00, YW3_MAP_FR_LES_HAUTS_DE_GRANVAL... (générées) */
#include "yw3_items.h"      /* YW3_ITEM_FR_RIZ_A_LA_PRUNE... (générées) */
#include "yw3_yokai.h"      /* YW3_YOKAI_FR_JIBANYAN... (générées) */
#include "yw3_flags.h"      /* YW3_FLAG_ARGENT_MAX_999999, YW3_FLAG_ID_<HEX>... (générées) */
#include "yw3_script.h"     /* YW3_CMD_CREATE_YOKAI... : commandes des scripts (générées) */
#include "yw3_battles.h"    /* YW3_BATTLE_ENC_DAY_Y701000_01... : combats (générés) */
#include "yw3_spawns.h"     /* yw3_spawn_table[] : points d'arrivée des scripts (générés) */

#ifdef __cplusplus
extern "C" {
#endif

/* Historique : 1 = log, find, hook, call. 2 = événements, interface (gui), réglages, journal par mod.
 * Les nouveaux champs sont toujours ajoutés à la fin de Yw3Api : un mod compilé pour une version
 * plus ancienne marche avec un chargeur plus récent. L'inverse est refusé par le chargeur
 * (voir YW3MOD_DECLARE_API_VERSION) : inutile de tester api->version dans le mod. */
#define YW3MOD_API_VERSION 11 /* 3 : input_lock. 4 : cartes (YW3_EVENT_MAP_CHANGED, map_id...), rom_list.
                              * 5 : thread du jeu (GAME_TICK, game_call, minuteurs), sauvegardes,
                              *     notifications, mémoire, données du mod, partage, rom_read
                              * 6 : game_scratch (mémoire temporaire du jeu pour game_call)
                              * 7 : warp, warp_to (téléportation)
                              * 8 : données de la partie (position, drapeaux, argent, objets, équipe),
                              *     gui->button_width, gui->text_scaled
                              * 9 : commandes des scripts du jeu (script_call, script_run),
                              *     yokai_give, battle_start (yw3_script.h, yw3_battles.h)
                              * 10 : combats (YW3_EVENT_BATTLE_START / END, battle_current),
                              *      équipe (party_get, party_set_level, party_set_exp),
                              *      déclencheurs (trigger_add, trigger_remove) ; modifs de .cfg.bin
                              *      par les mods (dossier patches\, appliqué par le lanceur)
                              * 11 : étapes des quêtes, données de la partie (save_get, save_set) ;
                              *     combattants (fighter_get, fighter_set...), attaques et coups
                              *      (on_action, on_hit), effets, parties et phases des boss,
                              *      YW3_EVENT_FIGHTER_JOIN / FIGHTER_KO / BOSS_PHASE */

/* Combat en cours, ou dernier combat fini (api->battle_current). */
enum { YW3_BATTLE_WON = 1, YW3_BATTLE_NOT_WON = 2 /* ni victoire ni défaite : fuite */, YW3_BATTLE_LOST = 3 };
typedef struct Yw3BattleState {
    int active;      /* 1 pendant un combat */
    uint32_t battle; /* empreinte du combat (YW3_BATTLE_..., yw3_battles.h) ; après la fin : le dernier */
    uint32_t object; /* boucle de combat du jeu (ywCLoopBattle), adresse ARM ; 0 hors combat */
    int result;      /* hors combat : résultat du dernier, YW3_BATTLE_WON, YW3_BATTLE_LOST ou
                      * YW3_BATTLE_NOT_WON (fuite) ; 0 pendant un combat ou avant le premier */
} Yw3BattleState;

/* Un combattant (api->fighter_get). Numéros : 0 à 5 = côté du joueur, 6 à 11 = adversaires.
 * Un boss en plusieurs parties compte pour un combattant ; ses parties s'écrivent
 * YW3_FIGHTER_PART(numéro, partie), partie = 0 à Yw3Fighter.parts - 1, et marchent dans toutes les
 * fonctions fighter_*. Le numéro seul = la partie 0. */
#define YW3_FIGHTER_COUNT 12
#define YW3_FIGHTER_ENEMY 6 /* premier adversaire */
#define YW3_FIGHTER_PART(index, part) ((index) | (part) << 8)
typedef struct Yw3Fighter {
    int index;
    uint32_t yokai;       /* ParamID : YW3_YOKAI_FR_... (yw3_yokai.h) */
    uint32_t handle;      /* poignée du jeu, différente pour deux Yo-kai identiques */
    uint32_t record;      /* fiche du combattant, adresse ARM (champs : yw3_addrs_user.h) */
    int level;
    int hp, hp_max;
    int hp_min;           /* les dégâts ne descendent pas en dessous (0 normalement) */
    int attack, spirit, defense, speed; /* sans les bonus du moment : voir fighter_stat */
    int soul, soul_max;   /* jauge d'âme ; pleine = âmultime prête */
    int ko;               /* 1 : K.-O. */
    int reserve;          /* 1 : pas sur le plateau */
    int undying;          /* 1 : ne peut pas tomber sous 1 PV (YW3_FIGHTER_UNDYING) */
    int tile;             /* case du plateau */
    uint32_t commands[8]; /* ses attaques, pour fighter_command ; 0 = aucune. [0] attaque, [1] technique,
                           * [2] animation, [4] âmultime */
    uint64_t effects;     /* effets en cours, un bit par effet : f.effects >> YW3_EFFECT_FEAR & 1 */
    int part, parts;      /* partie lue, et nombre de parties (1 : combattant ordinaire) */
    int phase, phases;    /* boss : phase en cours et nombre de phases ; 0 : pas de phases */
    int weak, resist;     /* éléments (YW3_ELEMENT_...) qui font x1,5 et x0,5 sur lui ; 0 = aucun */
    int guard;            /* chance de se mettre en garde, en % */
    int tribe;            /* tribu : 1 vaillant, 2 mystérieux, 3 costaud, 4 charmant, 5 bienveillant,
                           * 6 sombre, 7 sinistre, 8 insaisissable, 9 maléfique... ; 0 = aucune */
} Yw3Fighter;

/* ce que change api->fighter_set */
enum {
    YW3_FIGHTER_HP = 0,  /* 1 à hp_max ; pour 0 : fighter_ko */
    YW3_FIGHTER_HP_MAX,
    YW3_FIGHTER_HP_MIN,  /* 1 : le combattant ne peut pas être achevé */
    YW3_FIGHTER_ATTACK,
    YW3_FIGHTER_SPIRIT,
    YW3_FIGHTER_DEFENSE,
    YW3_FIGHTER_SPEED,
    YW3_FIGHTER_SOUL,    /* 0 à soul_max */
    YW3_FIGHTER_UNDYING, /* 0 / 1 : reste à 1 PV au lieu de tomber K.-O. (drapeau du jeu) */
    YW3_FIGHTER_WEAK,    /* élément YW3_ELEMENT_... qui lui fait x1,5 */
    YW3_FIGHTER_RESIST,  /* élément qui lui fait x0,5 */
    YW3_FIGHTER_GUARD,   /* 0 à 100 */
    YW3_FIGHTER_PHASE,   /* boss à phases seulement : 1 à phases */
    YW3_FIGHTER_FIELD_COUNT
};

enum {
    YW3_ELEMENT_NONE = 0, YW3_ELEMENT_FIRE, YW3_ELEMENT_WATER, YW3_ELEMENT_LIGHTNING, YW3_ELEMENT_EARTH,
    YW3_ELEMENT_ICE, YW3_ELEMENT_WIND, YW3_ELEMENT_DRAIN, YW3_ELEMENT_PHYSICAL, YW3_ELEMENT_HEAL
};

/* Effets (api->fighter_effect, bits de Yw3Fighter.effects). Force : voir fighter_effect.
 * « _UP2 / _DOWN2 » : la deuxième famille du jeu (inspiritation), qui s'ajoute à la première. */
enum {
    YW3_EFFECT_KO = 0,           /* lecture seule : fighter_ko, fighter_revive */
    YW3_EFFECT_RESERVE = 4,      /* lecture seule */
    YW3_EFFECT_GUARDING = 5,     /* en garde */
    YW3_EFFECT_ATTACK_UP = 16, YW3_EFFECT_DEFENSE_UP, YW3_EFFECT_SPEED_UP, YW3_EFFECT_SPIRIT_UP,
    YW3_EFFECT_ATTACK_DOWN = 24, YW3_EFFECT_DEFENSE_DOWN, YW3_EFFECT_SPEED_DOWN, YW3_EFFECT_SPIRIT_DOWN,
    YW3_EFFECT_FEAR = 32,        /* paresse, peur : n'agit plus */
    YW3_EFFECT_CONFUSED = 33,    /* attaque ses alliés */
    YW3_EFFECT_MONEY_LOSS = 34,
    YW3_EFFECT_POISON = 35,      /* perd des PV régulièrement */
    YW3_EFFECT_STUCK = 36,       /* ne peut plus bouger */
    YW3_EFFECT_REGEN = 40,       /* récupère des PV régulièrement */
    YW3_EFFECT_ATTACK_UP2 = 48, YW3_EFFECT_DEFENSE_UP2, YW3_EFFECT_SPEED_UP2, YW3_EFFECT_SPIRIT_UP2,
    YW3_EFFECT_ATTACK_DOWN2 = 56, YW3_EFFECT_DEFENSE_DOWN2, YW3_EFFECT_SPEED_DOWN2, YW3_EFFECT_SPIRIT_DOWN2,
    YW3_EFFECT_COUNT = 60
};
typedef struct Yw3Effect { /* api->fighter_effect_get */
    int strength;
    int turns;    /* nombre d'actions du combat restantes ; -1 : jusqu'à ce qu'on le retire */
    int duration; /* le même, au départ */
    int interval; /* poison, régénération : actions entre deux effets ; -1 sinon */
    int source;   /* combattant qui l'a posé, -1 : aucun */
} Yw3Effect;

/* Une des 8 attaques d'un combattant (api->fighter_attack_get / fighter_attack_set). */
enum { YW3_ATTACK_NORMAL = 0, YW3_ATTACK_TECHNIQUE = 1, YW3_ATTACK_INSPIRIT = 2 };
typedef struct Yw3Attack {
    uint32_t command, ability; /* lecture seule, comme dans Yw3Action */
    int category;              /* lecture seule : YW3_ATTACK_... */
    int kind;                  /* lecture seule : 5 = âmultime */
    float power;               /* puissance, par coup */
    int hits;                  /* nombre de coups, 1 à 16 */
    int element;               /* YW3_ELEMENT_... */
    int cost;                  /* coût en âme */
} Yw3Attack;

/* Une attaque qui commence (api->on_action). */
typedef struct Yw3Action {
    int attacker;     /* combattant, -1 : aucun (objet, événement) */
    int target;       /* MODIFIABLE : combattant visé, -1 : pas encore choisi, ou plusieurs. Le jeu en
                       * choisit un autre si celui-ci n'est pas possible (K.-O., en réserve) */
    uint32_t command; /* l'attaque, comme Yw3Fighter.commands */
    uint32_t ability; /* sa fiche (nom, niveau) */
    int kind;         /* genre d'attaque, 5 = âmultime */
    uint32_t record;  /* fiche de l'action, adresse ARM */
    int cancel;       /* À ÉCRIRE : 1 = l'attaque n'a pas lieu */
    int category;     /* YW3_ATTACK_NORMAL, YW3_ATTACK_TECHNIQUE, YW3_ATTACK_INSPIRIT, autre : objet... */
    int attacker_part;
    int target_part;  /* MODIFIABLE, avec target : partie visée d'un boss */
} Yw3Action;
typedef void (*Yw3ActionFn)(Yw3Action *action, void *user);

/* Effet calculé d'une attaque sur une cible, avant qu'il s'applique (api->on_hit). */
#define YW3_HIT_DAMAGE 1u /* bits de Yw3Hit.flags */
#define YW3_HIT_HEAL   2u
/* bits de Yw3Hit.result : ce qui s'est passé */
#define YW3_RESULT_TOUCHED       1u
#define YW3_RESULT_CRITICAL      2u
#define YW3_RESULT_GUARDED       4u
#define YW3_RESULT_MISSED        8u
#define YW3_RESULT_EFFECT        16u  /* un effet (peur, bonus...) a réussi */
#define YW3_RESULT_EFFECT_FAILED 32u
#define YW3_RESULT_WEAK          64u  /* faiblesse : dégâts x1,5 */
#define YW3_RESULT_RESIST        128u /* résistance : dégâts x0,5 */
typedef struct Yw3Hit {
    int attacker, target; /* combattants, -1 : aucun */
    uint32_t command, ability;
    int kind;
    int count;            /* nombre de coups de l'enchaînement */
    uint32_t flags;       /* effets de l'attaque : YW3_HIT_DAMAGE, YW3_HIT_HEAL... */
    uint32_t record;      /* fiche du coup, adresse ARM */
    int damage;           /* À ÉCRIRE si besoin : dégâts, 0 à 9999 */
    int heal;             /* À ÉCRIRE si besoin : soin, 0 à 9999 */
    uint32_t result;      /* YW3_RESULT_... */
    uint64_t effects;     /* À ÉCRIRE si besoin : effets que l'attaque va poser ; 0 = aucun. Enlever des
                           * bits seulement ; pour en ajouter : fighter_effect */
    int category;         /* YW3_ATTACK_... */
    int attacker_part, target_part; /* parties de boss : YW3_FIGHTER_PART(h->target, h->target_part) */
} Yw3Hit;
typedef void (*Yw3HitFn)(Yw3Hit *hit, void *user);

/* Un Yo-kai de l'équipe (api->party_get). */
typedef struct Yw3PartyMember {
    uint32_t yokai;  /* ParamID : YW3_YOKAI_FR_... (yw3_yokai.h) */
    int level;       /* 1 à 99 */
    uint32_t exp;    /* expérience (remise à 0 par party_set_level, comme dans le jeu) */
    uint32_t handle; /* poignée du jeu (commandes de script : set_yokai_level...) */
    uint32_t record; /* fiche du Yo-kai, adresse ARM : +8 ParamID, +44 expérience, +77 niveau */
} Yw3PartyMember;

/* Déclencheur (api->trigger_add) : zone ronde sur une carte, vue de dessus (rayon autour de x, z),
 * et de ± height en hauteur (0 = rayon). Rappel dans le thread du jeu. */
enum { YW3_TRIGGER_ENTER = 1, YW3_TRIGGER_LEAVE = 2, YW3_TRIGGER_TALK = 3 };
typedef void (*Yw3TriggerFn)(int id, int kind, void *user);
typedef struct Yw3Trigger {
    uint32_t map;            /* carte (api->crc32("t101g00"), YW3_MAP_...) ; 0 = toutes */
    float x, y, z;           /* centre, comme api->player_pos */
    float radius, height;
    int key;                 /* YW3_KEY_... pour YW3_TRIGGER_TALK (A / Sud de la manette = YW3_KEY_RETURN) ; 0 = aucune */
    Yw3TriggerFn fn;
    void *user;
} Yw3Trigger;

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
    YW3_EVENT_MAP_CHANGED = 4,      /* le joueur est arrivé sur une autre carte (api->map_id, map_previous),
                                     * appelé dans le thread de rendu, une fois la carte chargée (version 4).
                                     * api->event_value() = nouvelle carte (version 5) */
    /* --- version 5 : appelés dans le THREAD DU JEU, où api->game_call marche --- */
    YW3_EVENT_GAME_TICK = 5,        /* une fois par image du jeu, juste après sa mise à jour */
    YW3_EVENT_SAVE_LOADED = 6,      /* une partie vient d'être lue (event_value = numéro de la partie) */
    YW3_EVENT_SAVE_WRITTEN = 7,     /* le jeu a fini d'écrire une partie sur le disque (event_value = numéro) */
    YW3_EVENT_BATTLE_START = 8,     /* un combat commence (thread du jeu) ; event_value = combat (YW3_BATTLE_...,
                                     * yw3_battles.h) : scripts, battle_start, Yo-kai sur la carte (version 10) */
    YW3_EVENT_BATTLE_END = 9,       /* le combat est fini (retour sur la carte) ; event_value = même combat ;
                                     * victoire ou non : api->battle_current(&e), e.result (version 10) */
    YW3_EVENT_FIGHTER_JOIN = 10,    /* un combattant arrive (début du combat, renfort, remplacement) ;
                                     * event_value = son numéro (fighter_get). Le bon moment pour changer
                                     * ses PV ou ses stats (version 11) */
    YW3_EVENT_FIGHTER_KO = 11,      /* un combattant vient de tomber K.-O. ; event_value = son numéro (version 11) */
    YW3_EVENT_BOSS_PHASE = 12,      /* un boss change de phase ; event_value = son numéro, la phase est dans
                                     * Yw3Fighter.phase (version 11) */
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

    /* --- version 8 --- */
    /* largeur d'un bouton qui affiche label en entier (à donner à cut_left / cut_right). Un bouton
     * trop étroit réduit son texte (jusqu'à 65 %), puis le raccourcit avec « .. ». */
    float (*button_width)(const char *label);
    /* comme text, avec une taille multipliée par scale (0.5 = moitié, 2 = double) */
    void (*text_scaled)(float x, float y, const char *s, Yw3Color c, int flags, float scale);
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

    /* --- version 4 --- */
    /* Cartes. Identifiant = CRC32 du nom de la carte (« t101g00 »), comme dans les données du jeu ;
     * 0 = aucune carte (écran titre, chargement). Mis à jour juste avant YW3_EVENT_MAP_CHANGED. */
    uint32_t (*map_id)(void);       /* carte en cours */
    uint32_t (*map_previous)(void); /* carte d'avant le dernier changement */
    /* nom de la carte (« t101g00 »), lu dans la ROM ; NULL si inconnue. Pointeur valable jusqu'à la
     * fin du jeu. Le premier appel lit la liste des cartes (un instant). */
    const char *(*map_name)(uint32_t id);

    /* Fichiers de la ROM du joueur dont le chemin commence par prefix (ex. "data/character/") :
     * fn(chemin, user) pour chacun. Renvoie leur nombre, -1 si la ROM est illisible. Sert à
     * connaître le contenu du jeu ; les fichiers eux-mêmes ne se copient pas dans un mod. */
    int (*rom_list)(const char *prefix, void (*fn)(const char *path, void *user), void *user);

    /* --- version 5 --- */
    /* Valeur attachée à l'événement en cours (voir YW3_EVENT_...), 0 sinon. */
    uint32_t (*event_value)(void);

    /* Thread du jeu. Les fonctions du jeu ne s'appellent que dans ce thread : dans un rappel
     * GAME_TICK / SAVE_LOADED / SAVE_WRITTEN, dans un détour (api->hook), dans run_on_game ou dans
     * un minuteur. Ailleurs (YW3_EVENT_FRAME, interface...), passer par run_on_game.
     *   game_call : appelle la fonction à arm_addr avec r0..r3 = a0..a3, renvoie r0.
     *               0 et une ligne de journal si on n'est pas dans le thread du jeu.
     *   on_game_thread : 1 si game_call marche ici. */
    uint32_t (*game_call)(uint32_t arm_addr, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
    int (*on_game_thread)(void);
    /* fn(user) au prochain tick du jeu, dans le thread du jeu. Appelable de partout. */
    int (*run_on_game)(Yw3EventFn fn, void *user);

    /* Minuteurs, exécutés dans le thread du jeu (game_call y marche). Renvoient un numéro (> 0) pour
     * cancel. Précision : une image (~16 ms). Le jeu en pause (menu Windows) les met en pause aussi. */
    int (*after)(uint32_t ms, Yw3EventFn fn, void *user); /* une fois, dans ms millisecondes */
    int (*every)(uint32_t ms, Yw3EventFn fn, void *user); /* toutes les ms millisecondes */
    void (*cancel)(int timer);                            /* seulement les minuteurs de ce mod */

    /* Petit message en bas à droite de l'écran, avec le nom du mod. ms = durée (0 = 3 s). */
    void (*notify)(const char *text, uint32_t ms);

    /* Mémoire 3DS lue / écrite seulement si l'adresse est valable (sinon 0 et une ligne de journal,
     * au lieu d'un plantage). Voir aussi yw3_read32 / yw3_write32 ci-dessous. */
    int (*mem_read)(uint32_t arm_addr, void *out, uint32_t size);
    int (*mem_write)(uint32_t arm_addr, const void *in, uint32_t size);

    /* Données du mod, gardées d'un lancement à l'autre : Data\mods\yw3\<mod>\data.json.
     *   store_get : copie la valeur dans out (tronquée à size - 1, zéro final) ; renvoie sa longueur
     *               entière, -1 si la clé n'existe pas. out = NULL : longueur seulement.
     *   store_set : value = NULL efface la clé. Écrit le fichier tout de suite ; renvoie 1 si réussi. */
    int (*store_get)(const char *key, char *out, int size);
    int (*store_set)(const char *key, const char *value);

    /* Partage entre mods : un mod publie un pointeur sous un nom (souvent une table de fonctions),
     * les autres le récupèrent. Un nom appartient au premier mod qui le publie (ptr = NULL le retire).
     * Mettre le mod qui publie dans "Dependencies" de l'info.json des autres : il est chargé avant. */
    int (*share)(const char *name, void *ptr);
    void *(*shared)(const char *name);

    /* Un fichier de la ROM du joueur, ex. "data/res/map/warp_config_0.01b.cfg.bin", en mémoire.
     * Avec les changements des mods actifs (patches\, include\), comme le jeu le voit.
     * À libérer avec free_mem. NULL si introuvable. Pour lire le contenu du jeu, pas pour le copier. */
    void *(*rom_read)(const char *path, uint32_t *size);
    void (*free_mem)(void *p);

    /* CRC32 d'une chaîne, comme les identifiants du jeu : crc32("t101g00") = id de la carte. */
    uint32_t (*crc32)(const char *s);
    /* dossier du mod (chemin complet, UTF-8), ex. pour ses propres fichiers */
    const char *(*mod_dir)(void);

    /* ---------------------------------------------------------------- version 6 ------------- */

    /* Zone de size octets (16 Ko au plus par rappel), mise à zéro, dans la MÉMOIRE DU JEU, sous sa
     * pile : pour passer à game_call une structure ou une chaîne (adresse ARM). Seulement dans le
     * thread du jeu ; valable jusqu'à la fin du rappel en cours (tick, run_on_game, détour...).
     * Écrire dedans avec yw3_write32 ou api->mem + adresse. 0 si refusé. */
    uint32_t (*game_scratch)(uint32_t size);

    /* ---------------------------------------------------------------- version 7 ------------- */

    /* Téléportation, comme un changement de carte du jeu (fondu, chargement). map = CRC32 de la carte :
     * YW3_MAP_T101G00, YW3_MAP_FR_LES_HAUTS_DE_GRANVAL (yw3_maps.h), api->crc32("t101g00")...
     *   warp    : au point du voyage rapide de la carte s'il y en a un, sinon à l'entrée de la carte
     *   warp_to : à la position x, y, z (angle en degrés), à toi de la choisir sur le sol
     * Marchent de partout. Dans le thread du jeu, la demande part tout de suite et le résultat est
     * celui du jeu ; ailleurs elle part au prochain tick et 1 veut dire « envoyée ». 0 si refusée :
     * carte inconnue, pas de partie en cours, changement de carte déjà en cours (voir le journal).
     * Arrivée : YW3_EVENT_MAP_CHANGED, une demi-seconde plus tard environ. */
    int (*warp)(uint32_t map);
    int (*warp_to)(uint32_t map, float x, float y, float z, float angle);

    /* ---------------------------------------------------------------- version 8 ------------- */

    /* Données de la partie (fonctions du jeu de yw3_addrs_user.h, statut [lu] : voir le journal).
     * LECTURES : seulement dans le thread du jeu (tick, run_on_game, minuteur, détour), 0 ailleurs
     *            et tant qu'aucune partie n'est chargée.
     * ÉCRITURES : de partout ; tout de suite dans le thread du jeu, sinon au prochain tick. Chacune
     *            écrit une ligne dans le journal. */

    /* position du joueur sur la carte (x, y, z) ; 1 si lue. Pour le déplacer :
     * api->warp_to(api->map_id(), x, y, z, angle) (recharge la carte). */
    int (*player_pos)(float *out_xyz);

    /* drapeaux d'histoire globaux, comme Get/SetGlobalBitFlag et Get/SetGlobalByteFlag des scripts.
     * id = identifiant 32 bits du drapeau (empreinte de son nom). */
    uint32_t (*flag_get)(uint32_t id);                  /* 0 / 1 */
    void (*flag_set)(uint32_t id, uint32_t value);
    uint32_t (*flag_byte_get)(uint32_t id);             /* 0 à 255 */
    void (*flag_byte_set)(uint32_t id, uint32_t value);

    /* argent du personnage joué ; money_add plafonne (300 000 ou 999 999) et ne passe jamais sous 0 */
    uint32_t (*money_get)(void);
    void (*money_add)(int32_t delta);

    /* objets : item = YW3_ITEM_FR_... (yw3_items.h). item_give : 1 si ajouté (dans le thread du jeu),
     * 1 = envoyé ailleurs ; 0 si l'objet est inconnu ou la quantité maximale atteinte. */
    uint32_t (*item_count)(uint32_t item);
    int (*item_give)(uint32_t item, uint32_t count);
    void (*item_remove)(uint32_t item, uint32_t count);

    /* équipe : nombre de Yo-kai, et présence d'un Yo-kai (YW3_YOKAI_FR_..., yw3_yokai.h) */
    uint32_t (*party_count)(void);
    int (*party_has)(uint32_t yokai);

    /* ---------------------------------------------------------------- version 9 ------------- */

    /* Commandes des scripts du jeu (.xq) : les commandes que les scripts d'événements appellent
     * (YW3_CMD_... de yw3_script.h, noms de l'outil XtractQuery). args décrit les arguments qui
     * suivent, une lettre chacun :
     *   i entier, u ou h entier non signé / empreinte CRC32, f flottant (double), s chaîne
     *   api->script_call(YW3_CMD_GET_PARTY_NUM, "");
     *   api->script_run(YW3_CMD_SET_GLOBAL_BIT_FLAG, "hi", 0x0928eb7au, 1);
     * script_call : dans le thread du jeu seulement (tick, run_on_game, minuteur, détour) ; renvoie
     *               la valeur du résultat (entier, ou les bits d'un flottant), 0 ailleurs.
     * script_run  : de partout ; tout de suite dans le thread du jeu, sinon au prochain tick.
     *               Écrit l'appel et son résultat dans le journal.
     * Les commandes qui attendent (wait, coroutines) ou qui lisent l'état de l'interpréteur ne
     * marchent pas toutes : tester. */
    int32_t (*script_call)(uint32_t command, const char *args, ...);
    void (*script_run)(uint32_t command, const char *args, ...);
    uint32_t (*script_handler)(uint32_t command); /* adresse ARM de la commande, 0 si inconnue */

    /* donne un Yo-kai (YW3_YOKAI_FR_..., yw3_yokai.h) au niveau voulu (1 à 99), comme le font les
     * événements (AddPartyEx2 : create_yokai puis set_yokai_level) : dans l'équipe, ou la boîte si
     * l'équipe est pleine. 0 sans partie chargée (écran titre). Dans le thread du jeu, 1 = donné et
     * 0 = refusé ; ailleurs, 1 = demandé, et le résultat est dans le journal. */
    int (*yokai_give)(uint32_t yokai, uint32_t level);

    /* lance un combat de la ROM (YW3_BATTLE_..., yw3_battles.h : empreinte de son nom). map = sa
     * carte (yw3_battle_table) : si ce n'est pas la carte en cours, téléportation d'abord, puis
     * combat 1,5 s après l'arrivée ; 0 = sur place (combats communs, ou carte inconnue). */
    int (*battle_start)(uint32_t battle, uint32_t map);

    /* ---- version 10 ---- */
    /* combat en cours : 1 pendant un combat (out peut être NULL). Partout. */
    int (*battle_current)(Yw3BattleState *out);

    /* équipe : place 0 à 5 (ordre du jeu : haut gauche, haut milieu, haut droite, bas droite, bas
     * milieu, bas gauche). Thread du jeu seulement (GAME_TICK, run_on_game, minuteur, détour).
     * 0 si la place est vide ou hors partie. */
    int (*party_get)(int slot, Yw3PartyMember *out);
    int (*party_set_level)(int slot, int level); /* comme set_yokai_level : met les stats à jour */
    int (*party_set_exp)(int slot, uint32_t exp);

    /* déclencheurs : renvoie un numéro (0 si refusé). Copié : `t` peut être une variable locale. */
    int (*trigger_add)(const Yw3Trigger *t);
    void (*trigger_remove)(int id);

    /* ---- version 11 : combattants (combats normaux ; numéros 0 à 11, voir Yw3Fighter) ---- */
    /* LECTURE, partout. 0 hors combat ou si la place est vide. */
    int (*fighter_get)(int index, Yw3Fighter *out);
    /* attaque, esprit, défense ou vitesse (YW3_FIGHTER_ATTACK...) avec les bonus du moment.
     * Thread du jeu seulement. */
    int (*fighter_stat)(int index, int what);

    /* CHANGEMENTS : de partout ; tout de suite dans le thread du jeu, sinon au prochain tick (1 veut
     * alors dire « envoyé »). 0 si refusé (voir le journal).
     *   api->fighter_set(6, YW3_FIGHTER_HP, 1);      le premier adversaire n'a plus qu'un PV */
    int (*fighter_set)(int index, int what, int value);
    int (*fighter_ko)(int index);
    int (*fighter_revive)(int index); /* debout, tous ses PV */
    /* lui fait lancer une attaque : une des siennes (Yw3Fighter.commands), ou une autre */
    int (*fighter_command)(int index, uint32_t command);
    /* EFFETS (YW3_EFFECT_...). Poser le même effet deux fois le remplace ; le jeu en refuse certains si
     * un effet contraire est là (alors 0).
     *   strength : stats en 1 à 50 (10 = 20 %, 50 = 100 %) ; poison et régénération, en % des PV max ;
     *              sans importance pour les autres.
     *   turns    : durée en ACTIONS du combat (chaque attaque de n'importe qui compte 1), comme le jeu :
     *              30 pour un bonus ordinaire ; 0 = jusqu'à ce qu'on le retire.
     *     api->fighter_effect(6, YW3_EFFECT_ATTACK_DOWN, 20, 15);   attaque -40 % pendant 15 actions */
    int (*fighter_effect)(int index, int effect, int strength, int turns);
    int (*fighter_effect_remove)(int index, int effect);
    /* LECTURE, partout : 1 si l'effet est là (out peut être NULL). Force et durée à 0 si le jeu ne les
     * garde pas pour cet effet. */
    int (*fighter_effect_get)(int index, int effect, Yw3Effect *out);

    /* SES ATTAQUES pour ce combat, numéro 0 à 7 comme Yw3Fighter.commands. Lire, changer, réécrire :
     *     Yw3Attack a;
     *     if (api->fighter_attack_get(0, 0, &a)) { a.power *= 2; api->fighter_attack_set(0, 0, &a); }
     * La fiche de la ROM ne change pas : un autre combattant avec la même attaque garde la sienne. */
    int (*fighter_attack_get)(int index, int slot, Yw3Attack *out);
    int (*fighter_attack_set)(int index, int slot, const Yw3Attack *attack);

    /* RAPPELS, dans le thread du jeu. Plusieurs mods : chacun voit ce que les précédents ont changé.
     *   on_action : une attaque commence ; a->cancel = 1 la bloque, a->target change la cible.
     *   on_hit    : ses effets sont calculés, une fois par cible ; h->damage, h->heal et
     *               h->effects modifiables ; h->result dit si le coup est critique, gardé, raté...
     *     static void double_degats(Yw3Hit *h, void *user) {
     *         if (h->attacker >= 0 && h->attacker < YW3_FIGHTER_ENEMY) h->damage *= 2;
     *     } */
    int (*on_action)(Yw3ActionFn fn, void *user);
    int (*on_hit)(Yw3HitFn fn, void *user);

    /* QUÊTES du journal, celles du jeu et celles des mods. quest = crc32("qsa0004").
     * Étape : 0 inconnue, 1 disponible, 2 acceptée, 255 finie, les autres propres à la quête.
     *   quest_get : dans le thread du jeu seulement, 0 ailleurs.
     *   quest_set : de partout ; change l'étape sans rien d'autre (ni fenêtre, ni récompense). */
    int (*quest_get)(uint32_t quest);
    int (*quest_set)(uint32_t quest, uint32_t phase);

    /* DONNÉES DE LA PARTIE : comme store_get / store_set, mais propres à la partie en cours. Lues avec
     * elle (prêtes à YW3_EVENT_SAVE_LOADED), écrites seulement quand le joueur sauvegarde, vides dans une
     * nouvelle partie. Fichier : Data\mods\yw3_extensions\<mod>\game<N>.txt. */
    int (*save_get)(const char *key, char *out, int size);
    int (*save_set)(const char *key, const char *value);
} Yw3Api;

/* Lecture / écriture d'un entier dans la mémoire du jeu (0 si l'adresse n'est pas valable). */
static inline uint32_t yw3_read32(const Yw3Api *a, uint32_t addr) {
    uint32_t v = 0;
    a->mem_read(addr, &v, 4);
    return v;
}
static inline uint16_t yw3_read16(const Yw3Api *a, uint32_t addr) {
    uint16_t v = 0;
    a->mem_read(addr, &v, 2);
    return v;
}
static inline uint8_t yw3_read8(const Yw3Api *a, uint32_t addr) {
    uint8_t v = 0;
    a->mem_read(addr, &v, 1);
    return v;
}
static inline int yw3_write32(const Yw3Api *a, uint32_t addr, uint32_t v) { return a->mem_write(addr, &v, 4); }
static inline int yw3_write16(const Yw3Api *a, uint32_t addr, uint16_t v) { return a->mem_write(addr, &v, 2); }
static inline int yw3_write8(const Yw3Api *a, uint32_t addr, uint8_t v) { return a->mem_write(addr, &v, 1); }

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
