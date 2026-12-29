/* cherche_warp : mod d'enquête pour trouver la fonction qui envoie le joueur sur une autre carte
 * (téléportation, warp). Il ne change rien au jeu : il observe et écrit dans le journal.
 *
 * Principe :
 *  - détour sur ~136 fonctions candidates (candidats.h) : appelants des fonctions de carte connues,
 *    et fonctions qui chargent warp_config. À chaque appel, on garde l'appelant (lr), r0..r3 et les
 *    premiers mots de la mémoire pointée par r0..r3 ;
 *  - au changement de carte (YW3_EVENT_MAP_CHANGED), on connaît la carte d'arrivée. On cherche dans
 *    les appels gardés ceux qui ont reçu son identifiant, directement (r0..r3) ou dans une structure
 *    pointée. La fonction qui reçoit la destination AVANT le chargement est la bonne piste.
 *
 * Mode d'emploi : charge une partie, change de carte plusieurs fois de façons différentes (porte,
 * sortie de zone, carte du monde / warp, train...), puis envoie Data\mods\yw3_modloader.log.
 * Lignes à regarder : « DIRECT », « POINTEUR », « NOM » et « appelees pendant le changement ».
 *
 * Coût : chaque appel d'une candidate passe par un détour. Les fonctions très appelées ne sont
 * gardées qu'un nombre limité de fois par seconde. Désactive le mod une fois l'enquête finie.
 */
#include "yw3mod.h"
#include "candidats.h"

#include <stdio.h>
#include <string.h>

YW3MOD_DECLARE_API_VERSION();

#define RING 8192        /* appels gardés (les plus récents) */
#define HOT_PER_SEC 120  /* au-delà, une fonction n'est plus gardée jusqu'à la seconde suivante */
#define SNAP 16          /* mots lus derrière un argument qui ressemble à une adresse */
#define MAX_LINES 60     /* lignes de journal au plus par changement de carte */

static const Yw3Api *api;

typedef struct Call {
    uint32_t frame;          /* numéro d'image (YW3_EVENT_GAME_TICK) */
    uint32_t lr;             /* appelant */
    uint32_t r[4];           /* arguments */
    uint32_t snap[4][SNAP];  /* mémoire pointée par r[k] (si lisible) */
    uint8_t snapped;         /* bit k : snap[k] valable */
    uint16_t cand;           /* numéro de la candidate */
} Call;

static Call g_ring[RING];
static uint32_t g_head;          /* appels gardés depuis le début */
static uint32_t g_analyzed;      /* g_head à la dernière analyse */
static uint32_t g_frame;
static uint32_t g_this_second[YW3_WARP_CANDIDATE_COUNT];
static uint32_t g_window[YW3_WARP_CANDIDATE_COUNT]; /* appels depuis le dernier changement de carte */
static uint32_t g_addr[YW3_WARP_CANDIDATE_COUNT];
static const char *g_label[YW3_WARP_CANDIDATE_COUNT];
static uint32_t g_new_map, g_old_map;

/* --- enregistrement (thread du jeu) ------------------------------------------------------------ */
static int looks_like_address(uint32_t v) { return v >= 0x00100000u && v < 0x10000000u && !(v & 3u); }

static void record(int i, const Ctx *ctx) {
    Call *c;
    int k;
    ++g_window[i];
    if (++g_this_second[i] > HOT_PER_SEC) return;
    c = &g_ring[g_head % RING];
    c->frame = g_frame;
    c->lr = ctx->r[14];
    c->cand = (uint16_t)i;
    c->snapped = 0;
    for (k = 0; k < 4; ++k) {
        c->r[k] = ctx->r[k];
        if (looks_like_address(ctx->r[k]) && api->mem_read(ctx->r[k], c->snap[k], sizeof c->snap[k]))
            c->snapped |= (uint8_t)(1u << k);
    }
    ++g_head;
}

/* un détour par candidate : chacun sait quelle fonction il remplace */
#define DEFINE_DETOUR(i, addr, label, ncallers) \
    static RecompFn original_##i;                \
    static void detour_##i(Ctx *ctx) {           \
        record(i, ctx);                          \
        original_##i(ctx);                       \
    }
YW3_WARP_CANDIDATES(DEFINE_DETOUR)

/* --- analyse (thread du jeu, demandée au changement de carte) ------------------------------------ */
static int g_lines;

/* une piste : la fonction `fn`, appelée par c->lr, a reçu la carte d'arrivée.
 * w < 0 : dans le registre r<k> ; sinon dans la structure pointée par r<k>, au mot w */
