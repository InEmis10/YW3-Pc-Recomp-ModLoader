/* debug_menu : menu de débogage pour tester les mods (F6).
 *
 * Onglets :
 *  - Téléportation : points du voyage rapide (miroirs) ou n'importe quelle carte de la ROM (recherche) ;
 *  - Joueur        : carte, position, argent ; mémoriser une position et y revenir ;
 *  - Drapeaux      : lire / changer un drapeau d'histoire (identifiant ou nom) ;
 *  - Objets        : tous les objets de la ROM, nombre possédé, donner / retirer ;
 *  - Yo-kai        : tous les Yo-kai de la ROM, présence dans l'équipe ;
 *  - Équipe        : niveaux, expérience, déclencheur de test ;
 *  - Combat        : lancer un combat de la ROM ; les 12 combattants, effets, multiplicateurs de dégâts ;
 *  - Caméra        : rotation, angle, distance, champ de vision.
 *
 * Tout vient de la ROM du joueur, rien n'est copié dans le mod :
 *  - points du voyage rapide : data/res/map/warp_config_0.01b.cfg.bin (WARP_INFO) ;
 *  - cartes : dossiers data/map/<id>/, noms : data/res/text/system_text_fr.cfg.bin ;
 *  - objets : data/res/item/item_config_*.cfg.bin + data/res/text/item_text_fr.cfg.bin ;
 *  - Yo-kai : data/res/character/chara_param_* + chara_base_* + data/res/text/chara_text_fr.cfg.bin.
 *
 * Les valeurs du jeu (position, argent, nombre d'objets...) se lisent dans le thread du jeu : un
 * minuteur les recopie quatre fois par seconde, l'interface affiche cette copie.
 * API version 11 : warp, warp_to, player_pos, flag_*, money_*, item_*, party_*, fighter_*, on_hit...
 */
#define YW3_FLAGS_TABLE /* yw3_flag_table[] : drapeaux connus, pour la liste de l'onglet Drapeaux */
#define YW3_BATTLES_TABLE /* yw3_battle_table[] : combats de la ROM, pour « Combattre » */
#define YW3_SPAWNS_TABLE /* yw3_spawn_table[] : points d'arrivée des scripts */
#include "yw3mod.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

YW3MOD_DECLARE_API_VERSION();

#define MAX_POINTS 128
#define MAX_MAPS 1200
#define MAX_ITEMS 2600
#define MAX_YOKAI 1600

#define NOUN_INFO 0x2240ea93u             /* CRC32("NOUN_INFO") : [nom, 0, ..., texte] */
#define CHARA_PARAM_INFO 0x4bc0a14au      /* [paramètre, base, ...] */
#define CHARA_BASE_YOKAI_INFO 0x247bf9eau /* [base, ?, ?, ?, nom, ...] */

static const Yw3Api *api;

/* --- lecture des .cfg.bin de Level-5 ---------------------------------------------------------- */
static uint32_t cfg_u32(const uint8_t *b, uint32_t o) {
    return b[o] | b[o + 1] << 8 | b[o + 2] << 16 | (uint32_t)b[o + 3] << 24;
}

typedef struct CfgRow {
    uint32_t key, count;
    int type[8];        /* 0 chaîne, 1 entier, 2 flottant */
    uint32_t val[8];
    const char *str[8]; /* chaînes (type 0), NULL sinon */
} CfgRow;

static void cfg_each(const uint8_t *b, uint32_t size, void (*fn)(const CfgRow *row, void *user), void *user) {
    uint32_t n, str_off, str_len, p = 0x10, i, k;
    if (size < 16) return;
    n = cfg_u32(b, 0);
    str_off = cfg_u32(b, 4);
    str_len = cfg_u32(b, 8);
    if (str_off > size || str_len > size - str_off) return;
    for (k = 0; k < n && p + 5 <= size; ++k) {
        CfgRow row;
        const uint32_t types = p + 5;
        memset(&row, 0, sizeof row);
        row.key = cfg_u32(b, p);
        row.count = b[p + 4];
        p = (types + (row.count + 3) / 4 + 3) & ~3u;
        for (i = 0; i < row.count; ++i, p += 4) {
            if (p + 4 > size) return;
            if (i >= 8) continue;
            row.type[i] = (b[types + i / 4] >> ((i % 4) * 2)) & 3;
            row.val[i] = cfg_u32(b, p);
            if (row.type[i] == 0 && row.val[i] < str_len) row.str[i] = (const char *)b + str_off + row.val[i];
        }
        fn(&row, user);
    }
}

static float as_float(const CfgRow *r, int i) {
    float f;
    if (r->type[i] == 1) return (float)(int32_t)r->val[i]; /* certains nombres ronds sont des entiers */
    memcpy(&f, &r->val[i], 4);
    return f;
}

static void cfg_file(const char *path, void (*fn)(const CfgRow *row, void *user), void *user) {
    uint32_t size = 0;
    uint8_t *b = api->rom_read(path, &size);
    if (!b) {
        api->log("introuvable dans la ROM : %s", path);
        return;
    }
    cfg_each(b, size, fn, user);
    api->free_mem(b);
}

/* copie sans les balises de couleur <CN>...</C> */
static void copy_text(char *dst, size_t size, const char *s) {
    size_t o = 0;
    int in_tag = 0;
    for (; *s && o + 1 < size; ++s) {
        if (*s == '<') in_tag = 1;
        else if (*s == '>') in_tag = 0;
        else if (!in_tag) dst[o++] = *s;
    }
    dst[o] = 0;
}

/* Table identifiant -> texte d'un fichier de noms (NOUN_INFO), triée pour la recherche. */
typedef struct Noun { uint32_t id; char text[64]; } Noun;
typedef struct NounTable { Noun *v; int count, cap; } NounTable;

static void on_noun(const CfgRow *r, void *user) {
    NounTable *t = user;
    if (r->key != NOUN_INFO || r->count < 6 || !r->str[5] || !r->str[5][0]) return;
    if (t->count == t->cap) {
        Noun *n = realloc(t->v, sizeof *n * (size_t)(t->cap ? t->cap * 2 : 512));
        if (!n) return;
        t->v = n;
        t->cap = t->cap ? t->cap * 2 : 512;
    }
    t->v[t->count].id = r->val[0];
    copy_text(t->v[t->count].text, sizeof t->v[0].text, r->str[5]);
    ++t->count;
}

static int noun_cmp(const void *a, const void *b) {
    const Noun *x = a, *y = b;
    return x->id < y->id ? -1 : x->id > y->id;
}

static void nouns_load(NounTable *t, const char *path) {
    cfg_file(path, on_noun, t);
    if (t->v) qsort(t->v, (size_t)t->count, sizeof t->v[0], noun_cmp);
}

static const char *noun_of(const NounTable *t, uint32_t id) {
    int lo = 0, hi = t->count - 1;
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        if (t->v[mid].id == id) return t->v[mid].text;
        if (t->v[mid].id < id) lo = mid + 1;
        else hi = mid - 1;
    }
    return NULL;
}

/* premier fichier de la ROM dont le chemin commence par prefix */
static void on_first(const char *path, void *user) {
    char *out = user;
    if (!out[0]) snprintf(out, 160, "%s", path);
}
static int find_file(const char *prefix, char out[160]) {
    out[0] = 0;
    api->rom_list(prefix, on_first, out);
    return out[0] != 0;
}

/* --- recherche dans une liste ----------------------------------------------------------------- */
typedef const char *(*LabelOf)(int index);
typedef struct Filter {
    char search[32], last[32];
    int *idx, count;
    Yw3ListState state;
} Filter;

static int contains_nocase(const char *s, const char *sub) {
    size_t n = strlen(sub), i;
    if (!n) return 1;
    for (; *s; ++s) {
        for (i = 0; i < n; ++i) {
            char a = s[i], b = sub[i];
            if (!a) return 0;
            if (a >= 'A' && a <= 'Z') a = (char)(a - 'A' + 'a');
            if (b >= 'A' && b <= 'Z') b = (char)(b - 'A' + 'a');
            if (a != b) break;
        }
        if (i == n) return 1;
    }
    return 0;
}

static void filter_update(Filter *f, int total, LabelOf label) {
    int i;
    if (f->idx && strcmp(f->search, f->last) == 0) return;
    snprintf(f->last, sizeof f->last, "%s", f->search);
    if (!f->idx) f->idx = malloc(sizeof(int) * (size_t)(total > 0 ? total : 1));
    if (!f->idx) return;
    f->count = 0;
    for (i = 0; i < total; ++i)
        if (contains_nocase(label(i), f->search)) f->idx[f->count++] = i;
    f->state.selected = 0;
    f->state.scroll = 0;
}

static int filter_selected(const Filter *f) {
    if (!f->idx || f->count == 0) return -1;
    return f->idx[f->state.selected >= 0 && f->state.selected < f->count ? f->state.selected : 0];
}

/* ==============================================================================================
 * Données lues dans la ROM
 * ============================================================================================== */
typedef struct WarpPoint { char name[40]; uint32_t map; float pos[4]; } WarpPoint;
typedef struct MapEntry { char id[16]; char label[80]; uint32_t crc; int point, missing; } MapEntry;
typedef struct Entry { uint32_t id; char label[72]; } Entry; /* objet ou Yo-kai */

static WarpPoint points[MAX_POINTS];
static int point_count;
static MapEntry maps[MAX_MAPS];
static int map_count;
static Entry *items, *yokai;
static int item_count, yokai_count;

