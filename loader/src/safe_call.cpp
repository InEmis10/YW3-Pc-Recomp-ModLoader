#include "safe_call.h"

#include <windows.h>

#include <cstdio>

namespace {

alignas(16) CONTEXT g_resume;  // registres juste avant l'appel
volatile LONG g_armed = 0;     // un appel protégé est en cours
volatile DWORD g_thread = 0;   // ... dans ce thread
volatile bool g_crashed = false;
volatile DWORD g_code = 0;
void *volatile g_address = nullptr;

bool fatal(DWORD code) {
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_PRIV_INSTRUCTION:
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_INT_OVERFLOW:
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        return true;
    default: // dont les exceptions C++ et les points d'arrêt : pas pour nous
        return false;
    }
}

LONG CALLBACK on_exception(EXCEPTION_POINTERS *ep) {
    if (!g_armed || GetCurrentThreadId() != g_thread || !fatal(ep->ExceptionRecord->ExceptionCode))
        return EXCEPTION_CONTINUE_SEARCH;
    g_armed = 0;
    g_crashed = true;
    g_code = ep->ExceptionRecord->ExceptionCode;
    g_address = ep->ExceptionRecord->ExceptionAddress;
    *ep->ContextRecord = g_resume; // on repart juste après RtlCaptureContext, dans safe_init
    return EXCEPTION_CONTINUE_EXECUTION;
}

const char *code_name(DWORD code) {
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION: return "acces memoire invalide";
    case EXCEPTION_IN_PAGE_ERROR: return "page memoire illisible";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "instruction invalide";
    case EXCEPTION_PRIV_INSTRUCTION: return "instruction privilegiee";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "division par zero";
    case EXCEPTION_INT_OVERFLOW: return "depassement d'entier";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "hors des bornes";
    case EXCEPTION_DATATYPE_MISALIGNMENT: return "acces mal aligne";
    default: return "exception";
    }
}

// "mod.dll+0x1234" pour une adresse de code
std::string where(void *address) {
    HMODULE module = nullptr;
    char text[MAX_PATH + 32];
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           static_cast<LPCWSTR>(address), &module)) {
        char path[MAX_PATH] = "?";
        GetModuleFileNameA(module, path, MAX_PATH);
        const char *name = path;
        for (const char *c = path; *c; ++c)
            if (*c == '\\' || *c == '/') name = c + 1;
        std::snprintf(text, sizeof text, "%s+0x%llx", name,
                      static_cast<unsigned long long>(static_cast<char *>(address) - reinterpret_cast<char *>(module)));
    } else {
        std::snprintf(text, sizeof text, "%p", address);
    }
    return text;
}

} // namespace

__attribute__((noinline)) bool safe_init(Yw3ModInitFn init, const Yw3Api *api, int &result, std::string &error) {
    static PVOID handler = AddVectoredExceptionHandler(1, on_exception);
    (void)handler;

    result = 0;
    g_crashed = false;
    g_thread = GetCurrentThreadId();
    RtlCaptureContext(&g_resume);
    // Après un plantage, l'exécution reprend ici avec g_crashed == true.
    if (!g_crashed) {
        g_armed = 1;
        const int r = init(api);
        g_armed = 0;
        result = r;
        return true;
    }

    char text[160];
    std::snprintf(text, sizeof text, "plantage a l'initialisation : %s (0x%08lx) dans %s", code_name(g_code),
                  static_cast<unsigned long>(g_code), where(g_address).c_str());
    error = text;
    return false;
}
