#include "api_extra.h"
#include "data_overlay.h"
#include "assets/rom_assets.h"
#include "logger.h"
#include "mod_runtime.h"

#include <windows.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include <string>

namespace {

uint8_t *g_mem = nullptr;

__attribute__((noinline)) std::string who(void *address) {
    std::string id = runtime_caller(address);
    return id.empty() ? "?" : id;
}

// --- mémoire -------------------------------------------------------------------------------------
// Toute la plage [p, p + size) est-elle engagée et accessible (en écriture si `write`) ?
bool range_ok(const uint8_t *p, size_t size, bool write) {
    const uint8_t *end = p + size;
    while (p < end) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery(p, &mbi, sizeof mbi) || mbi.State != MEM_COMMIT) return false;
        const DWORD prot = mbi.Protect & 0xff;
        if ((mbi.Protect & PAGE_GUARD) || prot == PAGE_NOACCESS) return false;
        if (write && !(prot == PAGE_READWRITE || prot == PAGE_EXECUTE_READWRITE || prot == PAGE_WRITECOPY ||
                       prot == PAGE_EXECUTE_WRITECOPY))
            return false;
        p = static_cast<const uint8_t *>(mbi.BaseAddress) + mbi.RegionSize;
    }
    return true;
}

// Les refus de mem_read / mem_write sont normaux pour un mod qui sonde la mémoire : 5 lignes de
// journal au plus par mod, pour ne pas le remplir.
std::mutex g_refusal_mutex;
std::map<std::string, int> g_refusals;

bool should_log_refusal(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_refusal_mutex);
    const int n = ++g_refusals[mod];
    if (n == 6) log("[%s] mem_read / mem_write : autres refus non ecrits dans le journal", mod.c_str());
    return n <= 5;
}

// --- données persistantes ----------------------------------------------------------------------------
// data.json : objet à plat de chaînes, { "cle": "valeur", ... }
std::mutex g_store_mutex;
std::map<std::string, std::map<std::string, std::string>> g_stores; // mod -> clés (lues une fois)

std::string escape(const std::string &s) {
    std::string out = "\"";
    for (const char c : s) {
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default:
            if (static_cast<unsigned char>(c) < 0x20) {
                char u[8];
                std::snprintf(u, sizeof u, "\\u%04x", static_cast<unsigned char>(c));
                out += u;
            } else {
                out += c;
            }
        }
    }
    return out + "\"";
}

// lit une chaîne JSON à s[i] (sur le guillemet ouvrant) ; false si mal formée
bool read_string(const std::string &s, size_t &i, std::string &out) {
    if (i >= s.size() || s[i] != '"') return false;
    out.clear();
    for (++i; i < s.size(); ++i) {
        char c = s[i];
        if (c == '"') { ++i; return true; }
        if (c != '\\') { out += c; continue; }
        if (++i >= s.size()) return false;
        switch (s[i]) {
        case 'n': out += '\n'; break;
        case 'r': out += '\r'; break;
        case 't': out += '\t'; break;
        case 'u': { // \u00XX seulement (ce qu'on écrit) ; le reste devient '?'
            if (i + 4 >= s.size()) return false;
            const unsigned v = static_cast<unsigned>(std::strtoul(s.substr(i + 1, 4).c_str(), nullptr, 16));
            out += v < 0x80 ? static_cast<char>(v) : '?';
            i += 4;
            break;
        }
        default: out += s[i]; // \" \\ \/
        }
    }
    return false;
}

void skip_ws(const std::string &s, size_t &i) {
    while (i < s.size() && (s[i] == ' ' || s[i] == '\n' || s[i] == '\r' || s[i] == '\t')) ++i;
}

std::filesystem::path store_file(const std::string &mod) { return runtime_dir(mod) / L"data.json"; }

std::map<std::string, std::string> &store_of(const std::string &mod) {
    auto it = g_stores.find(mod);
    if (it != g_stores.end()) return it->second;
    auto &values = g_stores[mod];
    std::ifstream in(store_file(mod), std::ios::binary);
    if (!in) return values;
    std::stringstream ss;
    ss << in.rdbuf();
    const std::string s = ss.str();
    size_t i = 0;
    skip_ws(s, i);
    if (i >= s.size() || s[i++] != '{') {
        log("[%s] data.json mal forme : ignore", mod.c_str());
        return values;
    }
    for (;;) {
        skip_ws(s, i);
        if (i < s.size() && s[i] == '}') break;
        std::string key, value;
        if (!read_string(s, i, key)) break;
        skip_ws(s, i);
        if (i >= s.size() || s[i++] != ':') break;
        skip_ws(s, i);
        if (!read_string(s, i, value)) break;
        values[key] = value;
        skip_ws(s, i);
        if (i < s.size() && s[i] == ',') ++i;
    }
    return values;
}

bool store_save(const std::string &mod, const std::map<std::string, std::string> &values) {
    const std::filesystem::path file = store_file(mod);
    std::filesystem::path tmp = file;
    tmp += L".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out << "{\n";
        size_t n = 0;
        for (const auto &[k, v] : values) out << "  " << escape(k) << ": " << escape(v) << (++n < values.size() ? ",\n" : "\n");
        out << "}\n";
        if (!out) return false;
    }
    // remplacement d'un coup : jamais de fichier à moitié écrit si le jeu se ferme
    return MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
}