/* --- points du voyage rapide ------------------------------------------------------------------ */
static void on_warp_row(const CfgRow *r, void *user) {
    WarpPoint *w;
    const char *s;
    int i;
    if (r->key != *(const uint32_t *)user || r->count < 7 || point_count >= MAX_POINTS) return;
    w = &points[point_count++];
    s = r->str[0] ? r->str[0] : "?";
    if (strncmp(s, "warp_", 5) == 0) s += 5;
    snprintf(w->name, sizeof w->name, "%s", s);
    w->map = r->val[1];
    for (i = 0; i < 4; ++i) w->pos[i] = as_float(r, 3 + i);
}

static void load_points(void) {
    /* la ROM a aussi un ancien warp_config.cfg.bin, plus court : on prend le plus récent */
    uint32_t key = api->crc32("WARP_INFO");
    cfg_file("data/res/map/warp_config_0.01b.cfg.bin", on_warp_row, &key);
    if (point_count == 0) cfg_file("data/res/map/warp_config.cfg.bin", on_warp_row, &key);
    api->log("%d points du voyage rapide", point_count);
}

/* --- cartes ------------------------------------------------------------------------------------ */
static void on_map_file(const char *path, void *user) {
    const char *id = path + 9; /* après "data/map/" */
    const char *end = strchr(id, '/');
    size_t len;
    int i;
    (void)user;
    if (!end || map_count >= MAX_MAPS) return;
    len = (size_t)(end - id);
    if (len < 5 || len >= sizeof maps[0].id) return;
    if (id[0] < 'a' || id[0] > 'z' || id[1] < '0' || id[1] > '9') return; /* « sky », « common »... */
    for (i = map_count - 1; i >= 0; --i)
        if (strlen(maps[i].id) == len && strncmp(maps[i].id, id, len) == 0) return;
    memcpy(maps[map_count].id, id, len);
    maps[map_count].id[len] = 0;
    maps[map_count].crc = api->crc32(maps[map_count].id);
    maps[map_count].point = -1;
    ++map_count;
}

static void on_map_text(const CfgRow *r, void *user) {
    int i;
    (void)user;
    if (r->count < 3 || r->type[0] != 1 || !r->str[2] || !r->str[2][0]) return;
    for (i = 0; i < map_count; ++i)
        if (maps[i].crc == r->val[0] && !maps[i].label[0]) {
            char name[60], id[sizeof maps[i].id];
            size_t o;
            copy_text(name, sizeof name, r->str[2]);
            memcpy(id, maps[i].id, sizeof id);
            id[sizeof id - 1] = 0;
            o = strlen(name);
            memcpy(maps[i].label, name, o);
            maps[i].label[o] = ' ', maps[i].label[o + 1] = '(';
            memcpy(maps[i].label + o + 2, id, strlen(id));
            maps[i].label[o + 2 + strlen(id)] = ')';
            maps[i].label[o + 3 + strlen(id)] = 0;
        }
}

static int compare_maps(const void *a, const void *b) {
    const MapEntry *x = a, *y = b;
    if (!!x->label[0] != !!y->label[0]) return x->label[0] ? -1 : 1; /* cartes nommées d'abord */
    return x->label[0] ? strcmp(x->label, y->label) : strcmp(x->id, y->id);
}

static void load_maps(void) {
    int i, k;
    api->rom_list("data/map/", on_map_file, NULL);
    cfg_file("data/res/text/system_text_fr.cfg.bin", on_map_text, NULL);
    qsort(maps, (size_t)map_count, sizeof maps[0], compare_maps);
    for (i = 0; i < map_count; ++i) {
        if (!maps[i].label[0]) memcpy(maps[i].label, maps[i].id, sizeof maps[i].id < sizeof maps[i].label ? sizeof maps[i].id : sizeof maps[i].label - 1);
        for (k = 0; k < point_count; ++k)
            if (points[k].map == maps[i].crc) {
                maps[i].point = k;
                break;
            }
    }
    api->log("%d cartes", map_count);
}

/* --- objets ------------------------------------------------------------------------------------ */
static NounTable item_text, chara_text;

static int is_item_kind(uint32_t key) {
    switch (key) {
    case 0x59b0d543u: /* ITEM_CONSUME */
    case 0x7b97ba9eu: /* ITEM_EQUIPMENT */
    case 0xe2dc2279u: /* ITEM_CREATURE */
    case 0x620e42fdu: /* ITEM_IMPORTANT */
    case 0x403a89a3u: /* ITEM_SOUL */
    case 0xbb88e551u:
    case 0x47b93da7u:
    case 0x6e10992au: return 1;
    default: return 0;
    }
}

static void on_item_row(const CfgRow *r, void *user) {
    const char *name;
    int i;
    (void)user;
    if (!is_item_kind(r->key) || r->count < 2 || item_count >= MAX_ITEMS) return;
    name = noun_of(&item_text, r->val[1]);
    if (!name) return;
    for (i = 0; i < item_count; ++i)
        if (items[i].id == r->val[0]) return;
    items[item_count].id = r->val[0];
    snprintf(items[item_count].label, sizeof items[0].label, "%s", name);
    ++item_count;
}

static int compare_entries(const void *a, const void *b) {
    return strcmp(((const Entry *)a)->label, ((const Entry *)b)->label);
}

static void load_items(void) {
    char path[160];
    items = calloc(MAX_ITEMS, sizeof *items);
    if (!items) return;
    nouns_load(&item_text, "data/res/text/item_text_fr.cfg.bin");
    if (find_file("data/res/item/item_config_", path)) cfg_file(path, on_item_row, NULL);
    qsort(items, (size_t)item_count, sizeof items[0], compare_entries);
    api->log("%d objets", item_count);
}

/* --- Yo-kai ------------------------------------------------------------------------------------ */
typedef struct BaseName { uint32_t base, name; } BaseName;
static BaseName *bases;
static int base_count;

static void on_base_row(const CfgRow *r, void *user) {
    (void)user;
    if (r->key != CHARA_BASE_YOKAI_INFO || r->count < 5 || base_count >= MAX_YOKAI) return;
    bases[base_count].base = r->val[0];
    bases[base_count].name = r->val[4];
    ++base_count;
}

static void on_param_row(const CfgRow *r, void *user) {
    int i;
    (void)user;
    if (r->key != CHARA_PARAM_INFO || r->count < 2 || yokai_count >= MAX_YOKAI) return;
    for (i = 0; i < base_count; ++i)
        if (bases[i].base == r->val[1]) {
            const char *name = noun_of(&chara_text, bases[i].name);
            if (!name) return;
            yokai[yokai_count].id = r->val[0];
            snprintf(yokai[yokai_count].label, sizeof yokai[0].label, "%s (%08x)", name, r->val[0]);
            ++yokai_count;
            return;
        }
}

static void load_yokai(void) {
    char path[160];
    yokai = calloc(MAX_YOKAI, sizeof *yokai);
    bases = calloc(MAX_YOKAI, sizeof *bases);
    if (!yokai || !bases) return;
    nouns_load(&chara_text, "data/res/text/chara_text_fr.cfg.bin");
    if (find_file("data/res/character/chara_base_", path)) cfg_file(path, on_base_row, NULL);
    if (find_file("data/res/character/chara_param_", path)) cfg_file(path, on_param_row, NULL);
    qsort(yokai, (size_t)yokai_count, sizeof yokai[0], compare_entries);
    free(bases);
    bases = NULL;
    api->log("%d Yo-kai", yokai_count);
}

/* ==============================================================================================
 * Copie des valeurs du jeu (thread du jeu, minuteur)
 * ============================================================================================== */
static volatile uint32_t want_flag, want_item, want_yokai; /* choisis dans l'interface */
static volatile int have_pos;
static volatile float pos[3];
static volatile uint32_t money, flag_bit, flag_byte, item_owned, party_n, yokai_in_party;
static Yw3PartyMember team[6]; /* api->party_get, relu par refresh */
static int team_ok[6];
static float saved_pos[3];
static uint32_t saved_map;
static int checked; /* cartes inaccessibles déjà repérées */

static void refresh(void *user) {
    float p[3];
    (void)user;
    if (!api->map_id()) { /* pas de partie en cours : rien à lire */
        have_pos = 0;
        return;
    }
    have_pos = api->player_pos(p);
    if (have_pos) {
        pos[0] = p[0];
        pos[1] = p[1];
        pos[2] = p[2];
    }
    money = api->money_get();
    flag_bit = want_flag ? api->flag_get(want_flag) : 0;
    flag_byte = want_flag ? api->flag_byte_get(want_flag) : 0;
    item_owned = want_item ? api->item_count(want_item) : 0;
    party_n = api->party_count();
    yokai_in_party = want_yokai ? (uint32_t)api->party_has(want_yokai) : 0;
    {
        int i;
        for (i = 0; i < 6; ++i) team_ok[i] = api->party_get(i, &team[i]);
    }
}

/* Une fois la partie chargée : quelles cartes le jeu ne connaît pas (api->warp les refuserait). */
static void check_maps(void *user) {
    int i, missing = 0;
    (void)user;
    for (i = 0; i < map_count; ++i)
        if (!api->game_call(YW3_MAP_NAME_PTR, maps[i].crc, 0, 0, 0)) {
            maps[i].missing = 1;
            ++missing;
        }
    api->log("%d cartes sur %d sans configuration dans le jeu (inaccessibles)", missing, map_count);
}

static void on_map_changed(void *user) {
    (void)user;
    if (!checked) {
        checked = 1;
        api->run_on_game(check_maps, NULL);
    }
}

