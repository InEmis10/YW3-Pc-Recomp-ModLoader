#include "game_thread.h"
#include "hook_chain.h"
#include "logger.h"
#include "mod_runtime.h"
#include "placement_run.h"
#include "save_ext.h"
#include "script.h"
#include "battle.h"
#include "triggers.h"
#include "data_overlay.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <map>
#include <mutex>
#include <thread>
#include <vector>

namespace {

// Adresses du jeu (voir aussi yw3_addrs_user.h)
//
// Tick : la boucle principale (f_001042e4) appelle f_0010b654 une fois par tour, mais cette fonction
// minuscule est dans le même fichier C que la boucle : le compilateur l'a intégrée, son détour ne se
// déclenche jamais (constaté en jeu). On détourne donc f_001154c0, dans un autre fichier C (elle ne
// peut pas être intégrée). La boucle l'appelle deux fois par tour : on ne garde que l'appel dont le
// retour est 0x001043a8 (le code recompilé remplit lr avant chaque appel direct).
constexpr uint32_t kLoopCheck = 0x001154c0;    // (objet 0x0092b028) -> état ; 2 appels par tour
constexpr uint32_t kLoopCheckLr = 0x001043a8;  // retour du second appel, après l'image
constexpr uint32_t kSaveLoad = 0x007614dc;     // (objet, nom du fichier "game1.yw") : lecture d'une partie
constexpr uint32_t kSaveWrite = 0x007618ac;    // (objet, numéro) : écriture d'une partie

thread_local Ctx *t_ctx = nullptr;
// Octets réservés sous la pile ARM de t_ctx par api_game_scratch ; remis à zéro à chaque portée
// (tick, tâche, détour, game_call), donc la zone ne vit que jusqu'à la fin du rappel du mod.
thread_local uint32_t t_scratch = 0;
constexpr uint32_t kScratchMax = 16 * 1024;
std::atomic<DWORD> g_game_thread{0};
RecompFn (*g_find)(uint32_t) = nullptr;
uint8_t *g_mem = nullptr;

RecompFn g_loop_original = nullptr;
RecompFn g_save_load_original = nullptr;
RecompFn g_save_write_original = nullptr;

// --- tâches et minuteurs ------------------------------------------------------------------------
struct Task {
    std::string mod;
    Yw3EventFn fn;
    void *user;
};
struct Timer {
    int id;
    std::string mod;
    uint64_t due;    // GetTickCount64
    uint32_t period; // 0 : une seule fois
    Yw3EventFn fn;
    void *user;
};

std::mutex g_mutex;
std::vector<Task> g_tasks;
std::vector<std::function<void()>> g_posts; // travail du chargeur (game_thread_post)
std::vector<Timer> g_timers;
int g_next_timer = 1;

// --- sauvegardes écrites (dossier surveillé) --------------------------------------------------------
std::mutex g_save_mutex;
std::map<int, uint64_t> g_save_pending; // numéro de partie -> dernière écriture vue

// "00040000001d6900\save\game1.yw" -> 1 ; -1 si ce n'est pas un fichier de partie
int slot_of(const std::wstring &rel) {
    const size_t cut = rel.find_last_of(L"\\/");
    const std::wstring name = cut == std::wstring::npos ? rel : rel.substr(cut + 1);
    const std::wstring dir = cut == std::wstring::npos ? L"" : rel.substr(0, cut);
    if (dir.size() < 4 || _wcsicmp(dir.c_str() + dir.size() - 4, L"save") != 0) return -1;
    if (name.size() < 8 || _wcsnicmp(name.c_str(), L"game", 4) != 0) return -1;
    if (_wcsicmp(name.c_str() + name.size() - 3, L".yw") != 0) return -1;
    int slot = 0;
    for (size_t i = 4; i + 3 < name.size(); ++i) {
        if (name[i] < L'0' || name[i] > L'9') return -1;
        slot = slot * 10 + (name[i] - L'0');
    }
    return slot;
}

void watch_saves() {
    HANDLE dir = CreateFileW(L"Data\\games", FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                             nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (dir == INVALID_HANDLE_VALUE) {
        log("sauvegardes : Data\\games introuvable, YW3_EVENT_SAVE_WRITTEN desactive");
        return;
    }
    log("sauvegardes : surveillance de Data\\games");
    alignas(DWORD) BYTE buffer[16 * 1024];
    DWORD got = 0;
    while (ReadDirectoryChangesW(dir, buffer, sizeof buffer, TRUE,
                                 FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE,
                                 &got, nullptr, nullptr)) {
        if (!got) continue; // trop de changements d'un coup : on ne sait pas lesquels, tant pis
        for (auto *n = reinterpret_cast<FILE_NOTIFY_INFORMATION *>(buffer);;) {
            const std::wstring rel(n->FileName, n->FileNameLength / sizeof(WCHAR));
            const int slot = slot_of(rel);
            if (slot >= 0 && n->Action != FILE_ACTION_REMOVED && n->Action != FILE_ACTION_RENAMED_OLD_NAME) {
                std::lock_guard<std::mutex> lock(g_save_mutex);
                g_save_pending[slot] = GetTickCount64();
            }
            if (!n->NextEntryOffset) break;
            n = reinterpret_cast<FILE_NOTIFY_INFORMATION *>(reinterpret_cast<BYTE *>(n) + n->NextEntryOffset);
        }
    }
    CloseHandle(dir);
}

// Une écriture se fait en plusieurs morceaux : on attend 400 ms de calme avant de prévenir.
void fire_saves_written(uint64_t now) {
    std::vector<int> done;
    {
        std::lock_guard<std::mutex> lock(g_save_mutex);
        for (auto it = g_save_pending.begin(); it != g_save_pending.end();)
            if (now - it->second >= 400) {
                done.push_back(it->first);
                it = g_save_pending.erase(it);
            } else {
                ++it;
            }
    }
    for (int slot : done) {
        log("sauvegarde : partie %d ecrite", slot);
        placement_save_written(slot);
        save_ext_written(slot);
        runtime_fire(YW3_EVENT_SAVE_WRITTEN, {}, static_cast<uint32_t>(slot));
    }
}

void run_posts() {
    std::vector<std::function<void()>> due;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        due.swap(g_posts);
    }
    for (auto &work : due) {
        GameCtxScope scope(t_ctx); // zone game_scratch neuve pour chaque travail
        work();
    }
}

void run_tasks_and_timers(uint64_t now) {
    std::vector<Task> due;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        due.swap(g_tasks);
        for (auto it = g_timers.begin(); it != g_timers.end();) {
            if (now < it->due) { ++it; continue; }
            due.push_back({it->mod, it->fn, it->user});
            if (it->period) {
                it->due = now + it->period;
                ++it;
            } else {
                it = g_timers.erase(it);
            }
        }
    }
    for (const Task &t : due) runtime_call(t.mod, t.fn, t.user);
}

