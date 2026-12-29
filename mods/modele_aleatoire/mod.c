/* modele_aleatoire : à chaque changement de carte, le joueur prend le modèle 3D d'un personnage
 * tiré au hasard parmi les dossiers data/character/ de la ROM.
 *
 * Fonctionnement :
 *  - au démarrage, api->rom_list donne les modèles complets (dossier <nom>/ avec <nom>_p00.xc) ;
 *  - détour de YW3_MAP_UNLOAD et YW3_EVENT_MAP_CHANGED : on tirera un nouveau modèle (le
 *    déchargement n'a pas lieu à chaque changement de zone, l'événement si) ;
 *  - détours de YW3_CHARA_MODEL et YW3_PLAYER_MODEL : quand le jeu demande le modèle du joueur
 *    (c000000, c001000 ou c003000), on rend le modèle tiré. Un déguisement prévu par le jeu
 *    (change_chara_model) est laissé tel quel ;
 *  - le jeu ne recrée le joueur qu'au chargement de la sauvegarde. Après chaque changement de
 *    carte (YW3_EVENT_MAP_CHANGED), on appelle donc YW3_PLAYER_REFRESH, qui le recrée avec le
 *    nouveau modèle. Cet appel doit se faire dans le thread du jeu : on le fait dans un détour de
 *    YW3_MAP_CURRENT_ID, fonction que le jeu appelle souvent.
 *
 * Réglages (fenêtre « Mods ») : actif, et Yo-kai inclus ou non. Les Yo-kai n'ont pas le squelette
 * des humains : leurs animations peuvent être fausses, voire faire planter le jeu.
 */
#include "yw3mod.h"

#include <string.h>
#include <time.h>

YW3MOD_DECLARE_API_VERSION();

#define MAX_MODELS 4096

static const Yw3Api *api;
static RecompFn original_unload, original_chara_model, original_player_model, original_map_id;

typedef struct Model { uint32_t id; char name[8]; char yokai; } Model;
static Model g_models[MAX_MODELS];
static int g_count, g_humans;

static uint32_t g_current;   /* modèle tiré pour la carte en cours (0 : pas encore) */
static volatile int g_reroll = 1; /* tirer un nouveau modèle à la prochaine demande */
static uint32_t g_rng;

static volatile int g_refresh;   /* recréer le joueur dès que possible (posé par le thread de rendu) */
static int g_refreshing;         /* appel en cours : pas d'appel imbriqué */

