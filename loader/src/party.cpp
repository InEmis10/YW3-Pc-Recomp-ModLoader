#include "party.h"
#include "game_thread.h"
#include "logger.h"
#include "map_watch.h"
#include "mod_runtime.h"
#include "script.h"

#include <cstring>
#include <string>

namespace {

constexpr uint32_t kSlotHandle = 0x0013d020u;   // (_, liste, place, 0) -> poignée
constexpr uint32_t kRecordOf = 0x0013fea8u;     // (gestionnaire, poignée) -> fiche
constexpr uint32_t kYokaiManager = 0x00906248u; // [ ] + 16 = gestionnaire des fiches
constexpr uint32_t kOffParam = 8, kOffExp = 44, kOffLevel = 77;
constexpr uint32_t kCmdSetYokaiLevel = 15300u;

uint32_t game32(uint32_t addr) {
    uint32_t v = 0;
    if (uint8_t *mem = game_mem(); mem && addr && addr < 0x10000000u) std::memcpy(&v, mem + addr, 4);
    return v;
}

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

// Fiche et poignée de la place `slot` de l'équipe (thread du jeu). false si vide ou hors partie.
bool record_of(int slot, uint32_t &handle, uint32_t &record) {
    handle = record = 0;
    // hors partie, f_0013cf38 (données du joueur) finit en erreur fatale : il faut une carte chargée
    if (slot < 0 || slot >= 6 || !game_ctx_current() || !api_map_id()) return false;
    handle = api_game_call(kSlotHandle, 0, 0, static_cast<uint32_t>(slot), 0);
    const uint32_t mgr = game32(kYokaiManager) ? game32(game32(kYokaiManager) + 16) : 0;
    if (!handle || !mgr) return false;
    record = api_game_call(kRecordOf, mgr, handle, 0, 0);
    return record != 0 && record < 0x10000000u;
}

} // namespace

__attribute__((noinline)) int api_party_get(int slot, Yw3PartyMember *out) {
    if (out) std::memset(out, 0, sizeof *out);
    if (!game_ctx_current()) {
        log("[%s] party_get refuse : hors du thread du jeu (YW3_EVENT_GAME_TICK, run_on_game, minuteur)",
            caller_name(__builtin_return_address(0)).c_str());
        return 0;
    }
    uint32_t handle, record;
    if (!record_of(slot, handle, record)) return 0;
    if (out) {
        out->handle = handle;
        out->record = record;
        out->yokai = game32(record + kOffParam);
        out->exp = game32(record + kOffExp);
        out->level = static_cast<int>(game_mem()[record + kOffLevel]);
    }
    return 1;
}

__attribute__((noinline)) int api_party_set_level(int slot, int level) {
    if (!game_ctx_current()) {
        log("[%s] party_set_level refuse : hors du thread du jeu", caller_name(__builtin_return_address(0)).c_str());
        return 0;
    }
    uint32_t handle, record;
    if (!record_of(slot, handle, record)) return 0;
    if (level < 1) level = 1;
    if (level > 99) level = 99;
    // comme les scripts : set_yokai_level(poignée, niveau) met aussi à jour les stats
    api_script_call(kCmdSetYokaiLevel, "ui", handle, level);
    return 1;
}

__attribute__((noinline)) int api_party_set_exp(int slot, uint32_t exp) {
    if (!game_ctx_current()) {
        log("[%s] party_set_exp refuse : hors du thread du jeu", caller_name(__builtin_return_address(0)).c_str());
        return 0;
    }
    uint32_t handle, record;
    if (!record_of(slot, handle, record)) return 0;
    std::memcpy(game_mem() + record + kOffExp, &exp, 4);
    return 1;
}
