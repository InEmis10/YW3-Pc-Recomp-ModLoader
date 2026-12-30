#include "mod_runtime.h"
#include "mod_settings.h"
#include "triggers.h"
#include "fighters.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "safe_call.h"
#include "logger.h"

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <deque>
#include <map>
#include <mutex>

namespace {

constexpr size_t kLogLines = 200; // lignes gardées par mod pour l'onglet « Journal »

struct Callback {
    std::string mod;
    Yw3EventFn fn;
    void *user;
};

struct Mod {
    std::string id;
    std::filesystem::path dir;
    std::deque<std::string> log;
    std::string fault; // plantage pendant la partie ("" : aucun)
};

std::mutex g_mutex;
std::map<HMODULE, std::string> g_by_module;
std::map<std::string, Mod> g_mods;
std::vector<Callback> g_callbacks[YW3_EVENT_COUNT];

thread_local uint32_t t_event_value = 0;

struct Call {
    Yw3EventFn fn;
    void *user;
};
void run_call(void *p) {
    auto *c = static_cast<Call *>(p);
    c->fn(c->user);
}

void add_log_line(const std::string &id, const std::string &line) {
    auto &lines = g_mods[id].log;
    lines.emplace_back(line);
    if (lines.size() > kLogLines) lines.pop_front();
}

} // namespace

void runtime_register(void *module, const std::string &id, const std::filesystem::path &dir) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_by_module[static_cast<HMODULE>(module)] = id;
    Mod &m = g_mods[id];
    m.id = id;
    m.dir = dir;
}

std::string runtime_caller(void *address) {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            static_cast<LPCWSTR>(address), &module))
        return {};
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_by_module.find(module);
    return it == g_by_module.end() ? std::string() : it->second;
}

std::filesystem::path runtime_dir(const std::string &id) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(id);
    return it == g_mods.end() ? std::filesystem::path() : it->second.dir;
}

void runtime_forget(const std::string &id) {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto &list : g_callbacks)
            std::erase_if(list, [&](const Callback &c) { return c.mod == id; });
        std::erase_if(g_by_module, [&](const auto &e) { return e.second == id; });
    }
    // un mod refusé après son initialisation : sa DLL s'en va, rien ne doit plus l'appeler
    game_thread_forget(id);
    triggers_forget(id);
    fighters_forget(id);
    settings_forget(id);
}

std::vector<std::string> runtime_log_lines(const std::string &id) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(id);
    if (it == g_mods.end()) return {};
    return {it->second.log.begin(), it->second.log.end()};
}

void runtime_call(const std::string &mod, Yw3EventFn fn, void *user) {
    Call call{fn, user};
    std::string error;
    if (!safe_run(run_call, &call, error)) runtime_crashed(mod, error);
}

void runtime_fire(int event, const std::string &only, uint32_t value) {
    if (event < 0 || event >= YW3_EVENT_COUNT) return;
    std::vector<Callback> list;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        list = g_callbacks[event]; // copie : un rappel peut en déclarer un autre
    }
    const uint32_t outer = t_event_value; // un rappel peut déclencher un autre événement
    for (const Callback &c : list) {
        if (!only.empty() && c.mod != only) continue;
        {
            std::lock_guard<std::mutex> lock(g_mutex); // coupé par un rappel précédent ?
            const auto it = g_mods.find(c.mod);
            if (it != g_mods.end() && !it->second.fault.empty()) continue;
        }
        t_event_value = value;
        runtime_call(c.mod, c.fn, c.user);
    }
    t_event_value = outer;
}

void runtime_crashed(const std::string &id, const std::string &error) {
    log("[%s] PLANTAGE : %s ; mod coupe jusqu'au prochain lancement", id.c_str(), error.c_str());
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        const auto it = g_mods.find(id);
        if (it == g_mods.end()) return; // pas un mod (le chargeur lui-même) : journal seulement
        if (!it->second.fault.empty()) return; // déjà coupé
        it->second.fault = error;
        add_log_line(id, "PLANTAGE : " + error);
        for (auto &list : g_callbacks)
            std::erase_if(list, [&](const Callback &c) { return c.mod == id; });
    }
    game_thread_forget(id);
    triggers_forget(id);
    fighters_forget(id);
    hooks_disable(id);
}

std::string runtime_fault(const std::string &id) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(id);
    return it == g_mods.end() ? std::string() : it->second.fault;
}

uint32_t api_event_value() { return t_event_value; }

// Appelées par les mods : l'adresse de retour dit lequel. noinline : l'adresse doit être celle du
// mod, pas celle d'une fonction du chargeur dans laquelle on aurait été recopié.
__attribute__((noinline)) void api_log(const char *fmt, ...) {
    const std::string id = runtime_caller(__builtin_return_address(0));
    char line[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(line, sizeof line, fmt ? fmt : "", ap);
    va_end(ap);
    log("[%s] %s", id.empty() ? "?" : id.c_str(), line);
    if (id.empty()) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    add_log_line(id, line);
}

__attribute__((noinline)) int api_on(int event, Yw3EventFn fn, void *user) {
    const std::string id = runtime_caller(__builtin_return_address(0));
    if (event < 0 || event >= YW3_EVENT_COUNT || !fn) {
        log("[%s] on(%d) refuse : evenement inconnu ou rappel nul", id.empty() ? "?" : id.c_str(), event);
        return 0;
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    g_callbacks[event].push_back({id, fn, user});
    return 1;
}

__attribute__((noinline)) const char *api_mod_id() {
    const std::string id = runtime_caller(__builtin_return_address(0));
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(id);
    return it == g_mods.end() ? "" : it->second.id.c_str(); // chaîne stable : g_mods n'efface rien
}
