/* Essai abandonné (debug_menu) : agrandir la boîte englobante des maillages au chargement.
 * Résultat : aucun effet sur les décors cachés quand la caméra tourne. Voir NOTES.md.
 * Morceaux à remettre dans mods/debug_menu/mod.c :
 *   - ce bloc avant cam_install() ;
 *   - dans cam_install() : api->hook(MESH_PARSE_ADDR, mesh_parse_detour, &mesh_parse_original) ;
 *   - dans camera_tick() : remise à zéro de no_cull_count quand api->map_id() change ;
 *   - dans tab_camera() : g->toggle("no_cull", ..., "Ne rien masquer", &no_cull). */

/* --- masquage des décors --------------------------------------------------------------------------
 * Chaque maillage (.prm, en-tête « XMPR ») porte une boîte englobante : centre (objet + 200, 204, 208) et
 * demi-tailles (objet + 212, 216, 220), recopiées par le lecteur f_002133e8 au chargement. Le jeu s'en
 * sert pour cacher ce qui sort du champ de la caméra. Essai : si « Ne rien masquer » est coché, chaque
 * maillage chargé ensuite reçoit des demi-tailles énormes, donc toujours « dans le champ ». Il faut
 * recharger la carte (téléportation) pour que ça s'applique ; décoché, les cartes suivantes sont normales. */
#define MESH_PARSE_ADDR 0x002133e8u
static RecompFn mesh_parse_original;
static int no_cull;
static int no_cull_count; /* maillages agrandis depuis le dernier changement de carte */
static uint32_t no_cull_map;

static void mesh_parse_detour(Ctx *ctx) {
    const uint32_t obj = ctx->r[0];
    mesh_parse_original(ctx);
    if (!no_cull || !ctx->r[0]) return; /* r0 = 0 : lecture ratée */
    {
        static const float huge = 100000.0f;
        float box[6];
        if (no_cull_count < 3 && api->mem_read(obj + 200, box, sizeof box))
            api->log("masquage : maillage 0x%08x centre (%.1f, %.1f, %.1f) demi-tailles (%.1f, %.1f, %.1f)", obj,
                     box[0], box[1], box[2], box[3], box[4], box[5]);
        api->mem_write(obj + 212, &huge, 4);
        api->mem_write(obj + 216, &huge, 4);
        api->mem_write(obj + 220, &huge, 4);
        ++no_cull_count;
    }
}

