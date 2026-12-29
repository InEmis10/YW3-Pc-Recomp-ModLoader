#include "warp.h"
#include "assets/rom_assets.h"
#include "game_thread.h"
#include "logger.h"
#include "map_watch.h"
#include "mod_runtime.h"

#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

struct WarpPoint {
    uint32_t map;
    float pos[4];
};

std::once_flag g_points_once;
std::vector<WarpPoint> g_points;

uint32_t le32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | static_cast<uint32_t>(b[3]) << 24; }

// WARP_INFO = [nom, carte, ?, x, y, z, angle] dans warp_config (.cfg.bin de Level-5)
void load_points() {
    Bytes b;
    if (!rom_file("data/res/map/warp_config_0.01b.cfg.bin", b) && !rom_file("data/res/map/warp_config.cfg.bin", b)) {
        log("warp : warp_config introuvable dans la ROM, toutes les cartes seront demandees sans position");
        return;
    }
    if (b.size() < 16) return;
    const uint32_t warp_info = 0xcbd251eeu; // CRC32("WARP_INFO")
    const uint32_t n = le32(&b[0]);
    size_t p = 0x10;
    for (uint32_t k = 0; k < n && p + 5 <= b.size(); ++k) {
        const uint32_t key = le32(&b[p]), count = b[p + 4];
        const size_t types = p + 5;
        p = (types + (count + 3) / 4 + 3) & ~size_t{3};
        if (p + 4 * size_t{count} > b.size()) break;
        if (key == warp_info && count >= 7) {
            WarpPoint w{};
            w.map = le32(&b[p + 4]);
            for (int i = 0; i < 4; ++i) {
                const uint32_t raw = le32(&b[p + 4 * (3 + i)]);
                const int type = (b[types + (3 + i) / 4] >> (((3 + i) % 4) * 2)) & 3;
                if (type == 1) w.pos[i] = static_cast<float>(static_cast<int32_t>(raw)); // nombre rond rangé en entier
                else std::memcpy(&w.pos[i], &raw, 4);
            }
            g_points.push_back(w);
        }
        p += 4 * size_t{count};
    }
    log("warp : %zu points du voyage rapide lus dans la ROM", g_points.size());
}

const WarpPoint *point_of(uint32_t map) {
    std::call_once(g_points_once, load_points);
    for (const WarpPoint &w : g_points)
        if (w.map == map) return &w;
    return nullptr;
}

void put32(uint8_t *mem, uint32_t addr, uint32_t v) { std::memcpy(mem + addr, &v, 4); }
void putf(uint8_t *mem, uint32_t addr, float f) { std::memcpy(mem + addr, &f, 4); }

// Dans le thread du jeu. Renvoie 1 si le jeu a accepté la demande.
int request(const std::string &mod, uint32_t map, const float *pos) {
    uint8_t *mem = game_ctx_current() ? game_mem() : nullptr;
    const char *name = api_map_name(map);
    if (!mem) return 0;
    if (!api_map_id()) {
        log("[%s] warp %s refuse : pas de partie en cours", mod.c_str(), name ? name : "?");
        return 0;
    }
    uint32_t req = 0;
    std::memcpy(&req, mem + YW3_WARP_REQUEST_PTR, 4);
    const uint32_t map_name = api_game_call(YW3_MAP_NAME_PTR, map, 0, 0, 0);
    if (!req || !map_name) {
        log("[%s] warp 0x%08x (%s) refuse : %s", mod.c_str(), map, name ? name : "?",
            map_name ? "requete de changement de carte introuvable" : "carte inconnue du jeu");
        return 0;
    }
    const uint32_t desc = api_game_scratch(76);
    if (!desc) return 0;
    put32(mem, desc + 0, map_name);
    if (pos) {
        for (int i = 0; i < 4; ++i) putf(mem, desc + 8 + 4 * i, pos[i]);
    } else {
        mem[desc + 24] = 1; // pas de position : entrée de la carte
    }
    put32(mem, desc + 28, 0xffffffffu);
    mem[desc + 68] = 1;
    const int accepted = api_game_call(YW3_WARP_REQUEST, req, desc, 0, 0) != 0;
    if (pos)
        log("[%s] warp %s (%.2f %.2f %.2f, angle %.0f) : %s", mod.c_str(), name ? name : "?", pos[0], pos[1], pos[2],
            pos[3], accepted ? "acceptee" : "refusee (changement de carte deja en cours ?)");
    else
        log("[%s] warp %s (entree de la carte) : %s", mod.c_str(), name ? name : "?",
            accepted ? "acceptee" : "refusee (changement de carte deja en cours ?)");
    return accepted;
}

// Tout de suite dans le thread du jeu, sinon au prochain tick.
int send(const std::string &mod, uint32_t map, const float *pos) {
    if (!api_map_name(map)) {
        log("[%s] warp 0x%08x refuse : aucune carte de ce nom dans la ROM", mod.c_str(), map);
        return 0;
    }
    if (game_ctx_current()) return request(mod, map, pos);
    std::vector<float> p(pos ? pos : nullptr, pos ? pos + 4 : nullptr);
    game_thread_post([mod, map, p] { request(mod, map, p.empty() ? nullptr : p.data()); });
    return 1;
}

} // namespace

__attribute__((noinline)) int api_warp(uint32_t map) {
    const std::string mod = runtime_caller(__builtin_return_address(0));
    const WarpPoint *w = point_of(map);
    return send(mod.empty() ? "?" : mod, map, w ? w->pos : nullptr);
}

__attribute__((noinline)) int api_warp_to(uint32_t map, float x, float y, float z, float angle) {
    const std::string mod = runtime_caller(__builtin_return_address(0));
    const float pos[4] = {x, y, z, angle};
    return send(mod.empty() ? "?" : mod, map, pos);
}
