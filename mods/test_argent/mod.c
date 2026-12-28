/* test_argent : mod de TEST visible. Le jeu croit que tu as 999 999 (affichage, conditions).
 *
 * Il détourne YW3_PLAYER_GET_MONEY et remplace la valeur rendue. L'argent enregistré, lui, ne
 * change pas : c'est seulement ce que le jeu LIT. Ne fais pas d'achat et ne sauvegarde pas
 * avec ce mod : un achat retirerait le prix de ta vraie somme, qui pourrait passer sous zéro.
 *
 * Pour le désactiver : crée un fichier "disabled" dans Data\mods\yw3\test_argent\.
 */
#include "yw3mod.h"

YW3MOD_DECLARE_API_VERSION();
#define FAKE_MONEY 999999u

static const Yw3Api *api;
static RecompFn original_get_money;

//Quand ont pause le hook ont veux que cette fonction soit call
static void my_get_money(Ctx *ctx) {
    original_get_money(ctx);
    ctx->r[0] = FAKE_MONEY;
}

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;

    if (!api->hook(YW3_PLAYER_GET_MONEY, my_get_money, &original_get_money)) {
        api->log("hook refuse");
        return 0;
    }
    api->log("actif, le jeu verra %u", FAKE_MONEY);
    return 1;
}
