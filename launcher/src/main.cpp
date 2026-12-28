// YW3Mods.exe : lance le jeu avec le chargeur de mods.
// À poser à côté d'Engine.exe. Usage : YW3Mods.exe [chemin de la ROM]
// Sans argument, la ROM est lue dans Data\LastGame.txt (écrit par le Builder).
#include <windows.h>
#include <cstdio>
#include <filesystem>
#include <random>
#include <string>

#include "tool.h"
#include "gameLog.h"
#include "yw3mod.h"
#include "logger.h"
#include "yw3_restart.h"

namespace fs = std::filesystem;

static fs::path own_dir() {
    wchar_t buf[MAX_PATH];
    GetModuleFileNameW(nullptr, buf, MAX_PATH);
    return fs::path(buf).parent_path();
}

bool CheckLoaderLocation(const fs::path &engine, const fs::path &loader) {
    if (!fs::exists(engine))
        return false;
    if (!fs::exists(loader))
        return false;

    return true;
}

enum class Inject { Ok, NotLoaded, Stuck };

static Inject inject(HANDLE proc, const fs::path &dll) {
    auto loadlib = reinterpret_cast<LPTHREAD_START_ROUTINE>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW")
    );

    if (!loadlib) {
        std::fwprintf(stderr, L"GetProcAddress(LoadLibraryW) a échoué : %lu\n", GetLastError());
        return Inject::NotLoaded;
    }

    const std::wstring &path = dll.native();
    const SIZE_T size = (path.size() + 1) * sizeof(wchar_t);

    void *remote = VirtualAllocEx(proc, nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (!remote) {
        std::fwprintf(stderr, L"VirtualAllocEx a échoué : %lu\n", GetLastError());
        return Inject::NotLoaded;
    }

    bool ok = false;
    Inject result = Inject::NotLoaded;

    if (!WriteProcessMemory(proc, remote, path.c_str(), size, nullptr)) {
        std::fwprintf(stderr, L"WriteProcessMemory a échoué : %lu\n", GetLastError());
    } else if (HANDLE thread = CreateRemoteThread(proc, nullptr, 0, loadlib, remote, 0, nullptr)) {
        if (WaitForSingleObject(thread, 10000) == WAIT_OBJECT_0) {
            DWORD code = 0;
            GetExitCodeThread(thread, &code);
            if (code != 0) result = Inject::Ok;
            else std::fwprintf(stderr, L"LoadLibraryW n'a pas chargé %ls\n", path.c_str());
        } else {
            result = Inject::Stuck;
        }
        CloseHandle(thread);
    } else {
        std::fwprintf(stderr, L"CreateRemoteThread a échoué : %lu\n", GetLastError());
    }
    if (result != Inject::Stuck) VirtualFreeEx(proc, remote, 0, MEM_RELEASE);
    return result;
}

int wmain(int argc, wchar_t **argv) {
    fs::path dir = own_dir();
    const fs::path engine = dir / L"Engine.exe";
    const fs::path loader = dir / L"yw3_modloader.dll";

    // journal partagé : le lanceur le vide, puis le chargeur (dans Engine.exe) y ajoute ses lignes
    log_init("lanceur", dir / L"Data" / L"mods" / L"yw3_modloader.log", true);

    if (!CheckLoaderLocation(engine, loader)) {
        std::fwprintf(stderr, L"Engine.exe ou yw3_modloader.dll introuvable dans %ls\n"
                              L"Place YW3Mods.exe dans le dossier du jeu.\n", dir.c_str());
        return 84;
    }

    fs::path rom = argc > 1 ? fs::path(argv[1]) : GetRomPath(dir / L"Data" / L"LastGame.txt");

    if (!exists(rom))
        return EXIT_ERROR;

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput  = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError  = GetStdHandle(STD_ERROR_HANDLE);
    SetHandleInformation(si.hStdOutput, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    SetHandleInformation(si.hStdError,  HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);

    std::wstring cmd = L"\"" + engine.wstring() + L"\" --play \"" + rom.wstring() + L"\"";

    // Une partie par tour : le bouton « Redémarrer » du chargeur quitte le jeu avec
    // YW3_RESTART_EXIT_CODE, et on recommence avec les mêmes arguments.
    DWORD gameExit = 0;
    for (int run = 1;; ++run) {
        if (run > 1) log("Redemarrage du jeu (%d)", run);
        PROCESS_INFORMATION pi{};
        GameLog gameLog(dir / L"Data" / L"Logs"); // avant le lancement : note les anciens journaux
        std::wstring line = cmd;                  // CreateProcessW peut modifier la ligne de commande

        const WINBOOL ok = CreateProcessW(
            engine.c_str(),
            line.data(),
            nullptr,
            nullptr,
            TRUE,
            CREATE_SUSPENDED,
            nullptr,
            dir.c_str(),
            &si,
            &pi
            );

        if (!ok) {
            std::fwprintf(stderr, L"CreateProcessW a échoué : %lu\n", GetLastError());
            return 1;
        }

        switch (inject(pi.hProcess, loader)) {
            case Inject::Ok:
                log("Mod loader chargé");
                break;
            case Inject::NotLoaded:
                log("Mod loader non chargé : lancement sans mods de code");
                break;
            case Inject::Stuck:
                log("Mod loader bloqué : arrêt du jeu");
                TerminateProcess(pi.hProcess, EXIT_ERROR);
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                return EXIT_ERROR;
        }

        ResumeThread(pi.hThread);
        gameLog.start();                          // second thread : journal du jeu en direct
        WaitForSingleObject(pi.hProcess, INFINITE);
        gameLog.stop();                           // fin du journal, puis arrêt du thread
        GetExitCodeProcess(pi.hProcess, &gameExit);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);

        if (gameExit != YW3_RESTART_EXIT_CODE) break;
    }

    log("Game closed");

    return static_cast<int>(gameExit);
}
