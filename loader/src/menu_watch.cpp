#include "menu_watch.h"
#include "pe_patch.h"
#include "logger.h"
#include "assets/rom_assets.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <mutex>
#include <set>
#include <string>
#include <system_error>
#include <vector>

namespace {

constexpr const char *kCrt = "api-ms-win-crt-stdio-l1-1-0.dll"; // CRT universelle, importée par Engine.exe

using FopenFn = FILE *(*)(const char *, const char *);
using WfopenFn = FILE *(*)(const wchar_t *, const wchar_t *);
using FreadFn = size_t (*)(void *, size_t, size_t, FILE *);
using FcloseFn = int (*)(FILE *);
using FsopenFn = FILE *(*)(const char *, const char *, int);
using WfsopenFn = FILE *(*)(const wchar_t *, const wchar_t *, int);
using FgetcFn = int (*)(FILE *);
FsopenFn real_fsopen = nullptr;
WfsopenFn real_wfsopen = nullptr;
FgetcFn real_fgetc = nullptr;
FopenFn real_fopen = nullptr;
WfopenFn real_wfopen = nullptr;
FreadFn real_fread = nullptr;
FcloseFn real_fclose = nullptr;

std::mutex g_mutex;
std::set<FILE *> g_rom_files;       // les FILE* de l'Engine ouverts sur la ROM
std::vector<RomEntry> g_menus;      // data/menu/*, triés par position
std::set<std::string> g_seen;       // archives déjà signalées dans le journal
bool g_menus_loaded = false;
std::filesystem::path g_rom;

std::atomic<bool> g_active{false};
std::atomic<bool> g_title{false};

std::string base_name(const std::string &path) {
    const size_t s = path.rfind('/');
    return s == std::string::npos ? path : path.substr(s + 1);
}

// Appelé à chaque ouverture : retient le FILE* s'il s'agit de la ROM.
void on_open(FILE *f, const std::filesystem::path &path) {
    if (!f) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_menus_loaded) {
        g_menus_loaded = true;
        g_rom = rom_location();
        if (rom_list("data/menu/", g_menus)) {
            std::sort(g_menus.begin(), g_menus.end(),
                      [](const RomEntry &a, const RomEntry &b) { return a.offset < b.offset; });
        }
        log("menu : %zu fichiers de menu reperes dans la ROM", g_menus.size());
    }
    std::error_code ec;
    if (g_rom.empty() || !std::filesystem::equivalent(path, g_rom, ec)) return;
    g_rom_files.insert(f);
    if (!g_active.exchange(true)) log("menu : l'Engine a ouvert la ROM, detection de l'ecran titre active");
}

// Appelé avant chaque lecture dans la ROM : le fichier de menu à cette position, s'il y en a un.
void on_read(FILE *f) {
    const long long pos = _ftelli64(f); // même CRT (ucrtbase) que l'Engine : FILE* compatibles
    if (pos < 0) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    auto it = std::upper_bound(g_menus.begin(), g_menus.end(), static_cast<uint64_t>(pos),
                               [](uint64_t p, const RomEntry &e) { return p < e.offset; });
    if (it == g_menus.begin()) return;
    --it;
    if (static_cast<uint64_t>(pos) >= it->offset + it->size) return;

    const std::string name = base_name(it->path);
    const bool title = name.rfind("title_", 0) == 0;
    const bool common = name.find("_cmn") != std::string::npos || name.rfind("win", 0) == 0;
    if (g_seen.insert(it->path).second) log("menu : lecture de %s", it->path.c_str());
    if (title) {
        // pas seulement la première fois : sert à voir si le jeu relit l'écran titre en y revenant
        if (!g_title.exchange(true)) log("menu : ecran titre (%s)", name.c_str());
    } else if (!common) {
        if (g_title.exchange(false)) log("menu : sortie de l'ecran titre (%s)", name.c_str());
    }
}

bool is_rom(FILE *f) {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_rom_files.count(f) != 0;
}

FILE *my_fopen(const char *path, const char *mode) {
    FILE *f = real_fopen(path, mode);
    if (f && path) on_open(f, std::filesystem::path(std::string(path))); // fopen : page de code ANSI, comme path(string)
    return f;
}

FILE *my_wfopen(const wchar_t *path, const wchar_t *mode) {
    FILE *f = real_wfopen(path, mode);
    if (f && path) on_open(f, std::filesystem::path(path));
    return f;
}

size_t my_fread(void *buf, size_t size, size_t count, FILE *f) {
    if (f && g_active.load(std::memory_order_relaxed) && is_rom(f)) on_read(f);
    return real_fread(buf, size, count, f);
}

// std::ifstream (MSVCP140) : _wfsopen / _fsopen pour ouvrir, fread / fgetc pour lire.
FILE *my_fsopen(const char *path, const char *mode, int share) {
    FILE *f = real_fsopen(path, mode, share);
    if (f && path) on_open(f, std::filesystem::path(std::string(path)));
    return f;
}

FILE *my_wfsopen(const wchar_t *path, const wchar_t *mode, int share) {
    FILE *f = real_wfsopen(path, mode, share);
    if (f && path) on_open(f, std::filesystem::path(path));
    return f;
}

int my_fgetc(FILE *f) {
    if (f && g_active.load(std::memory_order_relaxed) && is_rom(f)) on_read(f);
    return real_fgetc(f);
}

int my_fclose(FILE *f) {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_rom_files.erase(f);
    }
    return real_fclose(f);
}

template <class F> bool hook(void *module, const char *func, F mine, F &real) {
    return patch_import_in(module, kCrt, func, reinterpret_cast<void *>(mine), reinterpret_cast<void **>(&real));
}

// Les fonctions de la CRT importées par un module : Engine.exe (appels directs) et MSVCP140.dll
// (std::ifstream, avec lequel l'Engine lit la ROM). Toutes pointent vers la même CRT (ucrtbase).
int hook_module(void *module) {
    int n = 0;
    n += hook(module, "fopen", &my_fopen, real_fopen);
    n += hook(module, "_wfopen", &my_wfopen, real_wfopen);
    n += hook(module, "_fsopen", &my_fsopen, real_fsopen);
    n += hook(module, "_wfsopen", &my_wfsopen, real_wfsopen);
    n += hook(module, "fread", &my_fread, real_fread);
    n += hook(module, "fgetc", &my_fgetc, real_fgetc);
    n += hook(module, "fclose", &my_fclose, real_fclose);
    return n;
}

} // namespace

bool menu_watch_install() {
    const int engine = hook_module(GetModuleHandleW(nullptr));
    const int msvcp = hook_module(GetModuleHandleW(L"MSVCP140.dll"));
    log("menu : %d fonctions de fichier interceptees dans Engine.exe, %d dans MSVCP140.dll", engine, msvcp);
    return engine + msvcp > 0;
}

bool menu_watch_on_title() { return g_title.load(); }

bool menu_watch_active() { return g_active.load(); }
