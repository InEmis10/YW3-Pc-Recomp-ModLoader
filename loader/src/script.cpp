#include "script.h"
#include "game_thread.h"
#include "logger.h"
#include "map_watch.h"
#include "mod_runtime.h"
#include "warp.h"

#include <windows.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

// Table {numéro, fonction} remplie par le jeu au démarrage (f_007fb114), 8 octets par entrée.
constexpr uint32_t kTable = 0x00933ddcu, kTableCount = 1678;

// Commandes utilisées par le chargeur lui-même (noms de XtractQuery, voir yw3_script.h).
constexpr uint32_t kCreateYokai = 15102;   // create_yokai(param, 2, 0, 1, 0, 0) -> poignée
constexpr uint32_t kSetYokaiLevel = 15300; // set_yokai_level(poignée, niveau)
constexpr uint32_t kLoadBattleEv = 13612;  // load_battle_ev(combat [, carte de combat])

constexpr uint16_t kInt = 1, kFloat = 3, kString = 8;
constexpr uint32_t kStateSize = 64; // état de l'interpréteur : vide

struct Arg {
    uint16_t type = kInt;
    uint32_t value = 0;
    std::string text; // type chaîne
};

bool on_game() { return game_ctx_current() != nullptr; }

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

uint32_t rd32(uint32_t addr) {
    uint32_t v = 0;
    if (uint8_t *mem = game_mem()) std::memcpy(&v, mem + addr, 4);
    return v;
}

uint32_t handler_of(uint32_t command) {
    if (!game_mem()) return 0;
    for (uint32_t i = 0; i < kTableCount; ++i)
        if (rd32(kTable + i * 8) == command) return rd32(kTable + i * 8 + 4);
    return 0;
}

// « iufsh » -> arguments ; false si une lettre est inconnue
bool read_args(const char *fmt, va_list ap, std::vector<Arg> &out) {
    for (const char *p = fmt ? fmt : ""; *p; ++p) {
        Arg a;
        switch (*p) {
        case 'i': a.value = static_cast<uint32_t>(va_arg(ap, int)); break;
        case 'u':
        case 'h': a.value = va_arg(ap, unsigned); break;
        case 'f': {
            const float f = static_cast<float>(va_arg(ap, double));
            a.type = kFloat;
            std::memcpy(&a.value, &f, 4);
            break;
        }
        case 's': {
            const char *s = va_arg(ap, const char *);
            a.type = kString;
            a.text = s ? s : "";
            break;
        }
        case ' ': continue;
        default: return false;
        }
        out.push_back(std::move(a));
    }
    return true;
}

// Dans le thread du jeu : prépare résultat, état, arguments et chaînes dans game_scratch, appelle.
int32_t call_now(const std::string &mod, uint32_t command, const std::vector<Arg> &args, bool *ok) {
    *ok = false;
    const uint32_t fn = handler_of(command);
    if (!fn) {
        log("[%s] script %u : commande inconnue (ou table pas encore remplie)", mod.c_str(), command);
        return 0;
    }
    uint32_t strings = 0;
    for (const Arg &a : args)
        if (a.type == kString) strings += static_cast<uint32_t>(a.text.size()) + 1;
    const uint32_t n = static_cast<uint32_t>(args.size());
    const uint32_t base = api_game_scratch(8 + kStateSize + 8 * (n ? n : 1) + strings);
    if (!base) return 0;
    uint8_t *mem = game_mem();
    const uint32_t result = base, state = base + 8, argv = state + kStateSize;
    uint32_t text = argv + 8 * (n ? n : 1);
    for (uint32_t i = 0; i < n; ++i) {
        const Arg &a = args[i];
        uint32_t value = a.value;
        if (a.type == kString) {
            std::memcpy(mem + text, a.text.c_str(), a.text.size() + 1);
            value = text;
            text += static_cast<uint32_t>(a.text.size()) + 1;
        }
        std::memcpy(mem + argv + i * 8, &a.type, 2);
        std::memcpy(mem + argv + i * 8 + 4, &value, 4);
    }
    api_game_call(fn, result, state, argv, n);
    *ok = true;
    return static_cast<int32_t>(rd32(result + 4));
}

std::string describe(const std::vector<Arg> &args) {
    std::string s;
    char buf[64];
    for (const Arg &a : args) {
        if (!s.empty()) s += ", ";
        if (a.type == kString) {
            s += '"' + a.text + '"';
        } else if (a.type == kFloat) {
            float f;
            std::memcpy(&f, &a.value, 4);
            std::snprintf(buf, sizeof buf, "%g", f);
            s += buf;
        } else {
            std::snprintf(buf, sizeof buf, a.value > 0xffff && a.value < 0xffff0000u ? "0x%08x" : "%d", a.value);
            s += buf;
        }
    }
    return s;
}

// --- combat demandé sur une autre carte : téléportation, puis combat à l'arrivée ---
std::mutex g_mutex;
uint32_t g_pending_battle = 0, g_pending_map = 0;
uint64_t g_arrived = 0;
std::string g_pending_mod;

