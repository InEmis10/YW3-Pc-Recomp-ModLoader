#include "logger.h"

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <string>

namespace {

std::mutex g_mutex;
HANDLE g_file = INVALID_HANDLE_VALUE;
std::string g_who = "?";
bool g_ready = false; // fichier ouvert (ou ouverture tentée)

// Data\mods\yw3_modloader.log à côté de l'exe du processus (Engine.exe ou YW3Mods.exe, même dossier)
std::filesystem::path default_path() {
    wchar_t buf[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, buf, MAX_PATH);
    const std::filesystem::path exe(std::wstring(buf, n));
    return exe.parent_path() / L"Data" / L"mods" / L"yw3_modloader.log";
}

// À appeler avec g_mutex tenu.
void open_locked(std::filesystem::path file, bool truncate) {
    if (g_file != INVALID_HANDLE_VALUE) CloseHandle(g_file);
    g_file = INVALID_HANDLE_VALUE;
    g_ready = true;
    if (file.empty()) file = default_path();

    std::error_code ec;
    std::filesystem::create_directories(file.parent_path(), ec);
    constexpr DWORD kShare = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE; // l'autre processus écrit aussi

    if (truncate) { // vider, puis rouvrir en ajout : on n'écrit jamais à une position fixe
        HANDLE h = CreateFileW(file.c_str(), GENERIC_WRITE, kShare, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    }
    // FILE_APPEND_DATA seul : chaque WriteFile va à la fin du fichier, d'un seul bloc (pas de mélange
    // entre deux lignes écrites en même temps par le lanceur et le chargeur)
    g_file = CreateFileW(file.c_str(), FILE_APPEND_DATA, kShare, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
}

} // namespace

void log_init(const char *who, const std::filesystem::path &file, bool truncate) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_who = who && *who ? who : "?";
    open_locked(file, truncate);
}

void log(const char *fmt, ...) {
    char msg[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(msg, sizeof msg, fmt ? fmt : "", ap);
    va_end(ap);

    SYSTEMTIME t;
    GetLocalTime(&t);

    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_ready) open_locked({}, false);

    char line[1200];
    int n = std::snprintf(line, sizeof line, "%02u:%02u:%02u.%03u [%s] %s\r\n", t.wHour, t.wMinute, t.wSecond,
                          t.wMilliseconds, g_who.c_str(), msg);
    if (n < 0) return;
    if (n >= static_cast<int>(sizeof line)) { // ligne coupée : on garde la fin de ligne
        n = static_cast<int>(sizeof line) - 1;
        line[n - 2] = '\r', line[n - 1] = '\n';
    }

    if (g_file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        WriteFile(g_file, line, static_cast<DWORD>(n), &written, nullptr);
    }
    // console du lanceur (le chargeur hérite de sa sortie d'erreur), sans le \r
    std::fwrite(line, 1, static_cast<size_t>(n - 2), stderr);
    std::fputc('\n', stderr);
    std::fflush(stderr);
}
