/* carte_log : mod de TEST. Ne change rien au jeu, il écrit seulement dans le journal
 * (Data\mods\yw3_modloader.log, et onglet « Journal » de la fenêtre « Mods »).
 *
 *  1. YW3_EVENT_MAP_CHANGED : « carte t101g00 -> t101i02 » à chaque arrivée sur une carte.
 *  2. Détour de YW3_MAP_UNLOAD (f_0036d8a0) : la carte est déchargée ; on note d'où vient l'appel.
 *  3. Détour de f_007ea430 (recherche d'une case libre pour une carte) : idem, à chaque chargement.
 *
 * Les adresses de retour (lr) servent à trouver la fonction qui demande le changement de carte :
 * passe une porte, puis utilise le menu de téléportation, et compare les lignes.
 */
#include "yw3mod.h"

YW3MOD_DECLARE_API_VERSION();

#define MAP_FIND_SLOT 0x007ea430u /* (gestionnaire, type) -> poignée d'une case libre */

static const Yw3Api *api;
static RecompFn original_unload;
static RecompFn original_find_slot;

static const char *nom(uint32_t id) {
    const char *n;
    if (!id) return "aucune";
    n = api->map_name(id);
    return n ? n : "?";
}

static void on_map_changed(void *user) {
    uint32_t avant = api->map_previous(), apres = api->map_id();
    (void)user;
    api->log("carte %s (%08x) -> %s (%08x)", nom(avant), avant, nom(apres), apres);
}

static void my_unload(Ctx *ctx) {
    api->log("dechargement de %s, appele depuis lr=%08x", nom(api->map_id()), ctx->r[14]);
    original_unload(ctx);
}

static void my_find_slot(Ctx *ctx) {
    uint32_t type = ctx->r[1], lr = ctx->r[14];
    original_find_slot(ctx);
    api->log("case de carte (type %u) -> %08x, appele depuis lr=%08x", type, ctx->r[0], lr);
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;
    api->on(YW3_EVENT_MAP_CHANGED, on_map_changed, NULL);

    if (!api->hook(YW3_MAP_UNLOAD, my_unload, &original_unload))
        api->log("detour du dechargement refuse");
    if (!api->hook(MAP_FIND_SLOT, my_find_slot, &original_find_slot))
        api->log("detour de la recherche de case refuse");

    api->log("actif : change de carte et regarde ce journal");
    return 1;
}