static uint32_t crc32(const char *s, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    size_t i;
    int k;
    for (i = 0; i < n; ++i) {
        c ^= (uint8_t)s[i];
        for (k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

static uint32_t next_random(void) { /* xorshift32 */
    g_rng ^= g_rng << 13;
    g_rng ^= g_rng >> 17;
    g_rng ^= g_rng << 5;
    return g_rng;
}

/* garde "data/character/<nom>/<nom>_p00.xc", <nom> = c ou y suivi de 6 chiffres */
static void on_file(const char *path, void *user) {
    const char *name = path + 15; /* après "data/character/" */
    int i;
    (void)user;
    if (g_count >= MAX_MODELS || strlen(path) != 15 + 7 + 1 + 7 + 7) return;
    if (name[0] != 'c' && name[0] != 'y') return;
    for (i = 1; i < 7; ++i)
        if (name[i] < '0' || name[i] > '9') return;
    if (name[7] != '/' || strncmp(name + 8, name, 7) != 0 || strcmp(name + 15, "_p00.xc") != 0) return;

    memcpy(g_models[g_count].name, name, 7);
    g_models[g_count].name[7] = 0;
    g_models[g_count].id = crc32(name, 7);
    g_models[g_count].yokai = name[0] == 'y';
    if (name[0] == 'c') ++g_humans;
    ++g_count;
}

static int is_player(uint32_t id) {
    return id == YW3_MODEL_PLAYER || id == YW3_MODEL_PLAYER_1 || id == YW3_MODEL_PLAYER_2;
}

/* modèle à donner au joueur ; 0 = ne rien changer */
static uint32_t player_model(void) {
    int yokai, pool, pick, i;
    if (!api->setting_bool("actif", "Modèle aléatoire actif", 1) || !g_count) return 0;
    if (g_reroll || !g_current) {
        yokai = api->setting_bool("yokai", "Inclure les Yo-kai (animations fausses, plantage possible)", 0);
        pool = yokai ? g_count : g_humans;
        if (!pool) return 0;
        pick = (int)(next_random() % (uint32_t)pool);
        for (i = 0; i < g_count; ++i) {
            if (!yokai && g_models[i].yokai) continue;
            if (pick-- == 0) break;
        }
        g_current = g_models[i].id;
        g_reroll = 0;
        api->log("nouveau modele du joueur : %s", g_models[i].name);
    }
    return g_current;
}

static void my_unload(Ctx *ctx) {
    g_reroll = 1; /* la carte suivante aura un autre modèle */
    original_unload(ctx);
}

static void my_chara_model(Ctx *ctx) {
    const uint32_t asked = ctx->r[0];
    uint32_t m;
    original_chara_model(ctx);
    if (is_player(asked) && is_player(ctx->r[0]) && (m = player_model()) != 0) ctx->r[0] = m;
}

static void my_player_model(Ctx *ctx) {
    const uint32_t asked = ctx->r[0];
    uint32_t m;
    original_player_model(ctx);
    if (asked == YW3_MODEL_PLAYER && (m = player_model()) != 0) ctx->r[0] = m;
}

/* thread de rendu : la nouvelle carte est prête */
static void on_map_changed(void *user) {
    (void)user;
    if (!api->setting_bool("actif", "Modèle aléatoire actif", 1)) return;
    g_reroll = 1;  /* nouveau tirage à chaque carte : le déchargement n'a pas lieu à chaque fois */
    g_refresh = 1;
}

/* thread du jeu : (gestionnaire) -> carte en cours. On en profite pour recréer le joueur. */
static void my_map_id(Ctx *ctx) {
    const uint32_t mgr = ctx->r[0];
    Ctx c;
    original_map_id(ctx);
    if (!g_refresh || g_refreshing || !mgr || !ctx->r[0]) return;
    g_refresh = 0;
    g_refreshing = 1;
    c = *ctx;           /* même pile que l'appel en cours : la fonction appelée écrit en dessous */
    c.r[0] = mgr;
    c.r[1] = 0;
    c.r[2] = 1;
    api->call(&c, YW3_PLAYER_REFRESH);
    g_refreshing = 0;
    api->log("joueur recree : %s", c.r[0] ? "oui" : "non (pas de joueur sur cette carte)");
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;
    g_rng = (uint32_t)time(NULL) ^ (uint32_t)clock() ^ 0x9E3779B9u;
    if (!g_rng) g_rng = 1;

    if (api->rom_list("data/character/", on_file, NULL) < 0) {
        api->log("ROM illisible : aucun modele");
        return 0;
    }
    api->log("%d modeles complets (%d humains, %d Yo-kai)", g_count, g_humans, g_count - g_humans);

    /* déclare les réglages tout de suite, pour qu'ils apparaissent dans la fenêtre « Mods » */
    api->setting_bool("actif", "Modèle aléatoire actif", 1);
    api->setting_bool("yokai", "Inclure les Yo-kai (animations fausses, plantage possible)", 0);

    if (!api->hook(YW3_MAP_UNLOAD, my_unload, &original_unload) ||
        !api->hook(YW3_CHARA_MODEL, my_chara_model, &original_chara_model) ||
        !api->hook(YW3_PLAYER_MODEL, my_player_model, &original_player_model) ||
        !api->hook(YW3_MAP_CURRENT_ID, my_map_id, &original_map_id)) {
        api->log("detour refuse");
        return 0;
    }
    api->on(YW3_EVENT_MAP_CHANGED, on_map_changed, NULL);
    return 1;
}