/* ==============================================================================================
 * Caméra du terrain
 *
 * Le jeu a plusieurs classes de caméra (ywCCamera_Rpg, ywCCamera_Tps, caméras d'événement...), qui
 * partagent les méthodes de leur classe de base. Le mod détourne ces méthodes communes et celles
 * des deux caméras de terrain : r0 = l'objet caméra, son premier mot = sa table virtuelle, donc
 * sa classe. Chaque nouvelle (méthode, classe) vue est écrite dans le journal.
 * On garde la dernière caméra de terrain vue (Rpg ou Tps).
 *
 * Champs de ywCCamera_Rpg relevés dans son initialisation (f_007118dc), statut [lu] :
 *   +1760 angle vertical (35°), +1764 distance (160), +1784 / +1788 limites de rotation (±45°),
 *   +1796 angle vertical (copie), +1804 vitesse de rotation (L / R), +2052 champ de vision (60°).
 * ywCCamera_Tps (la caméra du terrain) dérive de Rpg : mêmes champs.
 * ============================================================================================== */
#define CAM_VT_RPG 0x008e17ecu /* table virtuelle de ywCCamera_Rpg (après son typeinfo) */
#define CAM_VT_TPS 0x008e18e8u /* ywCCamera_Tps : caméra du terrain ; dérive de Rpg (son initialisation
                                * appelle celle de Rpg), donc mêmes champs de base */
#define IS_FIELD_CAM(vt) ((vt) == CAM_VT_RPG || (vt) == CAM_VT_TPS)

/* outils de disposition, définis plus bas avec l'interface */
static Yw3Rect next_row(Yw3Rect *body, const Yw3Metrics *m);
static int row_button(Yw3Rect *row, const char *name, const char *label, const Yw3Metrics *m);

static volatile uint32_t cam_ptr, cam_vtable;
static char cam_class[48]; /* nom de la classe, lu dans son typeinfo */

/* nom de classe C++ d'une table virtuelle : vt - 4 = typeinfo, typeinfo + 4 = nom (« 16lfwCCamera_Orbit ») */
static void cam_class_name(uint32_t vt, char *out, size_t size) {
    const uint32_t name = yw3_read32(api, yw3_read32(api, vt - 4) + 4);
    char buf[48] = "";
    const char *s = buf;
    if (name) api->mem_read(name, buf, sizeof buf - 1);
    buf[sizeof buf - 1] = 0;
    if (s[0] == 'N') ++s;                   /* N2yw5World13ywCCamera_RpgE : dernier nom */
    while (*s >= '0' && *s <= '9') {
        int len = 0;
        while (*s >= '0' && *s <= '9') len = len * 10 + (*s++ - '0');
        if (s[len] == 0 || s[len] == 'E') break;
        s += len;
    }
    snprintf(out, size, "%s", s);
    if (out[0] && out[strlen(out) - 1] == 'E' && buf[0] == 'N') out[strlen(out) - 1] = 0;
}
static int cam_free_yaw, cam_set_pitch, cam_set_dist, cam_set_fov;

/* Un réglage coché remplace des champs de la caméra ; décoché, il remet les valeurs du jeu notées
 * au moment où on l'a coché. */
typedef struct CamOverride {
    const int *on;
    uint32_t off[2];
    int count;
    int applied;   /* les valeurs du jeu sont sauvées dans saved */
    float saved[2];
} CamOverride;
static CamOverride cam_over[] = {
    {&cam_free_yaw, {1784, 1788}, 2, 0, {0, 0}},
    {&cam_set_pitch, {1760, 1796}, 2, 0, {0, 0}},
    {&cam_set_dist, {1764, 0}, 1, 0, {0, 0}},
    {&cam_set_fov, {2052, 0}, 1, 0, {0, 0}},
};
#define CAM_OVER_COUNT ((int)(sizeof cam_over / sizeof cam_over[0]))
static float cam_pitch = 0.61f, cam_dist = 160.0f, cam_fov = 60.0f;

/* --- détours : une fonction par méthode surveillée --- */
/* Pas les petites méthodes qui ne font que lever / baisser un bit (0x002742f4, 0x0027430c,
 * 0x0027500c) ni 0x00274384 (renvoie ailleurs) : les détourner a fait planter le jeu. */
#define CAM_HOOK_COUNT 10
static const uint32_t cam_hook_addr[CAM_HOOK_COUNT] = {
    0x00274df8u, 0x002743bcu, 0x00274f10u,              /* base (lfwCCamera) */
    0x007118dcu, 0x0070f610u, 0x00711d7cu, 0x0070f924u, /* ywCCamera_Rpg */
    0x007147acu, 0x007153b0u, 0x00713734u,              /* ywCCamera_Tps */
};
static RecompFn cam_original[CAM_HOOK_COUNT];

static void cam_observe(int k, uint32_t obj) {
    const uint32_t vt = yw3_read32(api, obj);
    (void)k;
    /* caméra active = la dernière vue ; une caméra de terrain (Rpg / Tps) encore en vie reste prioritaire
     * sur les caméras de menu ou d'événement qui passent */
    if (cam_ptr && obj != cam_ptr && IS_FIELD_CAM(cam_vtable) && !IS_FIELD_CAM(vt) &&
        yw3_read32(api, cam_ptr) == cam_vtable)
        return;
    if (obj != cam_ptr || vt != cam_vtable) {
        static uint32_t logged[32];
        static int logged_count;
        int j;
        cam_vtable = vt;
        cam_ptr = obj;
        cam_class_name(vt, cam_class, sizeof cam_class);
        for (j = 0; j < logged_count && logged[j] != obj; ++j) {}
        if (j == logged_count && logged_count < 32) { /* une ligne par objet, pas à chaque bascule */
            logged[logged_count++] = obj;
            api->log("camera active : 0x%08x (%s)", obj, cam_class);
        }
    }
}

#define CAM_DETOUR(k)                                                                                               \
    static void cam_detour_##k(Ctx *ctx) {                                                                         \
        cam_observe(k, ctx->r[0]);                                                                                 \
        cam_original[k](ctx);                                                                                      \
    }
CAM_DETOUR(0) CAM_DETOUR(1) CAM_DETOUR(2) CAM_DETOUR(3) CAM_DETOUR(4)
CAM_DETOUR(5) CAM_DETOUR(6) CAM_DETOUR(7) CAM_DETOUR(8) CAM_DETOUR(9)
static const RecompFn cam_detour[CAM_HOOK_COUNT] = {
    cam_detour_0, cam_detour_1, cam_detour_2, cam_detour_3, cam_detour_4,
    cam_detour_5, cam_detour_6, cam_detour_7, cam_detour_8, cam_detour_9,
};

static void cam_install(void) {
    int k, ok = 0;
    for (k = 0; k < CAM_HOOK_COUNT; ++k) ok += api->hook(cam_hook_addr[k], cam_detour[k], &cam_original[k]) != 0;
    api->log("camera : %d detours sur %d poses", ok, CAM_HOOK_COUNT);
}

static float cam_get(uint32_t off) {
    float f = 0;
    api->mem_read(cam_ptr + off, &f, 4);
    return f;
}
static void cam_put(uint32_t off, float f) { api->mem_write(cam_ptr + off, &f, 4); }

static void camera_tick(void *user) {
    int i;
    (void)user;
    if (!cam_ptr || !api->map_id()) return;
    if (yw3_read32(api, cam_ptr) != cam_vtable) { /* caméra détruite (changement de carte) */
        cam_ptr = 0;
        for (i = 0; i < CAM_OVER_COUNT; ++i) cam_over[i].applied = 0; /* rien à remettre sur la nouvelle */
        return;
    }
    if (IS_FIELD_CAM(cam_vtable)) {
        for (i = 0; i < CAM_OVER_COUNT; ++i) {
            CamOverride *o = &cam_over[i];
            int k;
            if (*o->on && !o->applied) { /* vient d'être coché : on note les valeurs du jeu */
                for (k = 0; k < o->count; ++k) o->saved[k] = cam_get(o->off[k]);
                o->applied = 1;
            } else if (!*o->on && o->applied) { /* vient d'être décoché : on les remet */
                for (k = 0; k < o->count; ++k) cam_put(o->off[k], o->saved[k]);
                o->applied = 0;
            }
        }
        if (cam_free_yaw) { /* plus de limite : L / R (ou le stick C) tournent à 360° */
            cam_put(1784, -100000.0f);
            cam_put(1788, 100000.0f);
        }
        if (cam_set_pitch) {
            cam_put(1760, cam_pitch);
            cam_put(1796, cam_pitch);
        }
        if (cam_set_dist) cam_put(1764, cam_dist);
        if (cam_set_fov) cam_put(2052, cam_fov);
    }
}

static void tab_camera(Yw3Rect body, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    char text[96];
    Yw3Rect row, half;

    if (!cam_ptr) {
        g->paragraph(body, "Camera du terrain pas encore trouvee : marche un peu sur une carte. Le journal liste "
                           "les cameras vues (lignes « camera : ... »).", YW3_TEXT_DIM);
        return;
    }
    if (IS_FIELD_CAM(cam_vtable)) {
        row = next_row(&body, m);
        g->toggle("cam_libre", g->cut_left(&row, row.w * 0.5f, m->pad), "Rotation 360 (L / R)", &cam_free_yaw);
        g->toggle("cam_fov_on", g->cut_left(&row, row.w * 0.5f, m->pad), "Champ de vision", &cam_set_fov);
        g->slider("cam_fov", row, &cam_fov, 20.0f, 120.0f, 1.0f);
        row = next_row(&body, m);
        half = g->cut_left(&row, row.w * 0.5f, m->pad);
        g->toggle("cam_pitch_on", g->cut_left(&half, half.w * 0.45f, m->pad), "Angle vertical", &cam_set_pitch);
        g->slider("cam_pitch", half, &cam_pitch, -0.2f, 1.55f, 0.0f);
        g->toggle("cam_dist_on", g->cut_left(&row, row.w * 0.45f, m->pad), "Distance", &cam_set_dist);
        g->slider("cam_dist", row, &cam_dist, 20.0f, 600.0f, 5.0f);
    } else {
        row = next_row(&body, m);
        snprintf(text, sizeof text, "Camera %.40s : pas une camera du terrain, aucun reglage", cam_class);
        g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_ACCENT, 0);
    }
}

