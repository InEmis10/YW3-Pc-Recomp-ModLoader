#include <windows.h>

#include "map_watch.h"
#include "logger.h"
#include "yw3mod.h"
#include "assets/rom_assets.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
    constexpr uint32_t kSlotSize = YW3_MAP_SLOT_SIZE; // 0x25d * 8 : une case du gestionnaire
    constexpr uint32_t kSlots = 4;
    constexpr int kStableFrames = 2; // même identifiant 2 images de suite : la carte est prête

    uint8_t *g_mem = nullptr;
    std::atomic<uint32_t> g_current{0}, g_previous{0};

    uint32_t g_candidate = 0; // dernier identifiant lu, pas encore confirmé
    int g_seen = 0;           // nombre d'images où on l'a lu

    // Lecture protégée : la mémoire 3DS est réservée en entier, mais seules certaines pages sont
    // utilisées. Une adresse farfelue (lecture pendant un changement de carte) ne doit pas planter.
    bool read32(uint32_t addr, uint32_t &out) {
        if (!g_mem || addr < 0x00100000u || addr > 0xFFFFFFFBu) return false;
        const uint8_t *p = g_mem + addr;
        MEMORY_BASIC_INFORMATION mbi{};
        if (!VirtualQuery(p, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT) return false;
        if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
        const uint8_t *end = static_cast<const uint8_t *>(mbi.BaseAddress) + mbi.RegionSize;
        if (p + 4 > end) return false;
        std::memcpy(&out, p, 4);
        return true;
    }

    // Identifiant de la carte en cours, ou 0 (aucune carte, ou lecture impossible).
    uint32_t read_current() {
        uint32_t mgr = 0, handle = 0, id = 0;
        if (!read32(YW3_MAP_MANAGER_PTR, mgr) || !mgr) return 0;
        if (!read32(mgr + YW3_MAP_CURRENT_HANDLE, handle) || !handle) return 0;
        if (((handle >> 16) & 0xff) != 2) return 0;
        const uint32_t slot = handle & 0xffff;
        if (slot >= kSlots) return 0;
        if (!read32(mgr + 8 + slot * kSlotSize, id)) return 0;
        return id;
    }

    // --- noms des cartes : CRC32 des dossiers data/map/<nom>/ de la ROM ---
    std::mutex g_names_mutex;
    std::unordered_map<uint32_t, std::string> g_names;
    bool g_names_ready = false;

    uint32_t crc32(const char *s, size_t n) {
        uint32_t c = 0xFFFFFFFFu;
        for (size_t i = 0; i < n; ++i) {
            c ^= static_cast<uint8_t>(s[i]);
            for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
        }
        return ~c;
    }

    void load_names() { // sous g_names_mutex
        if (g_names_ready) return;
        g_names_ready = true;
        std::vector<RomEntry> files;
        if (!rom_list("data/map/", files)) {
            log("carte : ROM illisible, pas de noms de carte");
            return;
        }
        for (const RomEntry &f : files) {
            const char *name = f.path.c_str() + 9; // après "data/map/"
            const char *slash = std::strchr(name, '/');
            if (!slash || slash == name) continue;
            const size_t n = static_cast<size_t>(slash - name);
            g_names.emplace(crc32(name, n), std::string(name, n));
        }
        log("carte : %zu noms de carte lus dans la ROM", g_names.size());
    }

    std::string label(uint32_t id) {
        if (!id) return "aucune";
        char buf[16];
        std::snprintf(buf, sizeof buf, "%08x", id);
        const char *n = api_map_name(id);
        return n ? std::string(n) + " (" + buf + ")" : std::string(buf);
    }
}

void map_watch_init(uint8_t *mem) { g_mem = mem; }

bool map_watch_poll() {
    const uint32_t id = read_current();
    if (!id) { // entre deux cartes (déchargement) : on attend la suivante
        g_candidate = 0;
        g_seen = 0;
        return false;
    }
    if (id != g_candidate) {
        g_candidate = id;
        g_seen = 1;
        return false;
    }
    if (++g_seen != kStableFrames || id == g_current.load()) return false;

    const uint32_t old = g_current.exchange(id);
    g_previous = old;
    log("carte : %s -> %s", label(old).c_str(), label(id).c_str());
    return true;
}

uint32_t api_map_id() { return g_current.load(); }
uint32_t api_map_previous() { return g_previous.load(); }

const char *api_map_name(uint32_t id) {
    std::lock_guard<std::mutex> lock(g_names_mutex);
    load_names();
    auto it = g_names.find(id);
    return it == g_names.end() ? nullptr : it->second.c_str(); // stable : la table ne change plus
}
