#include "game_data.h"
#include "game_thread.h"
#include "logger.h"
#include "mod_runtime.h"

#include <cstring>
#include <functional>
#include <string>

namespace {

bool on_game() { return game_ctx_current() != nullptr; }

uint32_t call(uint32_t addr, uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0) {
    return on_game() ? api_game_call(addr, a0, a1, a2, 0) : 0;
}

uint32_t game_rd32(uint32_t addr) {
    uint32_t v = 0;
    if (uint8_t *mem = game_mem()) std::memcpy(&v, mem + addr, 4);
    return v;
}

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

// Dans le thread du jeu : tout de suite ; ailleurs : au prochain tick.
void run_or_post(std::function<void()> work) {
    if (on_game()) work();
    else game_thread_post(std::move(work));
}

} // namespace

int api_player_pos(float *out_xyz) {
    if (!out_xyz || !on_game()) return 0;
    const uint32_t mgr = game_rd32(YW3_MAP_MANAGER_PTR);
    const uint32_t h = call(YW3_PLAYER_HANDLE, 0, 0);
    if (!mgr || !h || ((h >> 16) & 0xff) != 1 || (h & 0xffff) >= 96) return 0;
    const uint32_t rec = mgr + YW3_MAP_CHARA_BASE + (h & 0xffff) * YW3_MAP_CHARA_SIZE + YW3_MAP_CHARA_POS;
    std::memcpy(out_xyz, game_mem() + rec, 12);
    return 1;
}

uint32_t api_flag_get(uint32_t id) { return call(YW3_FLAG_GET, id) != 0; }
uint32_t api_flag_byte_get(uint32_t id) { return call(YW3_FLAG_BYTE_GET, id) & 0xff; }
uint32_t api_money_get(void) { return call(YW3_PLAYER_GET_MONEY); }
uint32_t api_item_count(uint32_t item) { return call(YW3_ITEM_COUNT, item, 1, 0); }
uint32_t api_party_count(void) { return call(YW3_PARTY_COUNT, 2); }
int api_party_has(uint32_t yokai) { return call(YW3_PARTY_HAS, yokai, 0, 2) != 0; }

__attribute__((noinline)) void api_flag_set(uint32_t id, uint32_t value) {
    const std::string mod = caller_name(__builtin_return_address(0));
    value = value ? 1 : 0;
    run_or_post([mod, id, value] {
        api_game_call(YW3_FLAG_SET, id, 1, value, 0);
        log("[%s] drapeau 0x%08x = %u", mod.c_str(), id, value);
    });
}

__attribute__((noinline)) void api_flag_byte_set(uint32_t id, uint32_t value) {
    const std::string mod = caller_name(__builtin_return_address(0));
    value &= 0xff;
    run_or_post([mod, id, value] {
        api_game_call(YW3_FLAG_BYTE_SET, id, 1, value, 0);
        log("[%s] drapeau (octet) 0x%08x = %u", mod.c_str(), id, value);
    });
}

__attribute__((noinline)) void api_money_add(int32_t delta) {
    const std::string mod = caller_name(__builtin_return_address(0));
    run_or_post([mod, delta] {
        const uint32_t before = api_game_call(YW3_PLAYER_GET_MONEY, 0, 0, 0, 0);
        api_game_call(YW3_PLAYER_ADD_MONEY, 0, static_cast<uint32_t>(delta), 0, 0);
        log("[%s] argent %+d : %u -> %u", mod.c_str(), delta, before, api_game_call(YW3_PLAYER_GET_MONEY, 0, 0, 0, 0));
    });
}

namespace {
int give(const std::string &mod, uint32_t item, uint32_t count) {
    if (!api_game_call(YW3_ITEM_CONFIG, item, 0, 0, 0)) {
        log("[%s] objet 0x%08x refuse : inconnu du jeu", mod.c_str(), item);
        return 0;
    }
    if (!api_game_call(YW3_ITEM_CAN_ADD, item, count, 0, 0)) {
        log("[%s] objet 0x%08x x%u refuse : quantite maximale atteinte", mod.c_str(), item, count);
        return 0;
    }
    const int ok = api_game_call(YW3_ITEM_ADD, item, count, 0, 0) != 0;
    log("[%s] objet 0x%08x x%u : %s (%u possedes)", mod.c_str(), item, count, ok ? "ajoute" : "refuse",
        api_game_call(YW3_ITEM_COUNT, item, 1, 0, 0));
    return ok;
}
} // namespace

__attribute__((noinline)) int api_item_give(uint32_t item, uint32_t count) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!count) return 0;
    if (on_game()) return give(mod, item, count);
    game_thread_post([mod, item, count] { give(mod, item, count); });
    return 1;
}

__attribute__((noinline)) void api_item_remove(uint32_t item, uint32_t count) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!count) return;
    run_or_post([mod, item, count] {
        api_game_call(YW3_ITEM_REMOVE, item, count, 0, 0);
        log("[%s] objet 0x%08x -%u (%u possedes)", mod.c_str(), item, count,
            api_game_call(YW3_ITEM_COUNT, item, 1, 0, 0));
    });
}
