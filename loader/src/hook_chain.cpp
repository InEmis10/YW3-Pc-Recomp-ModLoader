#include "hook_chain.h"
#include "logger.h"
#include "MinHook.h"

#include <algorithm>
#include <iterator>
#include <map>
#include <mutex>
#include <vector>

namespace {

struct Link {
    std::string owner;   // mod qui a posé ce détour
    uint32_t arm = 0;
    void *target = nullptr;      // fonction du jeu
    void *installed_on = nullptr; // fonction réellement détournée : celle du jeu, ou le détour précédent
    void *detour = nullptr;
};

std::mutex g_mutex;
bool g_ready = false;
std::string g_owner = "?";
std::map<void *, void *> g_top;   // fonction du jeu -> détour le plus extérieur (celui que le jeu appelle)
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
    auto *target = reinterpret_cast<void *>(target_fn);
    auto *detour = reinterpret_cast<void *>(detour_fn);

    const auto top = g_top.find(target);
    void *on = top == g_top.end() ? target : top->second;

    // un même détour utilisé pour deux fonctions : le détourner changerait aussi l'autre fonction
    const auto shared = std::count_if(g_top.begin(), g_top.end(), [&](const auto &e) { return e.second == on; });
    if (on != target && shared > 1) {
        log("hook 0x%08x refuse (%s) : le detour precedent sert aussi a une autre fonction", arm, who);
        return 0;
    }

    void *trampoline = nullptr;
    MH_STATUS st = MH_CreateHook(on, detour, &trampoline);
    if (st != MH_OK) {
        log("hook 0x%08x refuse (%s) : %s", arm, who, MH_StatusToString(st));
        return 0;
    }
    *original = reinterpret_cast<RecompFn>(trampoline); // avant l'activation : le jeu peut déjà appeler
    st = MH_EnableHook(on);
    if (st != MH_OK) {
        log("hook 0x%08x refuse (%s) : %s", arm, who, MH_StatusToString(st));
        MH_RemoveHook(on);
        *original = nullptr;
        return 0;
    }

    g_links.push_back({g_owner, arm, target, on, detour});
    g_top[target] = detour;
    const int n = count_on(target);
    if (n == 1) log("hook 0x%08x pose (%s)", arm, who);
    else log("hook 0x%08x pose (%s), enchaine : %d mods sur cette fonction", arm, who, n);
    return 1;
}

void hooks_undo(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    for (auto it = g_links.rbegin(); it != g_links.rend();) {
        if (it->owner != mod) { ++it; continue; }
        const Link l = *it;
        if (g_top[l.target] != l.detour) { // un autre mod s'est enchaîné après : on ne peut pas le retirer
            log("hook 0x%08x (%s) : impossible a retirer, un autre mod s'est enchaine apres", l.arm, mod.c_str());
            ++it;
            continue;
        }
        MH_DisableHook(l.installed_on);
        MH_RemoveHook(l.installed_on);
        if (l.installed_on == l.target) g_top.erase(l.target);
        else g_top[l.target] = l.installed_on; // le détour précédent redevient le plus extérieur
        log("hook 0x%08x (%s) retire", l.arm, mod.c_str());
        it = std::vector<Link>::reverse_iterator(g_links.erase(std::next(it).base()));
    }
}
