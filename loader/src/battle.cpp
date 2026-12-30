#include "battle.h"
#include "fighters.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "logger.h"
#include "map_watch.h"
#include "menu_watch.h"
#include "mod_runtime.h"
#include "placement_run.h"

#include <windows.h>

#include <atomic>
#include <cstring>

namespace {

constexpr uint32_t kBattleFactory = 0x0010e4a4u; // crée la boucle de combat, renvoie l'objet (r0)
constexpr uint32_t kBattleVtable = 0x008d80fcu;  // ywCLoopBattle
// Combat demandé : [[0x009061f8] + 556], écrit par f_003f69a4. Huit appelants : load_battle_ev (scripts,
// api->battle_start), rencontres sur la carte (Yo-kai visibles, hautes herbes)...
constexpr uint32_t kGameManager = 0x009061f8u;
constexpr uint32_t kOffBattleId = 556;
// Lance un déclencheur du jeu : r1 = type, r2 = identifiant. Au retour d'un combat (f_006efd48), le jeu lance
// 79 (fini), puis 80 (gagné) ou 81 (perdu), avec l'empreinte du combat (data/docs/declencheurs.md).
constexpr uint32_t kFireTrigger = 0x0040a154u;
constexpr uint32_t kTriggerOver = 79, kTriggerWon = 80, kTriggerLost = 81;
constexpr uint64_t kWaitResult = 5000; // ms : au-delà, le jeu n'a rien annoncé

RecompFn g_factory_original, g_trigger_original;
std::atomic<uint32_t> g_created{0}; // objet créé, pas encore annoncé
std::atomic<uint32_t> g_object{0};  // combat en cours (0 : aucun)
std::atomic<uint32_t> g_battle{0};  // empreinte du combat en cours, ou du dernier
std::atomic<int> g_result{0};       // dernier combat fini : YW3_BATTLE_WON / YW3_BATTLE_NOT_WON
std::atomic<int> g_announced{0};    // résultat annoncé par le jeu pour le combat en cours (0 : pas encore)
uint64_t g_left = 0;                // heure du retour sur la carte, en attendant ce résultat
uint32_t g_battle_map = 0;          // carte du combat (ex. t121b21), notée au début
uint32_t g_victories_at_start = 0;  // menu_watch_victories() au début
uint32_t g_defeats_at_start = 0;    // menu_watch_defeats() au début

uint32_t game32(uint32_t addr) {
    uint32_t v = 0;
    if (uint8_t *mem = game_mem(); mem && addr && addr < 0x10000000u) std::memcpy(&v, mem + addr, 4);
    return v;
}

uint32_t requested_battle() {
    const uint32_t mgr = game32(kGameManager);
    return mgr ? game32(mgr + kOffBattleId) : 0;
}

void factory_detour(Ctx *ctx) {
    g_factory_original(ctx);
    const uint32_t obj = ctx->r[0];
    if (obj && game32(obj) == kBattleVtable) g_created = obj;
}

void trigger_detour(Ctx *ctx) {
    const uint32_t type = ctx->r[1];
    if (type >= kTriggerOver && type <= kTriggerLost && (g_object || g_created))
        g_announced = type == kTriggerWon ? YW3_BATTLE_WON : type == kTriggerLost ? YW3_BATTLE_LOST : YW3_BATTLE_NOT_WON;
    g_trigger_original(ctx);
}

void end_battle(const char *why) {
    // sans annonce du jeu : l'image de victoire ou de défaite qu'il a lue
    const int said = g_announced;
    const bool won = said ? said == YW3_BATTLE_WON : menu_watch_victories() != g_victories_at_start;
    const bool lost = !won && (said ? said == YW3_BATTLE_LOST : menu_watch_defeats() != g_defeats_at_start);
    g_result = won ? YW3_BATTLE_WON : lost ? YW3_BATTLE_LOST : YW3_BATTLE_NOT_WON;
    g_left = 0;
    g_object = 0;
    g_battle_map = 0;
    const uint32_t battle = g_battle;
    log("combat : fin (%s%s), combat 0x%08x, %s -> YW3_EVENT_BATTLE_END", why, said ? "" : ", sans annonce du jeu", battle,
        won ? "victoire" : lost ? "defaite" : "ni victoire ni defaite (fuite)");
    placement_battle_end(battle, won);
    runtime_fire(YW3_EVENT_BATTLE_END, {}, battle);
}

} // namespace

void battle_install(RecompFn (*find)(uint32_t)) {
    hooks_set_owner("yw3_modloader");
    if (RecompFn f = find(kBattleFactory); !f || !hooks_add(kBattleFactory, f, factory_detour, &g_factory_original))
        log("chargeur : evenements de combat indisponibles (0x%08x)", kBattleFactory);
    if (RecompFn f = find(kFireTrigger); !f || !hooks_add(kFireTrigger, f, trigger_detour, &g_trigger_original))
        log("chargeur : resultat des combats incertain (0x%08x)", kFireTrigger);
    hooks_set_owner("?");
}

void battle_tick() {
    // Fin : le jeu quitte la carte du combat (constaté en jeu : t121d11 -> t121b21 au début, retour à
    // t121d11 après les résultats). L'objet du combat garde sa table virtuelle après la fin : pas un signe.
    const uint32_t obj = g_object;
    const uint32_t map = api_map_id();
    if (obj && !g_battle_map && map) g_battle_map = map; // carte pas encore connue au début
    const bool left = g_battle_map && map && map != g_battle_map;
    if (obj && (left || game32(obj) != kBattleVtable)) {
        const uint64_t now = GetTickCount64();
        if (!g_left) g_left = now;
        if (g_announced || now - g_left > kWaitResult) end_battle(left ? "retour sur la carte" : "boucle de combat detruite");
    }

    if (const uint32_t created = g_created.exchange(0)) {
        if (g_object) end_battle("nouveau combat");
        g_object = created;
        g_battle = requested_battle();
        g_result = 0;
        g_announced = 0;
        g_left = 0;
        g_battle_map = map; // la carte du combat est déjà chargée quand la boucle est créée
        g_victories_at_start = menu_watch_victories();
        g_defeats_at_start = menu_watch_defeats();
        fighters_reset();
        log("combat : debut, objet 0x%08x, combat 0x%08x -> YW3_EVENT_BATTLE_START", created, g_battle.load());
        runtime_fire(YW3_EVENT_BATTLE_START, {}, g_battle);
    }
    if (g_object && !g_left) fighters_tick(); // YW3_EVENT_FIGHTER_JOIN / FIGHTER_KO
}

int api_battle_current(Yw3BattleState *out) {
    const uint32_t obj = g_object;
    if (out) {
        std::memset(out, 0, sizeof *out);
        out->active = obj != 0;
        out->battle = g_battle;
        out->object = obj;
        out->result = obj ? 0 : g_result.load();
    }
    return obj != 0;
}
