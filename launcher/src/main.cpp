// YW3Mods.exe : lance le jeu avec le chargeur de mods.
// À poser à côté d'Engine.exe. Usage : YW3Mods.exe [chemin de la ROM]
//                                           YW3Mods.exe --patchs (voir only_patches)
// Sans argument, la ROM est lue dans Data\LastGame.txt (écrit par le Builder).
#include "dataPatch.h"
#include "assets/rom_assets.h"
#include "patchReport.h"
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include <filesystem>
#include <random>
#include <string>

#include "tool.h"
#include "gameLog.h"
#include "yw3mod.h"
#include "logger.h"
#include "placements.h"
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

// Comme Launcher.exe : Engine.exe lit YKW3_ORIGINAL (graphismes d'origine) ou YKW3_PACKS (dossier
// des packs HD). Sans l'une des deux, il cherche des packs HD et, s'il n'y en a pas, demande de
// relancer Builder.exe (« Open Builder.exe to prepare this edition »). Le processus du jeu hérite
// de notre environnement. Une variable déjà définie par l'utilisateur est respectée.
static void select_graphics(const fs::path &dir) {
    wchar_t tmp[8];
    if (GetEnvironmentVariableW(L"YKW3_ORIGINAL", tmp, 8) || GetEnvironmentVariableW(L"YKW3_PACKS", tmp, 8))
        return;

    const fs::path assets = dir / L"Assets";
    std::error_code ec;
    if (fs::is_directory(assets, ec) && !fs::is_empty(assets, ec)) {
        SetEnvironmentVariableW(L"YKW3_PACKS", assets.c_str());
        log("graphismes : packs HD (%ls)", assets.c_str());
    } else {
        SetEnvironmentVariableW(L"YKW3_ORIGINAL", L"1");
        log("graphismes : d'origine (pas de packs HD dans Assets)");
    }
}

// YW3Mods.exe --patchs [--jeu DOSSIER] [--mods DOSSIER] [ROM] : applique les patchs des mods et montre le
// résultat, sans lancer le jeu. --mods : un autre dossier de mods, pour des essais ; tout y est écrit
// à côté, rien dans le jeu. Renvoie 1 si un patch a échoué.
static int only_patches(int argc, wchar_t **argv) {
    fs::path dir = own_dir(), mods, rom;
    for (int i = 0; i < argc; ++i) {
        const std::wstring arg = argv[i];
        if (arg == L"--jeu" && i + 1 < argc) dir = argv[++i];
        else if (arg == L"--mods" && i + 1 < argc) mods = argv[++i];
        else rom = arg;
    }
    const fs::path data = dir / L"Data";
    log_init("lanceur", (mods.empty() ? data / L"mods" : fs::absolute(mods).parent_path()) / L"yw3_modloader.log", true);
    if (rom.empty()) rom = GetRomPath(data / L"LastGame.txt");
    if (!fs::exists(rom)) {
        std::fwprintf(stderr, L"ROM introuvable (dossier du jeu : %ls)\n", dir.c_str());
        return 1;
    }
    rom_set_location(rom);
    rom_set_game_dir(dir);

    const int files = apply_data_patches(dir, mods.empty() ? mods : fs::absolute(mods));
    SetConsoleOutputCP(CP_UTF8);
    patch_report_print();
    std::printf("%d fichier(s) du jeu modifié(s)\n", files);
    return patch_report_failed() ? 1 : 0;
}

int wmain(int argc, wchar_t **argv) {
    if (argc > 1 && std::wcscmp(argv[1], L"--patchs") == 0) return only_patches(argc - 2, argv + 2);

    fs::path dir = own_dir();
    const fs::path engine = dir / L"Engine.exe";
    const fs::path loader = dir / L"yw3_modloader.dll";

    // journal partagé : le lanceur le vide, puis le chargeur (dans Engine.exe) y ajoute ses lignes
    log_init("lanceur", dir / L"Data" / L"mods" / L"yw3_modloader.log", true);
    log("Yw3ModLoader " YW3_VERSION ", " PLACEMENTS_FORMAT);

    if (!CheckLoaderLocation(engine, loader)) {
        std::fwprintf(stderr, L"Engine.exe ou yw3_modloader.dll introuvable dans %ls\n"
                              L"Place YW3Mods.exe dans le dossier du jeu.\n", dir.c_str());
        return 84;
    }

    fs::path rom = argc > 1 ? fs::path(argv[1]) : GetRomPath(dir / L"Data" / L"LastGame.txt");

    if (!exists(rom))
        return EXIT_ERROR;
    rom_set_location(rom); // pour les patchs de données (lecture des fichiers d'origine)
    rom_set_game_dir(dir); // et des copies Infinite Inferno, qui passent avant la ROM

    select_graphics(dir);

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
        apply_data_patches(dir); // à chaque tour : un mod activé ou désactivé avant le redémarrage compte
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