// --- détours du chargeur ---------------------------------------------------------------------------
void loop_detour(Ctx *ctx) {
    const uint32_t lr = ctx->r[14];
    g_loop_original(ctx);
    if (lr != kLoopCheckLr) return; // l'autre appel de la boucle, ou un autre appelant
    static bool first = true;
    if (first) {
        first = false;
        log("thread du jeu : premier tick (YW3_EVENT_GAME_TICK actif)");
    }
    g_game_thread = GetCurrentThreadId();
    // t_ctx = ctx : déjà fait par le relais de hook_chain
    const uint64_t now = GetTickCount64();
    script_tick();
    battle_tick();
    triggers_tick();
    placement_tick();
    save_ext_tick();
    data_overlay_tick();
    run_posts();
    run_tasks_and_timers(now);
    fire_saves_written(now);
    runtime_fire(YW3_EVENT_GAME_TICK);
}

// "game1.yw" (ou ".../game1.yw") dans la mémoire du jeu -> 1 ; 0 si illisible
int slot_from_name(uint32_t addr) {
    if (!addr || addr >= 0x10000000u) return 0;
    char name[64] = {};
    std::memcpy(name, g_mem + addr, sizeof name - 1);
    const char *g = std::strstr(name, "game");
    unsigned slot = 0;
    return g && std::sscanf(g, "game%u", &slot) == 1 ? static_cast<int>(slot) : 0;
}

void save_load_detour(Ctx *ctx) {
    const int slot = slot_from_name(ctx->r[1]); // à l'entrée : r1 = nom du fichier
    g_save_load_original(ctx);
    log("sauvegarde : partie %d lue (f_%08x, lr 0x%08x) -> YW3_EVENT_SAVE_LOADED", slot, kSaveLoad, ctx->r[14]);
    if (!ctx->r[0]) log("sauvegarde : le jeu n'a pas pu lire la partie %d", slot);
    else save_ext_loaded(slot);
    placement_save_loaded(slot);
    runtime_fire(YW3_EVENT_SAVE_LOADED, {}, static_cast<uint32_t>(slot));
}

void save_write_detour(Ctx *ctx) {
    log("sauvegarde : f_%08x appelee (partie %d, lr 0x%08x)", kSaveWrite, static_cast<int8_t>(ctx->r[1]), ctx->r[14]);
    save_ext_before_write();
    g_save_write_original(ctx);
    save_ext_after_write();
}

void hook(uint32_t addr, RecompFn detour, RecompFn *original, const char *what) {
    RecompFn target = g_find(addr);
    if (!target || !hooks_add(addr, target, detour, original)) log("chargeur : %s indisponible (0x%08x)", what, addr);
}

__attribute__((noinline)) std::string caller_of(void *address) {
    std::string id = runtime_caller(address);
    return id.empty() ? "?" : id;
}

int add_timer(const std::string &mod, uint32_t ms, uint32_t period, Yw3EventFn fn, void *user) {
    if (!fn) return 0;
    std::lock_guard<std::mutex> lock(g_mutex);
    const int id = g_next_timer++;
    g_timers.push_back({id, mod, GetTickCount64() + ms, period, fn, user});
    return id;
}

} // namespace