void start_battle(const std::string &mod, uint32_t battle) {
    bool ok = false;
    const int32_t r = call_now(mod, kLoadBattleEv, {Arg{kInt, battle, {}}}, &ok);
    log("[%s] combat 0x%08x : %s (resultat %d)", mod.c_str(), battle, ok ? "demande" : "refuse", r);
}

} // namespace

uint32_t api_script_handler(uint32_t command) { return handler_of(command); }

__attribute__((noinline)) int32_t api_script_call(uint32_t command, const char *fmt, ...) {
    const std::string mod = caller_name(__builtin_return_address(0));
    std::vector<Arg> args;
    va_list ap;
    va_start(ap, fmt);
    const bool parsed = read_args(fmt, ap, args);
    va_end(ap);
    if (!parsed) {
        log("[%s] script %u : format d'arguments « %s » invalide (i, u, h, f, s)", mod.c_str(), command, fmt);
        return 0;
    }
    if (!on_game()) {
        log("[%s] script %u refuse : hors du thread du jeu (utiliser script_run)", mod.c_str(), command);
        return 0;
    }
    bool ok = false;
    return call_now(mod, command, args, &ok);
}

__attribute__((noinline)) void api_script_run(uint32_t command, const char *fmt, ...) {
    const std::string mod = caller_name(__builtin_return_address(0));
    std::vector<Arg> args;
    va_list ap;
    va_start(ap, fmt);
    const bool parsed = read_args(fmt, ap, args);
    va_end(ap);
    if (!parsed) {
        log("[%s] script %u : format d'arguments « %s » invalide (i, u, h, f, s)", mod.c_str(), command, fmt);
        return;
    }
    auto work = [mod, command, args] {
        bool ok = false;
        const int32_t r = call_now(mod, command, args, &ok);
        if (ok) log("[%s] script %u(%s) -> %d", mod.c_str(), command, describe(args).c_str(), r);
    };
    if (on_game()) work();
    else game_thread_post(work);
}

namespace {
int give_now(const std::string &mod, uint32_t yokai, uint32_t level) {
    bool ok = false;
    if (!api_map_id()) { // pas de partie chargée : le jeu s'arrêterait (pas de données du joueur)
        log("[%s] Yo-kai 0x%08x : pas de partie chargee, rien donne", mod.c_str(), yokai);
        return 0;
    }
    // comme AddPartyEx2 de prog_common : create_yokai(param, 2, 0, 1, 0, 0) puis set_yokai_level
    const std::vector<Arg> create = {{kInt, yokai, {}}, {kInt, 2, {}}, {kInt, 0, {}},
                                     {kInt, 1, {}},     {kInt, 0, {}}, {kInt, 0, {}}};
    const int32_t handle = call_now(mod, kCreateYokai, create, &ok);
    if (!ok || !handle) {
        log("[%s] Yo-kai 0x%08x refuse par le jeu (identifiant inconnu, ou equipe et boite pleines)", mod.c_str(), yokai);
        return 0;
    }
    if (level > 1) call_now(mod, kSetYokaiLevel, {{kInt, static_cast<uint32_t>(handle), {}}, {kInt, level, {}}}, &ok);
    log("[%s] Yo-kai 0x%08x ajoute (niveau %u, poignee 0x%08x)", mod.c_str(), yokai, level ? level : 1,
        static_cast<uint32_t>(handle));
    return 1;
}
} // namespace

__attribute__((noinline)) int api_yokai_give(uint32_t yokai, uint32_t level) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (level > 99) level = 99;
    if (!api_map_id()) { // le dire tout de suite, même hors du thread du jeu
        log("[%s] Yo-kai 0x%08x : pas de partie chargee, rien donne", mod.c_str(), yokai);
        return 0;
    }
    if (on_game()) return give_now(mod, yokai, level);
    game_thread_post([mod, yokai, level] { give_now(mod, yokai, level); });
    return 1;
}

__attribute__((noinline)) int api_battle_start(uint32_t battle, uint32_t map) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (map && map != api_map_id()) {
        if (!api_warp(map)) {
            log("[%s] combat 0x%08x : teleportation vers 0x%08x refusee", mod.c_str(), battle, map);
            return 0;
        }
        std::lock_guard<std::mutex> lock(g_mutex);
        g_pending_battle = battle;
        g_pending_map = map;
        g_pending_mod = mod;
        g_arrived = 0;
        log("[%s] combat 0x%08x : teleportation d'abord vers %s", mod.c_str(), battle,
            api_map_name(map) ? api_map_name(map) : "?");
        return 1;
    }
    if (on_game()) start_battle(mod, battle);
    else game_thread_post([mod, battle] { start_battle(mod, battle); });
    return 1;
}

void script_tick() {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_pending_battle) return;
    if (api_map_id() != g_pending_map) {
        g_arrived = 0;
        return;
    }
    const uint64_t now = GetTickCount64();
    if (!g_arrived) g_arrived = now;
    if (now - g_arrived < 1500) return; // laisser la carte finir de se charger
    const uint32_t battle = g_pending_battle;
    const std::string mod = g_pending_mod;
    g_pending_battle = 0;
    game_thread_post([mod, battle] { start_battle(mod, battle); });
}