/* ==============================================================================================
 * Interface
 * ============================================================================================== */
static int window_open, tab, warp_tab;
static Filter map_filter, item_filter, yokai_filter;
static Yw3ListState point_state, spawn_state;
static char flag_input[48], flag_last[48] = "\1";
static Filter flag_filter;
static char flag_labels[YW3_FLAG_TABLE_COUNT][72];

static const char *map_text(int i) { return maps[i].label; }
static const char *flag_text(int i) { return flag_labels[i]; }

static const char *flag_label(int index, void *user) {
    (void)user;
    return flag_labels[flag_filter.idx[index]];
}

static void make_flag_labels(void) {
    int i;
    for (i = 0; i < YW3_FLAG_TABLE_COUNT; ++i) {
        const Yw3FlagInfo *f = &yw3_flag_table[i];
        snprintf(flag_labels[i], sizeof flag_labels[i], "%s  0x%08x  (%s)", f->name ? f->name : "?", f->id,
                 f->byte ? "octet" : "bit");
    }
}
static const char *item_text_of(int i) { return items[i].label; }
static const char *yokai_text(int i) { return yokai[i].label; }

static const char *spawn_label(int index, void *user) {
    static char label[120];
    const Yw3SpawnInfo *s = &yw3_spawn_table[index];
    (void)user;
    snprintf(label, sizeof label, "%s  (%.0f, %.0f, %.0f)", s->name, s->x, s->y, s->z);
    return label;
}

static const char *point_label(int index, void *user) {
    static char label[96];
    const char *map = api->map_name(points[index].map);
    (void)user;
    snprintf(label, sizeof label, "%s  (%s)", points[index].name, map ? map : "?");
    return label;
}

static const char *map_label(int index, void *user) {
    static char label[100];
    const MapEntry *m = &maps[map_filter.idx[index]];
    (void)user;
    snprintf(label, sizeof label, "%s%s", m->label, m->missing ? "  (inaccessible)" : m->point >= 0 ? "  *" : "");
    return label;
}

static const char *item_label(int index, void *user) {
    (void)user;
    return items[item_filter.idx[index]].label;
}

static const char *yokai_label(int index, void *user) {
    (void)user;
    return yokai[yokai_filter.idx[index]].label;
}

static void warp_sent(int ok, const char *what) {
    char text[120];
    snprintf(text, sizeof text, ok ? "Teleportation : %s" : "Refusee, voir le journal : %s", what);
    api->notify(text, 0);
    if (ok) window_open = 0;
}

/* une rangée de boutons : renvoie 1 si celui-ci est cliqué */
static int row_button(Yw3Rect *row, const char *name, const char *label, const Yw3Metrics *m) {
    (void)m;
    return api->gui->button(name, api->gui->cut_left(row, api->gui->button_width(label), m->pad), label, 0);
}

static Yw3Rect next_row(Yw3Rect *body, const Yw3Metrics *m) {
    return api->gui->cut_top(body, m->button_h, m->pad);
}

static void tab_warp(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    static const char *const names[] = {"Miroirs", "Toutes les cartes", "Points d'arrivee"};
    const Yw3Gui *g = api->gui;
    g->tabs("warp_onglets", next_row(&body, m), names, 3, &warp_tab);
    if (warp_tab == 2) { /* points des scripts (yw3_spawns.h) */
        if (row_button(&footer, "aller3", "Teleporter", m) || g->hotkey(YW3_KEY_RETURN)) {
            const Yw3SpawnInfo *s = &yw3_spawn_table[spawn_state.selected < YW3_SPAWN_TABLE_COUNT ? spawn_state.selected : 0];
            warp_sent(api->warp_to(s->map, s->x, s->y, s->z, s->angle), s->name);
        }
        g->list("arrivees", body, YW3_SPAWN_TABLE_COUNT, &spawn_state, spawn_label, NULL);
        return;
    }
    if (warp_tab == 0) {
        if (point_count == 0) {
            g->paragraph(body, "Aucun point lu dans la ROM (voir le journal).", YW3_ACCENT);
            return;
        }
        if (row_button(&footer, "aller", "Teleporter", m) || g->hotkey(YW3_KEY_RETURN)) {
            const WarpPoint *w = &points[point_state.selected < point_count ? point_state.selected : 0];
            api->store_set("dernier_point", w->name);
            warp_sent(api->warp_to(w->map, w->pos[0], w->pos[1], w->pos[2], w->pos[3]), w->name);
        }
        g->list("points", body, point_count, &point_state, point_label, NULL);
        return;
    }
    g->text_field("recherche_carte", next_row(&body, m), map_filter.search, sizeof map_filter.search,
                  "rechercher (nom ou t101g00)");
    filter_update(&map_filter, map_count, map_text);
    if (map_filter.count > 0 && (row_button(&footer, "aller2", "Teleporter", m) || g->hotkey(YW3_KEY_RETURN))) {
        const MapEntry *e = &maps[filter_selected(&map_filter)];
        if (e->missing) api->notify("Carte inaccessible : le jeu n'a pas de configuration pour elle", 0);
        else warp_sent(api->warp(e->crc), e->label);
    }
    g->text(footer.x + m->pad, footer.y + (m->button_h - m->line) * 0.5f, "* = point du voyage rapide", YW3_ACCENT, 0);
    g->list("cartes", body, map_filter.count, &map_filter.state, map_label, NULL);
}

static void tab_player(Yw3Rect body, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    const uint32_t map = api->map_id();
    const char *map_name = api->map_name(map);
    char text[96];
    float y = body.y;
    Yw3Rect row;

    g->field(body.x, &y, "Carte", map ? (map_name ? map_name : "?") : "aucune (pas de partie en cours)");
    if (have_pos) snprintf(text, sizeof text, "%.2f  %.2f  %.2f", pos[0], pos[1], pos[2]);
    else snprintf(text, sizeof text, "inconnue");
    g->field(body.x, &y, "Position", text);
    snprintf(text, sizeof text, "%u", money);
    g->field(body.x, &y, "Argent", text);
    if (saved_map) {
        const char *n = api->map_name(saved_map);
        snprintf(text, sizeof text, "%s : %.2f  %.2f  %.2f", n ? n : "?", saved_pos[0], saved_pos[1], saved_pos[2]);
        g->field(body.x, &y, "Memorisee", text);
    }
    body.h -= y - body.y;
    body.y = y + m->pad;

    row = next_row(&body, m);
    if (row_button(&row, "memo", "Memoriser la position", m) && have_pos && map) {
        saved_map = map;
        saved_pos[0] = pos[0];
        saved_pos[1] = pos[1];
        saved_pos[2] = pos[2];
        snprintf(text, sizeof text, "%u %f %f %f", saved_map, saved_pos[0], saved_pos[1], saved_pos[2]);
        api->store_set("position", text);
    }
    if (saved_map && row_button(&row, "retour", "Y revenir", m))
        warp_sent(api->warp_to(saved_map, saved_pos[0], saved_pos[1], saved_pos[2], 0), "position memorisee");

    row = next_row(&body, m);
    if (row_button(&row, "m1", "+1 000", m)) api->money_add(1000);
    if (row_button(&row, "m2", "+100 000", m)) api->money_add(100000);
    if (row_button(&row, "m3", "-1 000", m)) api->money_add(-1000);
}

static void tab_flags(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    char text[64];
    Yw3Rect info, row;
    int sel;

    /* la recherche filtre la liste ; un identifiant hexadécimal ou un nom absent de la liste marche aussi */
    g->text_field("drapeau", next_row(&body, m), flag_input, sizeof flag_input,
                  "rechercher, ou identifiant (0x1234abcd), ou nom du drapeau");
    copy_text(flag_filter.search, sizeof flag_filter.search, flag_input);
    filter_update(&flag_filter, YW3_FLAG_TABLE_COUNT, flag_text);
    sel = filter_selected(&flag_filter);
    if (strcmp(flag_input, flag_last) != 0 || sel >= 0) {
        snprintf(flag_last, sizeof flag_last, "%s", flag_input);
        if (sel >= 0) {
            want_flag = yw3_flag_table[sel].id;
        } else {
            char *end = NULL;
            const char *s = flag_input;
            unsigned long v;
            if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
            v = strtoul(s, &end, 16);
            if (!flag_input[0]) want_flag = 0;
            else if (end && *end == 0 && s[0]) want_flag = (uint32_t)v; /* nombre hexadécimal */
            else want_flag = api->crc32(flag_input);                    /* sinon : CRC32 du nom */
        }
    }

    /* valeurs et boutons en bas, liste au milieu */
    info = g->cut_bottom(&body, m->line * 2 + m->pad, m->pad);
    if (want_flag) {
        snprintf(text, sizeof text, "0x%08x : bit = %u, octet = %u", want_flag, flag_bit, flag_byte);
        g->text(info.x, info.y, text, YW3_ACCENT, 0);
        if (sel >= 0) g->text_scaled(info.x, info.y + m->line + m->pad * 0.5f, yw3_flag_table[sel].info, YW3_TEXT_DIM, 0, 0.8f);
        row = footer;
        if (row_button(&row, "b1", "Bit a 1", m)) api->flag_set(want_flag, 1);
        if (row_button(&row, "b0", "Bit a 0", m)) api->flag_set(want_flag, 0);
        if (row_button(&row, "o+", "Octet +1", m)) api->flag_byte_set(want_flag, (flag_byte + 1) & 0xff);
        if (row_button(&row, "o-", "Octet -1", m)) api->flag_byte_set(want_flag, (flag_byte - 1) & 0xff);
    }
    g->list("drapeaux", body, flag_filter.count, &flag_filter.state, flag_label, NULL);
}