static void clue(uint32_t fn, const Call *c, int k, int w) {
    char where[48];
    if (g_lines++ >= MAX_LINES) return;
    if (w < 0) snprintf(where, sizeof where, "DIRECT   r%d", k);
    else if (w >= 1000) snprintf(where, sizeof where, "NOM      *r%d + 0x%x", k, w - 1000);
    else snprintf(where, sizeof where, "POINTEUR *r%d + 0x%x", k, w * 4);
    api->log("%s : f_%08x appelee par 0x%08x | r0..r3 = %08x %08x %08x %08x | il y a %u images | %s", where, fn,
             c->lr, c->r[0], c->r[1], c->r[2], c->r[3], g_frame - c->frame, g_label[c->cand]);
}

/* déjà écrit pour ce couple (fonction, appelant) ? */
static int seen(uint32_t *pairs, int *n, uint32_t fn, uint32_t lr) {
    int i;
    for (i = 0; i < *n; i += 2)
        if (pairs[i] == fn && pairs[i + 1] == lr) return 1;
    if (*n < 256) {
        pairs[(*n)++] = fn;
        pairs[(*n)++] = lr;
    }
    return 0;
}

static void analyze(void *user) {
    static uint32_t pairs[256];
    int npairs = 0, hits = 0, i, k, w, shown;
    uint32_t from = g_head > RING && g_head - RING > g_analyzed ? g_head - RING : g_analyzed;
    uint32_t n;
    const char *name_new = api->map_name(g_new_map), *name_old = api->map_name(g_old_map);
    char text[96];
    (void)user;

    g_lines = 0;
    api->log("===== changement de carte : %s (0x%08x) -> %s (0x%08x), %u appels gardes =====",
             name_old ? name_old : "?", g_old_map, name_new ? name_new : "?", g_new_map, g_head - from);

    for (n = from; n < g_head; ++n) {
        const Call *c = &g_ring[n % RING];
        const uint32_t fn = g_addr[c->cand];
        for (k = 0; k < 4; ++k) {
            if (c->r[k] == g_new_map && !seen(pairs, &npairs, fn, c->lr)) {
                ++hits;
                clue(fn, c, k, -1);
            }
            if (!(c->snapped & (1u << k))) continue;
            for (w = 0; w < SNAP; ++w)
                if (c->snap[k][w] == g_new_map && !seen(pairs, &npairs, fn, c->lr ^ 0x80000000u)) {
                    ++hits;
                    clue(fn, c, k, w);
                }
            /* le nom de la carte (« t101g00 ») écrit en clair dans la structure */
            if (name_new) {
                const size_t len = strlen(name_new);
                const unsigned char *bytes = (const unsigned char *)c->snap[k];
                size_t b;
                for (b = 0; b + len <= sizeof c->snap[k]; ++b)
                    if (memcmp(bytes + b, name_new, len) == 0 && !seen(pairs, &npairs, fn, c->lr ^ 0x40000000u)) {
                        ++hits;
                        clue(fn, c, k, 1000 + (int)b);
                        break;
                    }
            }
        }
    }
    /* fonctions peu appelées pendant la fenêtre : celles qui ne servent qu'aux changements de carte */
    shown = 0;
    api->log("appelees pendant le changement (20 fois au plus depuis la carte precedente) :");
    for (i = 0; i < YW3_WARP_CANDIDATE_COUNT && shown < 40; ++i)
        if (g_window[i] && g_window[i] <= 20) {
            api->log("   f_%08x x%u  (%s)", g_addr[i], g_window[i], g_label[i]);
            ++shown;
        }
    if (g_lines > MAX_LINES) api->log("(%d lignes de plus non ecrites)", g_lines - MAX_LINES);

    snprintf(text, sizeof text, "%d piste(s) pour %s, voir le journal", hits, name_new ? name_new : "?");
    api->notify(text, 4000);

    memset(g_window, 0, sizeof g_window);
    g_analyzed = g_head;
}

/* --- événements ------------------------------------------------------------------------------- */
static void on_tick(void *user) {
    (void)user;
    ++g_frame;
}

static void each_second(void *user) {
    (void)user;
    memset(g_this_second, 0, sizeof g_this_second);
}

static void on_map_changed(void *user) { /* thread de rendu : on analyse dans le thread du jeu */
    (void)user;
    g_new_map = api->event_value();
    g_old_map = api->map_previous();
    api->run_on_game(analyze, NULL);
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    int ok = 0;
    api = a;

#define INSTALL(i, addr, label, ncallers)                         \
    g_addr[i] = addr;                                              \
    g_label[i] = label;                                            \
    if (api->hook(addr, detour_##i, &original_##i)) ++ok;          \
    else api->log("candidate 0x%08x non surveillee", (unsigned)addr);
    YW3_WARP_CANDIDATES(INSTALL)
#undef INSTALL

    api->on(YW3_EVENT_GAME_TICK, on_tick, NULL);
    api->on(YW3_EVENT_MAP_CHANGED, on_map_changed, NULL);
    api->every(1000, each_second, NULL);
    api->log("%d fonctions surveillees sur %d. Change de carte, puis envoie le journal.", ok,
             YW3_WARP_CANDIDATE_COUNT);
    return ok > 0;
}
