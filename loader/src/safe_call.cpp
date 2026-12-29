#include "safe_call.h"

#include <windows.h>

#include <cstdio>

namespace {

// Une protection en cours. Sur la pile de safe_run : valable tant que safe_run n'est pas revenue.
struct Guard {
    CONTEXT resume;              // registres juste avant l'appel (aligné sur 16 : voir safe_run)
    volatile bool crashed;
    volatile DWORD code;
    void *volatile address;
    Guard *prev;                 // protection englobante (appels imbriqués)
};

thread_local Guard *t_top = nullptr; // protection la plus récente de ce thread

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
    Guard *g = t_top;
    if (!g || !fatal(ep->ExceptionRecord->ExceptionCode)) return EXCEPTION_CONTINUE_SEARCH;
    t_top = g->prev; // cette protection a servi
    g->crashed = true;
    g->code = ep->ExceptionRecord->ExceptionCode;
    g->address = ep->ExceptionRecord->ExceptionAddress;
    *ep->ContextRecord = g->resume; // on repart juste après RtlCaptureContext, dans safe_run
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

struct InitCall {
    Yw3ModInitFn init;
    const Yw3Api *api;
    int result;
};

void run_init(void *p) {
    auto *c = static_cast<InitCall *>(p);
    c->result = c->init(c->api);
}

} // namespace

// noinline : RtlCaptureContext revient deux fois (comme setjmp) ; ses variables doivent rester dans
// ce cadre de pile, lues en mémoire (volatile) après un plantage.
__attribute__((noinline)) bool safe_run(void (*fn)(void *), void *arg, std::string &error) {
    static PVOID handler = AddVectoredExceptionHandler(1, on_exception);
    (void)handler;

    alignas(16) Guard g;
    g.crashed = false;
    g.prev = t_top;
    RtlCaptureContext(&g.resume);
    // Après un plantage, l'exécution reprend ici avec g.crashed == true (t_top déjà dépilé).
    if (!g.crashed) {
        t_top = &g;
        fn(arg);
        t_top = g.prev;
        return true;
    }

    char text[200];
    std::snprintf(text, sizeof text, "%s (0x%08lx) dans %s", code_name(g.code), static_cast<unsigned long>(g.code),
                  where(g.address).c_str());
    error = text;
    return false;
}

bool safe_init(Yw3ModInitFn init, const Yw3Api *api, int &result, std::string &error) {
    InitCall call{init, api, 0};
    result = 0;
    if (safe_run(run_init, &call, error)) {
        result = call.result;
        return true;
    }
    error = "plantage a l'initialisation : " + error;
    return false;
}