static void tab_items(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    char text[48];
    int sel;
    g->text_field("recherche_objet", next_row(&body, m), item_filter.search, sizeof item_filter.search,
                  "rechercher un objet");
    filter_update(&item_filter, item_count, item_text_of);
    sel = filter_selected(&item_filter);
    want_item = sel >= 0 ? items[sel].id : 0;
    if (sel >= 0) {
        if (row_button(&footer, "d1", "Donner 1", m)) api->item_give(items[sel].id, 1);
        if (row_button(&footer, "d10", "Donner 10", m)) api->item_give(items[sel].id, 10);
        if (row_button(&footer, "r1", "Retirer 1", m)) api->item_remove(items[sel].id, 1);
        snprintf(text, sizeof text, "possedes : %u", item_owned);
        g->text(footer.x + m->pad, footer.y + (m->button_h - m->line) * 0.5f, text, YW3_ACCENT, 0);
    }
    g->list("objets", body, item_filter.count, &item_filter.state, item_label, NULL);
}

/* Meilleur combat de la ROM contre ce Yo-kai : seul sur la carte en cours, puis avec d'autres sur
 * la carte en cours, puis seul ailleurs, puis n'importe lequel. -1 si aucun. */
static int battle_for(uint32_t id, int *total) {
    const uint32_t here = api->map_id();
    int best = -1, best_score = -1, i, k;
    *total = 0;
    for (i = 0; i < YW3_BATTLE_TABLE_COUNT; ++i) {
        const Yw3BattleInfo *b = &yw3_battle_table[i];
        int score;
        for (k = 0; k < b->count && b->yokai[k] != id; ++k) {}
        if (k == b->count) continue;
        ++*total;
        score = (b->count == 1 ? 2 : 0) + (b->map == here || b->map == 0 ? 4 : 0);
        if (score > best_score) {
            best_score = score;
            best = i;
        }
    }
    return best;
}

static float yokai_level = 10.0f;
static volatile uint32_t give_id;
static volatile int give_level;

/* Le jeu met le Yo-kai dans l'équipe s'il y a une place, sinon dans la boîte : le dire à l'écran. */
static void yokai_give_now(void *user) { /* thread du jeu */
    const uint32_t before = api->party_count();
    char text[96];
    (void)user;
    if (!api->yokai_give(give_id, (uint32_t)give_level)) {
        api->notify("Yo-kai refuse par le jeu : voir le journal", 0);
        return;
    }
    snprintf(text, sizeof text, "Yo-kai donne (niv. %d) : %s", give_level,
             api->party_count() > before ? "dans l'equipe" : "equipe pleine, il est dans la boite");
    api->notify(text, 5000);
    refresh(NULL);
}

static void yokai_give_ask(uint32_t id, int level) {
    if (!api->map_id()) { /* écran titre : le jeu n'a pas de joueur à qui le donner */
        api->notify("Rien donne : charge d'abord ta partie", 5000);
        return;
    }
    give_id = id;
    give_level = level;
    api->run_on_game(yokai_give_now, NULL);
}

static void tab_yokai(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    char text[96];
    Yw3Rect row;
    int sel, battle = -1, battles = 0;
    g->text_field("recherche_yokai", next_row(&body, m), yokai_filter.search, sizeof yokai_filter.search,
                  "rechercher un Yo-kai");
    filter_update(&yokai_filter, yokai_count, yokai_text);
    sel = filter_selected(&yokai_filter);
    want_yokai = sel >= 0 ? yokai[sel].id : 0;
    if (sel >= 0) battle = battle_for(yokai[sel].id, &battles);

    /* niveau à donner, puis les deux actions */
    row = next_row(&body, m);
    snprintf(text, sizeof text, "Niveau %d", (int)yokai_level);
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_WHITE, 0);
    g->cut_left(&row, m->char_w * 10, m->pad);
    g->slider("yokai_niveau", row, &yokai_level, 1.0f, 99.0f, 1.0f);

    row = footer;
    if (sel >= 0) {
        if (row_button(&row, "donner", "Donner", m)) {
            yokai_give_ask(yokai[sel].id, (int)yokai_level);
        }
        if (battle >= 0 && row_button(&row, "combattre", "Combattre", m)) {
            const Yw3BattleInfo *b = &yw3_battle_table[battle];
            api->battle_start(b->battle, b->map);
            window_open = 0;
        }
    }
    if (sel >= 0 && battle >= 0) {
        const Yw3BattleInfo *b = &yw3_battle_table[battle];
        const char *map = b->map ? api->map_name(b->map) : NULL;
        snprintf(text, sizeof text, "equipe %u%s ; %d combat(s), choisi : %d ennemi(s) niv. %d, %s", party_n,
                 yokai_in_party ? " (deja)" : "", battles, b->count, b->level[0],
                 b->map == 0 ? "commun" : map ? map : "?");
    } else {
        snprintf(text, sizeof text, "equipe : %u Yo-kai%s", party_n,
                 sel >= 0 ? (yokai_in_party ? " ; celui-ci : oui ; aucun combat" : " ; aucun combat dans la ROM") : "");
    }
    g->text_scaled(row.x + m->pad, row.y + (m->button_h - m->line * 0.8f) * 0.5f, text, YW3_ACCENT, 0, 0.8f);
    g->list("yokai", body, yokai_filter.count, &yokai_filter.state, yokai_label, NULL);
}

/* ---- Équipe, combat, déclencheurs (API version 10) ---- */
static volatile int team_op_slot = -1, team_op_level;
static volatile uint32_t team_op_exp;
static int trigger_id;
static int trigger_inside;
static volatile int fight_page; /* page de l'onglet Combat : 0 lancer, 1 combattants, 2 effets, 3 réglages */

static void team_apply(void *user) { /* thread du jeu */
    (void)user;
    if (team_op_slot < 0) return;
    if (team_op_level) api->party_set_level(team_op_slot, team_op_level);
    else api->party_set_exp(team_op_slot, team_op_exp);
    api->log("equipe : place %d -> %s %u", team_op_slot, team_op_level ? "niveau" : "exp",
             team_op_level ? (uint32_t)team_op_level : team_op_exp);
    team_op_slot = -1;
    refresh(NULL);
}

static void team_request(int slot, int level, uint32_t exp) {
    team_op_slot = slot;
    team_op_level = level;
    team_op_exp = exp;
    api->run_on_game(team_apply, NULL);
}

static const char *yokai_name(uint32_t id) {
    int i;
    for (i = 0; i < yokai_count; ++i)
        if (yokai[i].id == id) return yokai[i].label;
    return "?";
}

static void on_trigger(int id, int kind, void *user) {
    (void)user;
    trigger_inside = kind == YW3_TRIGGER_ENTER ? 1 : kind == YW3_TRIGGER_LEAVE ? 0 : trigger_inside;
    api->log("declencheur %d : %s", id,
             kind == YW3_TRIGGER_ENTER ? "entree" : kind == YW3_TRIGGER_LEAVE ? "sortie" : "touche Entree / A");
    if (kind == YW3_TRIGGER_TALK) api->notify("Declencheur : touche appuyee dans la zone", 0);
}

static void on_battle_start(void *user) {
    (void)user;
    if (fight_page == 0) fight_page = 1;
    api->log("combat : debut (combat 0x%08x)", api->event_value());
}
static void on_battle_end(void *user) {
    Yw3BattleState st;
    (void)user;
    if (fight_page == 1) fight_page = 0;
    api->battle_current(&st);
    api->log("combat : fin (combat 0x%08x, %s)", api->event_value(),
             st.result == YW3_BATTLE_WON ? "victoire" : st.result == YW3_BATTLE_LOST ? "defaite" : "fuite");
}