GameCtxScope::GameCtxScope(Ctx *ctx) : prev(t_ctx), prev_scratch(t_scratch) {
    t_ctx = ctx;
    t_scratch = 0;
}
GameCtxScope::~GameCtxScope() {
    t_ctx = prev;
    t_scratch = prev_scratch;
}
Ctx *game_ctx_current() { return t_ctx; }
uint8_t *game_mem() { return g_mem; }

void game_thread_install(RecompFn (*find)(uint32_t), uint8_t *mem) {
    g_find = find;
    g_mem = mem;
    hooks_set_owner("yw3_modloader");
    hook(kLoopCheck, loop_detour, &g_loop_original, "YW3_EVENT_GAME_TICK");
    hook(kSaveLoad, save_load_detour, &g_save_load_original, "YW3_EVENT_SAVE_LOADED");
    hook(kSaveWrite, save_write_detour, &g_save_write_original, "extensions de sauvegarde");
    hooks_set_owner("?");
    std::thread(watch_saves).detach(); // jusqu'à la fin du jeu
}

void game_thread_forget(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase_if(g_tasks, [&](const Task &t) { return t.mod == mod; });
    std::erase_if(g_timers, [&](const Timer &t) { return t.mod == mod; });
}

__attribute__((noinline)) uint32_t api_game_call(uint32_t arm_addr, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    Ctx *base = t_ctx;
    if (!base) {
        log("[%s] game_call 0x%08x refuse : hors du thread du jeu (utilise YW3_EVENT_GAME_TICK, run_on_game, "
            "un minuteur ou un detour)",
            caller_of(__builtin_return_address(0)).c_str(), arm_addr);
        return 0;
    }
    RecompFn fn = g_find ? g_find(arm_addr) : nullptr;
    if (!fn) {
        log("[%s] game_call 0x%08x : aucune fonction du jeu a cette adresse", caller_of(__builtin_return_address(0)).c_str(),
            arm_addr);
        return 0;
    }
    Ctx c = *base; // même pile ARM : la fonction appelée écrit sous r13, place libre à ce moment-là
    c.r[13] = (base->r[13] - t_scratch) & ~7u; // sous les zones de api_game_scratch
    c.r[0] = a0;
    c.r[1] = a1;
    c.r[2] = a2;
    c.r[3] = a3;
    {
        GameCtxScope scope(&c);
        fn(&c);
    }
    return c.r[0];
}

uint32_t game_call_stack(uint32_t arm_addr, const uint32_t (&args)[4], float s0, const uint32_t *stack, uint32_t count) {
    Ctx *base = t_ctx;
    RecompFn fn = base && g_mem && g_find ? g_find(arm_addr) : nullptr;
    if (!fn) {
        log("chargeur : appel de 0x%08x impossible", arm_addr);
        return 0;
    }
    Ctx c = *base;
    c.r[13] = (base->r[13] - t_scratch - count * 4) & ~7u;
    if (count) std::memcpy(g_mem + c.r[13], stack, count * 4);
    std::memcpy(c.r, args, sizeof args);
    std::memcpy(&c.s[0], &s0, sizeof s0);
    {
        GameCtxScope scope(&c);
        fn(&c);
    }
    return c.r[0];
}

// Zone de `size` octets (mise à zéro) dans la mémoire du jeu, sous la pile ARM : pour passer une
// structure ou une chaîne à game_call. Valable jusqu'à la fin du rappel en cours.
__attribute__((noinline)) uint32_t api_game_scratch(uint32_t size) {
    const std::string mod = caller_of(__builtin_return_address(0));
    if (!t_ctx || !g_mem) {
        log("[%s] game_scratch refuse : hors du thread du jeu", mod.c_str());
        return 0;
    }
    size = (size + 7u) & ~7u;
    if (size == 0 || size > kScratchMax || t_scratch + size > kScratchMax) {
        log("[%s] game_scratch(%u) refuse : %u octets au plus par rappel", mod.c_str(), size, kScratchMax);
        return 0;
    }
    t_scratch += size;
    const uint32_t addr = (t_ctx->r[13] & ~7u) - t_scratch;
    std::memset(g_mem + addr, 0, size);
    return addr;
}

void game_thread_post(std::function<void()> work) {
    if (!work) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    g_posts.push_back(std::move(work));
}

__attribute__((noinline)) int api_run_on_game(Yw3EventFn fn, void *user) {
    if (!fn) return 0;
    const std::string mod = caller_of(__builtin_return_address(0));
    std::lock_guard<std::mutex> lock(g_mutex);
    g_tasks.push_back({mod, fn, user});
    return 1;
}

__attribute__((noinline)) int api_after(uint32_t ms, Yw3EventFn fn, void *user) {
    return add_timer(caller_of(__builtin_return_address(0)), ms, 0, fn, user);
}

__attribute__((noinline)) int api_every(uint32_t ms, Yw3EventFn fn, void *user) {
    return add_timer(caller_of(__builtin_return_address(0)), ms, std::max<uint32_t>(ms, 1), fn, user);
}

__attribute__((noinline)) void api_cancel(int timer) {
    const std::string mod = caller_of(__builtin_return_address(0));
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase_if(g_timers, [&](const Timer &t) { return t.id == timer && t.mod == mod; });
}

int api_on_game_thread(void) { return t_ctx != nullptr; }
