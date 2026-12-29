#include "hook_chain.h"
#include "game_thread.h"
#include "logger.h"
#include "mod_runtime.h"
#include "safe_call.h"
#include "MinHook.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <iterator>
#include <map>
#include <mutex>
#include <utility>
#include <vector>

namespace {

// --- relais : une fonction par détour posé ---------------------------------------------------------
constexpr size_t kSlots = 256; // détours posés au plus, tous mods confondus

struct Slot {
    std::string owner;
    uint32_t arm = 0;
    RecompFn detour = nullptr;   // le détour du mod
    RecompFn original = nullptr; // ce que le détour appelle pour continuer (trampoline MinHook)
    bool guarded = true;         // false : détour du chargeur lui-même (il enveloppe parfois toute
                                 // l'image du jeu : un vrai plantage du jeu doit rester un plantage)
    std::atomic<bool> dead{false};
};
Slot g_slots[kSlots];
size_t g_slot_count = 0; // sous g_mutex

struct DetourCall {
    RecompFn fn;
    Ctx *ctx;
};
void run_detour(void *p) {
    auto *d = static_cast<DetourCall *>(p);
    d->fn(d->ctx);
}

void detour_crashed(Slot &s, const std::string &error) {
    s.dead = true;
    log("hook 0x%08x (%s) : %s ; detour coupe, la fonction d'origine prend le relais", s.arm, s.owner.c_str(),
        error.c_str());
    char what[32];
    std::snprintf(what, sizeof what, "detour 0x%08x : ", s.arm);
    runtime_crashed(s.owner, what + error);
}

template <size_t N> void relay(Ctx *ctx) {
    Slot &s = g_slots[N];
    if (!s.guarded) {
        GameCtxScope scope(ctx);
        s.detour(ctx);
        return;
    }
    if (!s.dead.load(std::memory_order_relaxed)) {
        const Ctx saved = *ctx; // pour repartir proprement si le détour plante en cours de route
        DetourCall call{s.detour, ctx};
        std::string error;
        bool ok;
        {
            GameCtxScope scope(ctx);
            ok = safe_run(run_detour, &call, error);
        }
        if (ok) return;
        *ctx = saved;
        detour_crashed(s, error);
    }
    s.original(ctx);
}

template <size_t... I> constexpr std::array<RecompFn, sizeof...(I)> make_relays(std::index_sequence<I...>) {
    return {&relay<I>...};
}
constexpr std::array<RecompFn, kSlots> g_relays = make_relays(std::make_index_sequence<kSlots>{});

// --- chaîne ------------------------------------------------------------------------------------------
struct Link {
    std::string owner;   // mod qui a posé ce détour
    uint32_t arm = 0;
    void *target = nullptr;       // fonction du jeu
    void *installed_on = nullptr; // fonction réellement détournée : celle du jeu, ou le relais précédent
    void *detour = nullptr;       // relais posé par MinHook
    size_t slot = 0;
};

constexpr const char *kLoaderOwner = "yw3_modloader"; // voir game_thread.cpp

std::mutex g_mutex;
bool g_ready = false;
std::string g_owner = "?";
std::map<void *, void *> g_top;   // fonction du jeu -> relais le plus extérieur (celui que le jeu appelle)
std::vector<Link> g_links;        // dans l'ordre de pose

int count_on(void *target) {
    return static_cast<int>(std::count_if(g_links.begin(), g_links.end(), [&](const Link &l) { return l.target == target; }));
}

} // namespace

bool hooks_init() {
    std::lock_guard<std::mutex> lock(g_mutex);
    const MH_STATUS st = MH_Initialize();
    g_ready = st == MH_OK || st == MH_ERROR_ALREADY_INITIALIZED;
    if (!g_ready) log("MinHook : %s, api->hook desactive", MH_StatusToString(st));
    return g_ready;
}

void hooks_set_owner(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_owner = mod;
}

int hooks_add(uint32_t arm, RecompFn target_fn, RecompFn detour_fn, RecompFn *original) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const char *who = g_owner.c_str();
    if (!g_ready) {
        log("hook 0x%08x refuse (%s) : MinHook n'est pas initialise", arm, who);
        return 0;
    }
    if (g_slot_count >= kSlots) {
        log("hook 0x%08x refuse (%s) : plus de %zu detours poses", arm, who, kSlots);
        return 0;
    }
    auto *target = reinterpret_cast<void *>(target_fn);
    const auto top = g_top.find(target);
    void *on = top == g_top.end() ? target : top->second; // chaque relais est unique : jamais partagé

    const size_t n = g_slot_count;
    Slot &slot = g_slots[n];
    auto *relay_fn = reinterpret_cast<void *>(g_relays[n]);

    void *trampoline = nullptr;
    MH_STATUS st = MH_CreateHook(on, relay_fn, &trampoline);
    if (st != MH_OK) {
        log("hook 0x%08x refuse (%s) : %s", arm, who, MH_StatusToString(st));
        return 0;
    }
    // tout est prêt avant l'activation : le jeu peut appeler le relais tout de suite
    slot.owner = g_owner;
    slot.arm = arm;
    slot.detour = detour_fn;
    slot.original = reinterpret_cast<RecompFn>(trampoline);
    slot.guarded = g_owner != kLoaderOwner;
    slot.dead = false;
    *original = slot.original;
    st = MH_EnableHook(on);
    if (st != MH_OK) {
        log("hook 0x%08x refuse (%s) : %s", arm, who, MH_StatusToString(st));
        MH_RemoveHook(on);
        *original = nullptr;
        return 0;
    }
    ++g_slot_count; // un emplacement n'est jamais réutilisé : un relais peut encore tourner

    g_links.push_back({g_owner, arm, target, on, relay_fn, n});
    g_top[target] = relay_fn;
    const int count = count_on(target);
    if (count == 1) log("hook 0x%08x pose (%s)", arm, who);
    else log("hook 0x%08x pose (%s), enchaine : %d mods sur cette fonction", arm, who, count);
    return 1;
}

void hooks_undo(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    for (auto it = g_links.rbegin(); it != g_links.rend();) {
        if (it->owner != mod) { ++it; continue; }
        const Link l = *it;
        g_slots[l.slot].dead = true;
        if (g_top[l.target] != l.detour) { // un autre mod s'est enchaîné après : on ne peut que le couper
            log("hook 0x%08x (%s) : coupe (un autre mod s'est enchaine apres, impossible de le retirer)", l.arm,
                mod.c_str());
            ++it;
            continue;
        }
        MH_DisableHook(l.installed_on);
        MH_RemoveHook(l.installed_on);
        if (l.installed_on == l.target) g_top.erase(l.target);
        else g_top[l.target] = l.installed_on; // le relais précédent redevient le plus extérieur
        log("hook 0x%08x (%s) retire", l.arm, mod.c_str());
        it = std::vector<Link>::reverse_iterator(g_links.erase(std::next(it).base()));
    }
}

void hooks_disable(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    for (const Link &l : g_links)
        if (l.owner == mod && !g_slots[l.slot].dead.exchange(true)) log("hook 0x%08x (%s) coupe", l.arm, mod.c_str());
}