static void tab_team(Yw3Rect body, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    char text[128], name[16];
    Yw3BattleState bs;
    Yw3Rect row;
    int i;
    for (i = 0; i < 6; ++i) {
        row = next_row(&body, m);
        if (!team_ok[i]) {
            snprintf(text, sizeof text, "%d : (vide)", i);
            g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_TEXT_DIM, 0);
            continue;
        }
        snprintf(name, sizeof name, "moins%d", i);
        if (row_button(&row, name, "-1", m)) team_request(i, team[i].level > 1 ? team[i].level - 1 : 1, 0);
        snprintf(name, sizeof name, "plus%d", i);
        if (row_button(&row, name, "+1", m)) team_request(i, team[i].level < 99 ? team[i].level + 1 : 99, 0);
        snprintf(name, sizeof name, "exp%d", i);
        if (row_button(&row, name, "Exp +100", m)) team_request(i, 0, team[i].exp + 100);
        snprintf(text, sizeof text, "%d : %s niv. %d, exp %u", i, yokai_name(team[i].yokai), team[i].level, team[i].exp);
        g->text_scaled(row.x, row.y + (m->button_h - m->line * 0.8f) * 0.5f, text, YW3_WHITE, 0, 0.8f);
    }
    row = next_row(&body, m);
    api->battle_current(&bs);
    if (bs.active) snprintf(text, sizeof text, "Combat : en cours (combat 0x%08x)", bs.battle);
    else if (bs.result) snprintf(text, sizeof text, "Combat : aucun ; dernier 0x%08x, %s", bs.battle,
                                 bs.result == YW3_BATTLE_WON ? "victoire"
                                 : bs.result == YW3_BATTLE_LOST ? "defaite" : "fuite");
    else snprintf(text, sizeof text, "Combat : aucun");
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_ACCENT, 0);

    row = next_row(&body, m);
    if (row_button(&row, "declencheur", trigger_id ? "Retirer le declencheur" : "Declencheur ici (rayon 30)", m)) {
        if (trigger_id) {
            api->trigger_remove(trigger_id);
            trigger_id = 0;
            trigger_inside = 0;
        } else if (have_pos) {
            Yw3Trigger t;
            memset(&t, 0, sizeof t);
            t.map = api->map_id();
            t.x = pos[0];
            t.y = pos[1];
            t.z = pos[2];
            t.radius = 30.0f;
            t.key = YW3_KEY_RETURN;
            t.fn = on_trigger;
            trigger_id = api->trigger_add(&t);
            api->log("declencheur %d pose en (%.0f, %.0f, %.0f)", trigger_id, pos[0], pos[1], pos[2]);
        }
    }
    if (trigger_id) {
        snprintf(text, sizeof text, trigger_inside ? "dans la zone" : "hors de la zone");
        g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_ACCENT, 0);
    }
}

/* ==============================================================================================
 * Combat (API version 11) : combattants, attaques et coups
 *
 * Les rappels (thread du jeu) écrivent tout dans le journal du mod et gardent les dernières lignes
 * pour l'onglet. fighter_get se lit de partout.
 * ============================================================================================== */
#define FIGHT_LINES 4
static char fight_log[FIGHT_LINES][112];
static volatile int fight_log_next;
static Yw3ListState fight_list;
static float fight_team_mul = 1.0f, fight_enemy_mul = 1.0f, fight_heal_mul = 1.0f;
static float fight_effect = 32.0f, fight_strength = 20.0f, fight_turns = 15.0f;
static int fight_block, fight_block_soul, fight_undying, fight_taunt, fight_no_effect;
static int fight_part;                 /* partie de boss choisie (bouton « Partie ») */
static volatile int fight_taunt_index; /* combattant choisi dans la liste, visé si fight_taunt */
static uint32_t fight_undying_set[YW3_FIGHTER_ENEMY]; /* poignées rendues immortelles par l'interrupteur */

static const char *effect_name(int effect) {
    static const char *const stats[] = {"FOR", "DEF", "VIT", "ESP"};
    static char out[24];
    switch (effect) {
    case YW3_EFFECT_KO: return "K.-O.";
    case YW3_EFFECT_RESERVE: return "reserve";
    case YW3_EFFECT_GUARDING: return "garde";
    case YW3_EFFECT_FEAR: return "paresse / peur";
    case YW3_EFFECT_CONFUSED: return "confus";
    case YW3_EFFECT_MONEY_LOSS: return "perd de l'argent";
    case YW3_EFFECT_POISON: return "poison";
    case YW3_EFFECT_STUCK: return "immobilise";
    case YW3_EFFECT_REGEN: return "regeneration";
    default: break;
    }
    if ((effect >= 16 && effect < 28 && (effect & 7) < 4) || (effect >= 48 && (effect & 7) < 4)) {
        snprintf(out, sizeof out, "%s %s%s", stats[effect & 3], effect & 8 ? "-" : "+", effect >= 48 ? " (2)" : "");
        return out;
    }
    return "?";
}

static const char *element_name(int element) {
    static const char *const names[] = {"aucun", "feu", "eau", "foudre", "terre", "glace", "vent", "absorption",
                                        "physique", "soin"};
    return element >= 0 && element < 10 ? names[element] : "?";
}

/* nom sans identifiant ; "-" si aucun combattant */
static const char *fighter_name(int index, char out[48]) {
    Yw3Fighter f;
    char *cut;
    if (index < 0 || !api->fighter_get(index, &f)) return strcpy(out, "-");
    snprintf(out, 48, "%s", yokai_name(f.yokai));
    if (out[0] == '?') snprintf(out, 48, "?%08x", f.yokai);
    cut = strstr(out, " (");
    if (cut) *cut = 0;
    return out;
}

static void fight_line(const char *text) {
    const int n = fight_log_next;
    snprintf(fight_log[n % FIGHT_LINES], sizeof fight_log[0], "%s", text);
    fight_log_next = n + 1;
    api->log("combat : %s", text);
}

static void on_fight_action(Yw3Action *a, void *user) {
    char text[112], from[48], to[48];
    (void)user;
    if (a->attacker >= YW3_FIGHTER_ENEMY && (fight_block || (fight_block_soul && a->kind == 5))) a->cancel = 1;
    if (a->attacker >= YW3_FIGHTER_ENEMY && fight_taunt && fight_taunt_index < YW3_FIGHTER_ENEMY) {
        a->target = fight_taunt_index;
        a->target_part = 0;
    }
    snprintf(text, sizeof text, "%d %.20s attaque %d.%d %.20s (%08x, genre %d, cat. %d)%s", a->attacker,
             fighter_name(a->attacker, from), a->target, a->target_part, fighter_name(a->target, to), a->command, a->kind,
             a->category,
             a->cancel ? " BLOQUEE" : "");
    fight_line(text);
}

static void on_fight_hit(Yw3Hit *h, void *user) {
    char text[160], from[48], to[48];
    const uint64_t effects = h->effects;
    int k;
    const int damage = h->damage, heal = h->heal;
    (void)user;
    if (h->attacker >= YW3_FIGHTER_ENEMY) h->damage = (int)((float)damage * fight_enemy_mul);
    else if (h->attacker >= 0) h->damage = (int)((float)damage * fight_team_mul);
    h->heal = (int)((float)heal * fight_heal_mul);
    if (h->attacker >= YW3_FIGHTER_ENEMY && fight_no_effect) h->effects = 0;
    snprintf(text, sizeof text, "%d %.16s -> %d.%d %.16s : degats %d>%d soin %d>%d x%d%s%s%s%s%s%s%s", h->attacker,
             fighter_name(h->attacker, from), h->target, h->target_part, fighter_name(h->target, to), damage, h->damage,
             heal, h->heal, h->count, h->result & YW3_RESULT_CRITICAL ? " critique" : "",
             h->result & YW3_RESULT_GUARDED ? " garde" : "", h->result & YW3_RESULT_MISSED ? " rate" : "",
             h->result & YW3_RESULT_WEAK ? " faiblesse" : "", h->result & YW3_RESULT_RESIST ? " resistance" : "",
             h->result & YW3_RESULT_EFFECT ? " effet" : "", h->result & YW3_RESULT_EFFECT_FAILED ? " effet rate" : "");
    fight_line(text);
    for (k = 0; k < YW3_EFFECT_COUNT; ++k)
        if (effects >> k & 1) api->log("  effet porte par le coup : %d %s", k, effect_name(k));
}

static void fight_dump(int index) { /* thread du jeu : fighter_stat, categorie des attaques */
    Yw3Fighter f;
    Yw3Attack a;
    Yw3Effect e;
    int k;
    char name[48];
    if (!api->fighter_get(index, &f)) return;
    api->log("  %d %s (%08x) niv. %d, PV %d / %d (min %d), ame %d / %d, case %d%s%s%s", index, fighter_name(index, name),
             f.yokai, f.level, f.hp, f.hp_max, f.hp_min, f.soul, f.soul_max, f.tile, f.ko ? ", K.-O." : "",
             f.reserve ? ", reserve" : "", f.undying ? ", immortel" : "");
    api->log("    attaque %d (%d), esprit %d (%d), defense %d (%d), vitesse %d (%d), effets %08x%08x", f.attack,
             api->fighter_stat(index, YW3_FIGHTER_ATTACK), f.spirit, api->fighter_stat(index, YW3_FIGHTER_SPIRIT),
             f.defense, api->fighter_stat(index, YW3_FIGHTER_DEFENSE), f.speed,
             api->fighter_stat(index, YW3_FIGHTER_SPEED), (uint32_t)(f.effects >> 32), (uint32_t)f.effects);
    for (k = 0; k < 8; ++k)
        if (api->fighter_attack_get(index, k, &a))
            api->log("    attaque [%d] = %08x : puissance %.1f x%d, element %s, cout %d, categorie %d, genre %d", k,
                     a.command, a.power, a.hits, element_name(a.element), a.cost, a.category, a.kind);
    api->log("    faible : %s, resiste : %s, garde %d %%, tribu %d, partie %d / %d, phase %d / %d", element_name(f.weak),
             element_name(f.resist), f.guard, f.tribe, f.part, f.parts, f.phase, f.phases);
    for (k = 0; k < YW3_EFFECT_COUNT; ++k)
        if (api->fighter_effect_get(index, k, &e))
            api->log("    effet %d %s : force %d, reste %d / %d actions, intervalle %d, pose par %d", k, effect_name(k),
                     e.strength, e.turns, e.duration, e.interval, e.source);
    if (f.part == 0)
        for (k = 1; k < f.parts; ++k) {
            api->log("  -- partie %d", k);
            fight_dump(YW3_FIGHTER_PART(index, k));
        }
}

