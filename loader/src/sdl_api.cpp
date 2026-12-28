#include "sdl_api.h"
#include "logger.h"

#include <windows.h>

SdlApi sdl;

bool sdl_load() {
    static int state = 0; // 0 : pas encore essayé, 1 : prêt, -1 : échec
    if (state) return state > 0;

    HMODULE dll = GetModuleHandleW(L"SDL3.dll"); // déjà chargé par Engine.exe
    if (!dll) {
        log("sdl : SDL3.dll n'est pas chargé");
        state = -1;
        return false;
    }

    bool ok = true;
#define YW3_SDL_LOAD(name)                                                       \
    sdl.name = reinterpret_cast<decltype(sdl.name)>(GetProcAddress(dll, #name)); \
    if (!sdl.name) { log("sdl : %s introuvable", #name); ok = false; }
    YW3_SDL_FUNCTIONS(YW3_SDL_LOAD)
#undef YW3_SDL_LOAD

    state = ok ? 1 : -1;
    return ok;
}
