#include "mod_runtime.h"
#include "mod_settings.h"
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
};

std::mutex g_mutex;
std::map<HMODULE, std::string> g_by_module;
std::map<std::string, Mod> g_mods;
std::vector<Callback> g_callbacks[YW3_EVENT_COUNT];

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
    settings_forget(id);
}

std::vector<std::string> runtime_log_lines(const std::string &id) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_mods.find(id);
    if (it == g_mods.end()) return {};
    return {it->second.log.begin(), it->second.log.end()};
}

void runtime_fire(int event, const std::string &only) {
    if (event < 0 || event >= YW3_EVENT_COUNT) return;
    std::vector<Callback> list;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        list = g_callbacks[event]; // copie : un rappel peut en déclarer un autre
    }
    for (const Callback &c : list)
        if (only.empty() || c.mod == only) c.fn(c.user);
}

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
    auto &lines = g_mods[id].log;
    lines.emplace_back(line);
    if (lines.size() > kLogLines) lines.pop_front();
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