static void fight_dump_all(void *user) {
    int i;
    (void)user;
    api->log("releve du combat, valeurs avec bonus entre parentheses :");
    for (i = 0; i < YW3_FIGHTER_COUNT; ++i) fight_dump(i);
}

static void on_fighter_join(void *user) {
    char text[112], name[48];
    const int index = (int)api->event_value();
    (void)user;
    snprintf(text, sizeof text, "arrivee du combattant %d : %s", index, fighter_name(index, name));
    fight_line(text);
    fight_dump(index);
}

static void on_fighter_ko(void *user) {
    char text[112], name[48];
    const int index = (int)api->event_value();
    (void)user;
    snprintf(text, sizeof text, "K.-O. du combattant %d : %s", index, fighter_name(index, name));
    fight_line(text);
}

static void on_boss_phase(void *user) {
    char text[112], name[48];
    Yw3Fighter f;
    const int index = (int)api->event_value();
    (void)user;
    if (!api->fighter_get(index, &f)) return;
    snprintf(text, sizeof text, "phase %d / %d du boss %d : %s", f.phase, f.phases, index, fighter_name(index, name));
    fight_line(text);
}

/* puissance x2 des 8 attaques */
static void fight_power(void *user) {
    const int index = (int)(intptr_t)user;
    Yw3Attack a;
    int k;
    for (k = 0; k < 8; ++k)
        if (api->fighter_attack_get(index, k, &a)) {
            const float before = a.power;
            a.power *= 2.0f;
            if (api->fighter_attack_set(index, k, &a)) api->log("attaque [%d] : puissance %.1f > %.1f", k, before, a.power);
        }
}

/* « Equipe immortelle » : posé sur les combattants du joueur, retiré seulement là où le mod l'a posé */
static void fight_timer(void *user) {
    Yw3Fighter f;
    int i;
    (void)user;
    for (i = 0; i < YW3_FIGHTER_ENEMY; ++i) {
        if (!api->fighter_get(i, &f)) {
            fight_undying_set[i] = 0;
        } else if (fight_undying && !f.undying) {
            if (api->fighter_set(i, YW3_FIGHTER_UNDYING, 1)) fight_undying_set[i] = f.handle;
        } else if (!fight_undying && fight_undying_set[i]) {
            if (f.undying && fight_undying_set[i] == f.handle) api->fighter_set(i, YW3_FIGHTER_UNDYING, 0);
            fight_undying_set[i] = 0;
        }
    }
}

static const char *fight_label(int index, void *user) {
    static char label[128];
    char name[48];
    Yw3Fighter f;
    (void)user;
    if (!api->fighter_get(index, &f)) {
        snprintf(label, sizeof label, "%s %d : -", index < YW3_FIGHTER_ENEMY ? "equipe" : "adversaire", index);
        return label;
    }
    snprintf(label, sizeof label, "%d %.24s  niv. %d  PV %d/%d  ame %d/%d%s", index, fighter_name(index, name), f.level,
             f.hp, f.hp_max, f.soul, f.soul_max, f.ko ? "  K.-O." : f.reserve ? "  (reserve)" : "");
    return label;
}

static void slider_row(Yw3Rect r, const char *name, const char *label, float *value, float max, const Yw3Metrics *m) {
    char text[48];
    snprintf(text, sizeof text, "%s x%.1f", label, *value);
    api->gui->text_scaled(r.x, r.y + (m->button_h - m->line * 0.8f) * 0.5f, text, YW3_WHITE, 0, 0.8f);
    api->gui->cut_left(&r, r.w * 0.55f, m->pad);
    api->gui->slider(name, r, value, 0.0f, max, 0.5f);
}

/* --- « Lancer » : tous les combats de la ROM (yw3_battle_table) --- */
typedef struct BattleRow { char label[192]; } BattleRow;
static BattleRow *battle_rows; /* préparées à la première ouverture */
static int *battle_idx, battle_count, battle_here_only;
static uint32_t battle_map;    /* carte pour laquelle la liste est triée */
static char battle_search[32];
static Yw3ListState battle_state;

static void battle_rows_make(void) {
    int i, k;
    if (battle_rows) return;
    battle_rows = calloc(YW3_BATTLE_TABLE_COUNT, sizeof *battle_rows);
    battle_idx = malloc(sizeof(int) * YW3_BATTLE_TABLE_COUNT);
    if (!battle_rows || !battle_idx) {
        free(battle_rows);
        free(battle_idx);
        battle_rows = NULL;
        battle_idx = NULL;
        return;
    }
    for (i = 0; i < YW3_BATTLE_TABLE_COUNT; ++i) {
        const Yw3BattleInfo *b = &yw3_battle_table[i];
        char *out = battle_rows[i].label, name[48], level[20] = "", more[20] = "", *cut;
        const char *map = "sur place";
        snprintf(name, sizeof name, "%s", b->count ? yokai_name(b->yokai[0]) : "?");
        if (name[0] == '?') snprintf(name, sizeof name, "Combat %08x", b->battle);
        cut = strstr(name, " (");
        if (cut) *cut = 0;
        if (b->level[0]) snprintf(level, sizeof level, " niv. %d", b->level[0]);
        if (b->count > 1) snprintf(more, sizeof more, " +%d", b->count - 1);
        if (b->map) {
            map = "carte inconnue";
            for (k = 0; k < map_count; ++k)
                if (maps[k].crc == b->map) map = maps[k].label;
        }
        snprintf(out, sizeof battle_rows[0].label, "%s%s%s  -  %s", name, level, more, map);
    }
}

static void battle_filter(int changed) {
    const uint32_t here = api->map_id();
    int i;
    if (!changed && battle_map == here && battle_count) return;
    battle_map = here;
    battle_count = 0;
    battle_state.selected = 0;
    battle_state.scroll = 0;
    for (i = 0; i < YW3_BATTLE_TABLE_COUNT; ++i) {
        const uint32_t map = yw3_battle_table[i].map;
        if (battle_here_only && map && map != here) continue;
        if (contains_nocase(battle_rows[i].label, battle_search)) battle_idx[battle_count++] = i;
    }
}

static const char *battle_label(int index, void *user) {
    (void)user;
    return battle_rows[battle_idx[index]].label;
}

static void fight_launch(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    const Yw3Gui *g = api->gui;
    const Yw3BattleInfo *b = NULL;
    const char *why = NULL;
    Yw3Rect row = next_row(&body, m);
    char text[96];
    int changed;
    battle_rows_make();
    if (!battle_rows) return;
    changed = g->toggle("combat_ici", g->cut_right(&row, row.w * 0.4f, m->pad), "Sans teleportation", &battle_here_only);
    changed |= g->text_field("recherche_combat", row, battle_search, sizeof battle_search, "Yo-kai ou carte");
    battle_filter(changed);
    if (battle_state.selected >= 0 && battle_state.selected < battle_count)
        b = &yw3_battle_table[battle_idx[battle_state.selected]];

    if (!api->map_id()) why = "Charge d'abord ta partie";
    else if (api->battle_current(NULL)) why = "Un combat est deja en cours";
    else if (!b) why = "Aucun combat ne correspond";
    if (why) snprintf(text, sizeof text, "%s", why);
    else {
        if (row_button(&footer, "combat_lancer", "Lancer le combat", m)) {
            api->log("combat 0x%08x demande : %s", b->battle, battle_label(battle_state.selected, NULL));
            if (api->battle_start(b->battle, b->map)) window_open = 0;
            else api->notify("Combat refuse : voir le journal", 0);
        }
        snprintf(text, sizeof text, "%d combats%s", battle_count,
                 b->map && b->map != api->map_id() ? " ; celui-ci te teleporte d'abord" : "");
    }
    g->text_scaled(footer.x, footer.y + (m->button_h - m->line * 0.8f) * 0.5f, text, YW3_ACCENT, 0, 0.8f);
    g->list("combats", body, battle_count, &battle_state, battle_label, NULL);
}

