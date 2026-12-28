#include "gameLog.h"

#include <windows.h>
#include <chrono>
#include <cstdio>

namespace fs = std::filesystem;
using namespace std::chrono_literals;

GameLog::GameLog(fs::path logs_dir) : dir_(std::move(logs_dir)) {
    std::error_code ec;
    for (const auto &e : fs::directory_iterator(dir_, ec))
        before_.insert(e.path());
}

GameLog::~GameLog() { stop(); }

void GameLog::start() {
    if (!thread_.joinable()) thread_ = std::thread(&GameLog::run, this);
}

void GameLog::stop() {
    game_closed_ = true;
    if (thread_.joinable()) thread_.join();
}

fs::path GameLog::find_new_log() const {
    std::error_code ec;
    for (const auto &e : fs::directory_iterator(dir_, ec)) {
        const fs::path &p = e.path();
        const std::wstring name = p.filename().wstring();
        if (name.rfind(L"session-", 0) == 0 && p.extension() == L".log" && !before_.count(p))
            return p;
    }
    return {};
}

void GameLog::run() {
    // 1. Attendre que le jeu crée son journal (ou qu'il se ferme avant)
    fs::path path;
    while ((path = find_new_log()).empty()) {
        if (game_closed_) return;
        std::this_thread::sleep_for(100ms);
    }

    // 2. L'ouvrir en partage : le jeu continue d'écrire dedans
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        std::fprintf(stderr, "journal du jeu illisible : %lu\n", GetLastError());
        return;
    }
    std::fprintf(stdout, "== %ls\n", path.filename().c_str());

    // 3. Recopier tout ce qui arrive ; après la fermeture du jeu, finir ce qui reste puis sortir
    char buf[4096];
    for (;;) {
        const bool closed = game_closed_; // lu AVANT la lecture : rien n'est perdu à la fin
        DWORD n = 0;
        if (ReadFile(file, buf, sizeof buf, &n, nullptr) && n > 0) {
            std::fwrite(buf, 1, n, stdout);
            std::fflush(stdout);
            continue;
        }
        if (closed) break;
        std::this_thread::sleep_for(100ms);
    }
    CloseHandle(file);
}