// --- partage entre mods ------------------------------------------------------------------------------
struct Shared {
    std::string owner;
    void *ptr;
};
std::mutex g_share_mutex;
std::map<std::string, Shared> g_shared;

// --- CRC32 (comme zlib) : identifiants des cartes, des modèles... -------------------------------------
uint32_t crc32_of(const char *s) {
    static uint32_t table[256];
    static const bool ready = [] {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        return true;
    }();
    (void)ready;
    uint32_t crc = 0xffffffffu;
    for (; *s; ++s) crc = table[(crc ^ static_cast<uint8_t>(*s)) & 0xff] ^ (crc >> 8);
    return crc ^ 0xffffffffu;
}

std::mutex g_dir_mutex;
std::map<std::string, std::string> g_dirs; // mod -> dossier en UTF-8 (jamais effacé : pointeur stable)

} // namespace

void api_extra_init(uint8_t *mem) { g_mem = mem; }

__attribute__((noinline)) int api_mem_read(uint32_t arm_addr, void *out, uint32_t size) {
    if (!out || !g_mem) return 0;
    const uint8_t *p = g_mem + arm_addr;
    if (!range_ok(p, size, false)) {
        const std::string mod = who(__builtin_return_address(0));
        if (should_log_refusal(mod))
            log("[%s] mem_read 0x%08x (%u octets) refuse : memoire non allouee", mod.c_str(), arm_addr, size);
        return 0;
    }
    std::memcpy(out, p, size);
    return 1;
}

__attribute__((noinline)) int api_mem_write(uint32_t arm_addr, const void *in, uint32_t size) {
    if (!in || !g_mem) return 0;
    uint8_t *p = g_mem + arm_addr;
    if (!range_ok(p, size, true)) {
        const std::string mod = who(__builtin_return_address(0));
        if (should_log_refusal(mod))
            log("[%s] mem_write 0x%08x (%u octets) refuse : memoire non allouee ou en lecture seule", mod.c_str(),
                arm_addr, size);
        return 0;
    }
    std::memcpy(p, in, size);
    return 1;
}

__attribute__((noinline)) int api_store_get(const char *key, char *out, int size) {
    if (!key) return -1;
    const std::string mod = who(__builtin_return_address(0));
    std::lock_guard<std::mutex> lock(g_store_mutex);
    const auto &values = store_of(mod);
    const auto it = values.find(key);
    if (it == values.end()) return -1;
    if (out && size > 0) {
        const size_t n = std::min(it->second.size(), static_cast<size_t>(size - 1));
        std::memcpy(out, it->second.data(), n);
        out[n] = '\0';
    }
    return static_cast<int>(it->second.size());
}

__attribute__((noinline)) int api_store_set(const char *key, const char *value) {
    if (!key) return 0;
    const std::string mod = who(__builtin_return_address(0));
    if (mod == "?") return 0;
    std::lock_guard<std::mutex> lock(g_store_mutex);
    auto &values = store_of(mod);
    if (value) values[key] = value;
    else values.erase(key);
    if (store_save(mod, values)) return 1;
    log("[%s] data.json : ecriture impossible", mod.c_str());
    return 0;
}

__attribute__((noinline)) int api_share(const char *name, void *ptr) {
    if (!name || !*name) return 0;
    const std::string mod = who(__builtin_return_address(0));
    std::lock_guard<std::mutex> lock(g_share_mutex);
    const auto it = g_shared.find(name);
    if (it != g_shared.end() && it->second.owner != mod) {
        log("[%s] share(\"%s\") refuse : deja publie par %s", mod.c_str(), name, it->second.owner.c_str());
        return 0;
    }
    if (ptr) g_shared[name] = {mod, ptr};
    else g_shared.erase(name);
    return 1;
}

void *api_shared(const char *name) {
    if (!name) return nullptr;
    std::lock_guard<std::mutex> lock(g_share_mutex);
    const auto it = g_shared.find(name);
    return it == g_shared.end() ? nullptr : it->second.ptr;
}

__attribute__((noinline)) void *api_rom_read(const char *path, uint32_t *size) {
    if (size) *size = 0;
    if (!path) return nullptr;
    Bytes data;
    if (!data_overlay_file(path, data) && !rom_file(path, data)) { // comme le jeu le voit, mods compris
        log("[%s] rom_read \"%s\" : introuvable dans la ROM", who(__builtin_return_address(0)).c_str(), path);
        return nullptr;
    }
    void *p = std::malloc(data.empty() ? 1 : data.size());
    if (!p) return nullptr;
    if (!data.empty()) std::memcpy(p, data.data(), data.size());
    if (size) *size = static_cast<uint32_t>(data.size());
    return p;
}

void api_free(void *p) { std::free(p); }

uint32_t api_crc32(const char *s) { return s ? crc32_of(s) : 0; }

__attribute__((noinline)) const char *api_mod_dir(void) {
    const std::string mod = runtime_caller(__builtin_return_address(0));
    if (mod.empty()) return "";
    std::lock_guard<std::mutex> lock(g_dir_mutex);
    auto it = g_dirs.find(mod);
    if (it == g_dirs.end()) {
        std::error_code ec; // pas d'exception jusque dans Engine.exe
        std::filesystem::path dir = std::filesystem::absolute(runtime_dir(mod), ec);
        if (ec) dir = runtime_dir(mod);
        const std::u8string u8 = dir.u8string();
        it = g_dirs.emplace(mod, std::string(u8.begin(), u8.end())).first;
    }
    return it->second.c_str();
}
