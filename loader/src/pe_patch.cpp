// patch_import : détour d'une fonction importée par Engine.exe, en réécrivant son IAT.
#include "pe_patch.h"

#include <windows.h>
#include <cstdint>
#include <cstring>

bool patch_import(const char *dll, const char *func, void *replacement, void **original) {
    return patch_import_in(GetModuleHandleW(nullptr), dll, func, replacement, original);
}

bool patch_import_in(void *module, const char *dll, const char *func, void *replacement, void **original) {
    if (!module) return false;
    auto *base = reinterpret_cast<uint8_t *>(module);
    auto *dos = reinterpret_cast<IMAGE_DOS_HEADER *>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto *nt = reinterpret_cast<IMAGE_NT_HEADERS64 *>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;

    const IMAGE_DATA_DIRECTORY &dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) return false;

    for (auto *imp = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR *>(base + dir.VirtualAddress); imp->Name; ++imp) {
        if (_stricmp(reinterpret_cast<const char *>(base + imp->Name), dll) != 0) continue;

        auto *names = reinterpret_cast<IMAGE_THUNK_DATA64 *>(base + (imp->OriginalFirstThunk ? imp->OriginalFirstThunk : imp->FirstThunk));
        auto *iat = reinterpret_cast<IMAGE_THUNK_DATA64 *>(base + imp->FirstThunk);

        for (; names->u1.AddressOfData; ++names, ++iat) {
            if (IMAGE_SNAP_BY_ORDINAL64(names->u1.Ordinal)) continue;
            auto *byName = reinterpret_cast<IMAGE_IMPORT_BY_NAME *>(base + names->u1.AddressOfData);
            if (std::strcmp(reinterpret_cast<const char *>(byName->Name), func) != 0) continue;

            DWORD old;
            if (!VirtualProtect(&iat->u1.Function, sizeof(iat->u1.Function), PAGE_READWRITE, &old)) return false;
            *original = reinterpret_cast<void *>(iat->u1.Function);
            iat->u1.Function = reinterpret_cast<ULONGLONG>(replacement);
            VirtualProtect(&iat->u1.Function, sizeof(iat->u1.Function), old, &old);
            return true;
        }
    }
    return false;
}