static void fight_people(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m, int sel, int ok, const Yw3Fighter *f) {
    const Yw3Gui *g = api->gui;
    char text[192];
    Yw3Rect row, info;
    if (ok) {
        row = g->cut_bottom(&body, m->button_h, m->pad);
        if (row_button(&row, "f_moitie", "PV 50%", m)) api->fighter_set(sel, YW3_FIGHTER_HP, f->hp_max / 2);
        if (row_button(&row, "f_stats", "Stats x2", m)) {
            api->fighter_set(sel, YW3_FIGHTER_ATTACK, f->attack * 2);
            api->fighter_set(sel, YW3_FIGHTER_SPIRIT, f->spirit * 2);
            api->fighter_set(sel, YW3_FIGHTER_DEFENSE, f->defense * 2);
            api->fighter_set(sel, YW3_FIGHTER_SPEED, f->speed * 2);
        }
        if (row_button(&row, "f_power", "Puiss. x2", m)) api->run_on_game(fight_power, (void *)(intptr_t)sel);
        if (row_button(&row, "f_weak", "Faible feu", m)) api->fighter_set(sel, YW3_FIGHTER_WEAK, YW3_ELEMENT_FIRE);

        row = g->cut_bottom(&body, m->button_h, m->pad);
        if (f->commands[0] && row_button(&row, "f_att", "Attaque", m)) api->fighter_command(sel, f->commands[0]);
        if (f->commands[1] && row_button(&row, "f_tech", "Technique", m)) api->fighter_command(sel, f->commands[1]);
        if (f->commands[4] && row_button(&row, "f_ult", "Amultime", m)) api->fighter_command(sel, f->commands[4]);
        if (f->parts > 1) { /* boss */
            snprintf(text, sizeof text, "Partie %d/%d", f->part, f->parts);
            if (row_button(&row, "f_part", text, m)) fight_part = (fight_part + 1) % f->parts;
        }
        if (f->phases > 1) {
            snprintf(text, sizeof text, "Phase %d/%d", f->phase, f->phases);
            if (row_button(&row, "f_phase", text, m))
                api->fighter_set(sel, YW3_FIGHTER_PHASE, f->phase >= f->phases ? 1 : f->phase + 1);
        }

        row = footer;
        if (row_button(&row, "f_max", "PV max", m)) api->fighter_set(sel, YW3_FIGHTER_HP, f->hp_max);
        if (row_button(&row, "f_un", "PV 1", m)) api->fighter_set(sel, YW3_FIGHTER_HP, 1);
        if (row_button(&row, "f_ko", "K.-O.", m)) api->fighter_ko(sel);
        if (row_button(&row, "f_ranimer", "Ranimer", m)) api->fighter_revive(sel);
        if (row_button(&row, "f_ame", "Ame max", m)) api->fighter_set(sel, YW3_FIGHTER_SOUL, f->soul_max);
        snprintf(text, sizeof text, "att. %d  esp. %d  def. %d  vit. %d  faible %s  resiste %s%s", f->attack, f->spirit,
                 f->defense, f->speed, element_name(f->weak), element_name(f->resist), f->undying ? "  immortel" : "");
    } else {
        snprintf(text, sizeof text, api->battle_current(NULL) ? "Place vide" : "Aucun combat en cours : page \"Lancer\"");
    }
    info = g->cut_bottom(&body, m->line, m->pad);
    g->text_scaled(info.x, info.y, text, YW3_ACCENT, 0, 0.8f);
    g->list("combattants", body, YW3_FIGHTER_COUNT, &fight_list, fight_label, NULL);
}

static void fight_effects(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m, int sel, int ok, const Yw3Fighter *f) {
    const Yw3Gui *g = api->gui;
    char text[192], name[48];
    Yw3Rect row = next_row(&body, m);
    int i;
    if (ok) snprintf(text, sizeof text, "Sur %s  (effets %08x%08x)", fighter_name(sel, name), (uint32_t)(f->effects >> 32),
                     (uint32_t)f->effects);
    else snprintf(text, sizeof text, "Choisis d'abord un combattant, pendant un combat");
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_ACCENT, 0);

    row = next_row(&body, m);
    snprintf(text, sizeof text, "Effet %d : %s", (int)fight_effect, effect_name((int)fight_effect));
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_WHITE, 0);
    g->cut_left(&row, m->char_w * 26, m->pad);
    g->slider("fight_effect", row, &fight_effect, 1.0f, 59.0f, 1.0f);

    row = next_row(&body, m);
    snprintf(text, sizeof text, "Force %d", (int)fight_strength);
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_WHITE, 0);
    g->cut_left(&row, m->char_w * 26, m->pad);
    g->slider("fight_strength", row, &fight_strength, 0.0f, 50.0f, 5.0f);

    row = next_row(&body, m);
    snprintf(text, sizeof text, fight_turns > 0.0f ? "Duree %d actions" : "Sans fin", (int)fight_turns);
    g->text(row.x, row.y + (m->button_h - m->line) * 0.5f, text, YW3_WHITE, 0);
    g->cut_left(&row, m->char_w * 26, m->pad);
    g->slider("fight_turns", row, &fight_turns, 0.0f, 60.0f, 5.0f);

    for (i = 0; i < FIGHT_LINES; ++i) { /* dernières lignes du journal */
        const int n = fight_log_next - FIGHT_LINES + i;
        if (n >= 0) g->text_scaled(body.x, body.y + m->line * 0.8f * (float)i, fight_log[n % FIGHT_LINES], YW3_TEXT_DIM, 0, 0.7f);
    }

    if (ok) {
        if (row_button(&footer, "f_eff1", "Poser", m))
            api->fighter_effect(sel, (int)fight_effect, (int)fight_strength, (int)fight_turns);
        if (row_button(&footer, "f_eff0", "Retirer", m)) api->fighter_effect_remove(sel, (int)fight_effect);
        if (row_button(&footer, "f_dump", "Releve", m)) api->run_on_game(fight_dump_all, NULL);
    }
}

static void fight_settings(Yw3Rect body, const Yw3Metrics *m) { /* gardés d'un combat à l'autre */
    const Yw3Gui *g = api->gui;
    Yw3Rect row;
    slider_row(next_row(&body, m), "fight_team", "Degats equipe", &fight_team_mul, 10.0f, m);
    slider_row(next_row(&body, m), "fight_enemy", "Degats adverses", &fight_enemy_mul, 10.0f, m);
    slider_row(next_row(&body, m), "fight_heal", "Soins", &fight_heal_mul, 10.0f, m);
    row = next_row(&body, m);
    g->toggle("fight_undying", g->cut_left(&row, row.w * 0.5f, m->pad), "Equipe immortelle", &fight_undying);
    g->toggle("fight_no_effect", row, "Adversaires sans effets", &fight_no_effect);
    row = next_row(&body, m);
    g->toggle("fight_block", g->cut_left(&row, row.w * 0.5f, m->pad), "Bloquer adversaires", &fight_block);
    g->toggle("fight_block_soul", row, "Bloquer amultimes", &fight_block_soul);
    g->toggle("fight_taunt", next_row(&body, m), "Les adversaires visent le combattant choisi", &fight_taunt);
}

static void tab_fight(Yw3Rect body, Yw3Rect footer, const Yw3Metrics *m) {
    static const char *const names[] = {"Lancer", "Combattants", "Effets", "Reglages"};
    const int number = fight_list.selected >= 0 && fight_list.selected < YW3_FIGHTER_COUNT ? fight_list.selected : 0;
    int sel, ok, page = fight_page;
    Yw3Fighter f;
    if (fight_part && (!api->fighter_get(number, &f) || fight_part >= f.parts)) fight_part = 0;
    sel = YW3_FIGHTER_PART(number, fight_part);
    ok = api->fighter_get(sel, &f);
    fight_taunt_index = number;

    if (api->gui->tabs("combat_onglets", next_row(&body, m), names, 4, &page)) fight_page = page;
    if (page == 0) fight_launch(body, footer, m);
    else if (page == 1) fight_people(body, footer, m, sel, ok, &f);
    else if (page == 2) fight_effects(body, footer, m, sel, ok, &f);
    else fight_settings(body, m);
}

static void frame(void *user) {
    static const char *const tab_names[] = {"Cartes", "Joueur", "Drapeaux", "Objets", "Yo-kai", "Equipe",
                                            "Combat", "Camera"};
    const Yw3Gui *g = api->gui;
    Yw3Metrics m;
    Yw3Rect body, footer;
    (void)user;

    if (g->hotkey(YW3_KEY_F(6))) window_open = !window_open;
    if (!window_open) return;

    g->metrics(&m);
    body = g->panel(g->centered(m.char_w * 64, m.h * 0.8f), "Debug");
    footer = g->cut_bottom(&body, m.button_h, m.pad);
    if (g->button("fermer", g->cut_right(&footer, m.button_h * 3, 0), "Fermer", 0) || g->hotkey(YW3_KEY_ESCAPE)) {
        window_open = 0;
        return;
    }
    g->tabs("onglets", g->cut_top(&body, m.button_h, m.pad), tab_names, 8, &tab);
    switch (tab) {
    case 0: tab_warp(body, footer, &m); break;
    case 1: tab_player(body, &m); break;
    case 2: tab_flags(body, footer, &m); break;
    case 3: tab_items(body, footer, &m); break;
    case 4: tab_yokai(body, footer, &m); break;
    case 5: tab_team(body, &m); break;
    case 6: tab_fight(body, footer, &m); break;
    default: tab_camera(body, &m); break;
    }
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    char last[64] = "";
    int i;
    api = a;
    load_points();
    load_maps();
    load_items();
    load_yokai();
    make_flag_labels();
    if (api->store_get("dernier_point", last, sizeof last) > 0)
        for (i = 0; i < point_count; ++i)
            if (strcmp(points[i].name, last) == 0) point_state.selected = i;
    if (api->store_get("position", last, sizeof last) > 0 &&
        sscanf(last, "%u %f %f %f", &saved_map, &saved_pos[0], &saved_pos[1], &saved_pos[2]) != 4)
        saved_map = 0;
    api->on(YW3_EVENT_FRAME, frame, NULL);
    api->on(YW3_EVENT_MAP_CHANGED, on_map_changed, NULL);
    api->on(YW3_EVENT_BATTLE_START, on_battle_start, NULL);
    api->on(YW3_EVENT_BATTLE_END, on_battle_end, NULL);
    api->on(YW3_EVENT_FIGHTER_JOIN, on_fighter_join, NULL);
    api->on(YW3_EVENT_FIGHTER_KO, on_fighter_ko, NULL);
    api->on_action(on_fight_action, NULL);
    api->on_hit(on_fight_hit, NULL);
    api->on(YW3_EVENT_BOSS_PHASE, on_boss_phase, NULL);
    api->every(250, refresh, NULL);
    api->every(250, fight_timer, NULL);
    api->on(YW3_EVENT_GAME_TICK, camera_tick, NULL);
    cam_install();
    api->log("F6 : menu de debogage (sauvegarde avant d'essayer)");
    return 1;
}
