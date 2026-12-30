#include "fighters.h"
#include "battle.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "logger.h"
#include "mod_runtime.h"
#include "script.h"

#include <algorithm>
#include <cstring>
#include <functional>
#include <mutex>
#include <vector>

namespace {

constexpr int kFighters = 12;

// fiche d'un combattant (statut des champs : yw3_addrs_user.h)
constexpr uint32_t kLevel = 0x00, kHpMax = 0x02, kHp = 0x04, kHpMin = 0x06;
constexpr uint32_t kStats = 0x08;     // attaque, défense, esprit, vitesse (u16)
constexpr uint32_t kAltStats = 0x10;  // les mêmes, utilisées si kAltFlag != 0
constexpr uint32_t kAltFlag = 0x5e0;
constexpr uint32_t kSlots = 0x30, kSlotSize = 0x28, kSoulSlot = 4; // [+0] attaque, [+12] coût (u16), [+32] fiche
constexpr uint32_t kTile = 0x458, kFlags = 0x468, kHandle = 0x470, kParam = 0x478;
constexpr uint32_t kStatus = 0x4b8, kSoul = 0x5a2;
constexpr uint32_t kResist = 0x24, kWeak = 0x25, kTribe = 0x26; // éléments et tribu (u8)
constexpr uint32_t kGuard = 0x3e8;                               // chance de garde (u16)
constexpr uint32_t kParts = 0x4a0, kPartCount = 0x4a4;           // parties d'un boss : tableau, nombre (u8)
constexpr uint32_t kPhaseSet = 0x5c8, kPhase = 0x5cc;            // boss : jeu de phases, phase en cours (u8)
// dans une attaque (kSlots + n * kSlotSize) : lu par le jeu avant la fiche de la ROM
constexpr uint32_t kSlotCost = 0xc, kSlotPower = 0x10, kSlotElement = 0x14, kSlotHits = 0x15, kSlotConfig = 0x20;

constexpr uint32_t kFlagPresent = 1u, kFlagUndying = 0x400u;
constexpr uint32_t kFlagNoKo = 0x80000008u; // à 0 PV, un autre état remplace le K.-O. (parties de boss)
constexpr uint32_t kStatusKo = 1u, kStatusReserve = 0x10u;

// résultat du calcul d'une action (f_006967c4) : 17 coups de 0xa8 octets, puis l'en-tête
constexpr uint32_t kHitSize = 0xa8, kHitMax = 17;
constexpr uint32_t kResCommand = 0xd28, kResAbility = 0xd2c, kResAttacker = 0xd30, kResCount = 0xd3a;
constexpr uint32_t kHitTarget = 0x24, kHitFlags = 0x30, kHitDamage = 0x40, kHitHeal = 0x44, kHitCount = 0x48;
constexpr uint32_t kResAttackerPart = 0xd38;
constexpr uint32_t kHitEffects = 0x00, kHitTargetPart = 0x28, kHitResult = 0x38;
constexpr uint32_t kHitParts = 0x54, kHitPartMax = 16; // {u8 drapeaux, u8, u16 valeur} par coup d'un enchaînement
constexpr int kMaxAmount = 9999;

// action en tête de file (f_0068977c)
constexpr uint32_t kActCommand = 0x08, kActAbility = 0x0c, kActAttacker = 0x18, kActTarget = 0x1c, kActConfig = 0x64;
constexpr uint32_t kActAttackerPart = 0x78, kActTargetPart = 0x79;

// événements du monde (effets en cours) : liste chaînée d'indices dans deux tableaux
constexpr uint32_t kEvFirst = 0x04, kEvNodes = 0x10, kEvCapacity = 0x18, kEvPool = 0x1c;
constexpr uint32_t kEvSize = 0x38, kEvNodeSize = 6;
constexpr uint8_t kEvRemoved = 4, kEvEffect = 3;
constexpr int kIntervalDefault = 6; // poison et régénération, comme le jeu

// commandes de script du jeu (numéros, voir yw3_script.h)
constexpr uint32_t kCmdRunCommand = 15423; // (combattant, partie, attaque)
constexpr uint32_t kCmdRevive = 15723;     // (combattant, partie)

struct Callback {
    std::string mod;
    Yw3HitFn hit = nullptr;
    Yw3ActionFn action = nullptr;
    void *user = nullptr;
};

std::mutex g_mutex;
std::vector<Callback> g_on_hit, g_on_action;
RecompFn g_compute_original = nullptr, g_action_original = nullptr;
constexpr uint32_t kNoAction = 0xffffffffu;
uint32_t g_last_action = kNoAction; // numéro de la dernière action annoncée

struct Seen {
    uint32_t handle = 0;
    bool ko = false;
    int phase = 0;
};
Seen g_seen[kFighters];
uint32_t g_phase_set[kFighters] = {}; // jeu de phases compté dans g_phases (thread du jeu)
int g_phases[kFighters] = {};

template <typename T> T rd(uint32_t addr) {
    T v = 0;
    if (uint8_t *mem = game_mem(); mem && addr && addr < 0x10000000u) std::memcpy(&v, mem + addr, sizeof v);
    return v;
}
template <typename T> void wr(uint32_t addr, T v) {
    if (uint8_t *mem = game_mem(); mem && addr && addr < 0x10000000u) std::memcpy(mem + addr, &v, sizeof v);
}

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

uint32_t battle_base() {
    const uint32_t mgr = rd<uint32_t>(YW3_BATTLE_MANAGER_PTR);
    const uint32_t world = mgr ? rd<uint32_t>(mgr) : 0;
    return world ? world + YW3_BATTLE_FIGHTERS : 0;
}

int number_of(int index) { return index & 0xff; } // YW3_FIGHTER_PART
int part_of(int index) { return index >> 8 & 0xff; }

// Fiche du combattant ou d'une partie, 0 s'il n'y en a pas (hors combat, place vide).
uint32_t fighter_addr(int index) {
    if (index < 0 || index > 0xffff || number_of(index) >= kFighters || !api_battle_current(nullptr)) return 0;
    const uint32_t base = battle_base();
    if (!base) return 0;
    uint32_t f = base + static_cast<uint32_t>(number_of(index)) * YW3_FIGHTER_SIZE;
    const uint32_t part = static_cast<uint32_t>(part_of(index)), parts = rd<uint32_t>(f + kParts); // comme f_006b0a08
    if (const uint32_t count = rd<uint8_t>(f + kPartCount); parts && count >= 2) {
        if (part >= count) return 0;
        f = rd<uint32_t>(parts + part * 4);
        if (!f) return 0;
    } else if (part) {
        return 0;
    }
    if (!(rd<uint32_t>(f + kFlags) & kFlagPresent) || !rd<uint32_t>(f + kHandle) || !rd<uint16_t>(f + kHpMax)) return 0;
    return f;
}

int index_of(uint32_t handle) {
    const uint32_t base = battle_base();
    if (!handle || !base) return -1;
    for (int i = 0; i < kFighters; ++i)
        if (rd<uint32_t>(base + static_cast<uint32_t>(i) * YW3_FIGHTER_SIZE + kHandle) == handle) return i;
    return -1;
}

int attack_kind(uint32_t config) { return config ? rd<uint16_t>(config + 0x12) >> 3 & 15 : 0; }
int attack_category(uint32_t config) { return config ? rd<uint16_t>(config + 0x12) >> 7 & 15 : -1; }

// Fait le travail tout de suite dans le thread du jeu, sinon au prochain tick (1 = envoyé).
int run_or_post(const std::function<int()> &work) {
    if (game_ctx_current()) return work();
    game_thread_post([work] { work(); });
    return 1;
}

int refused(const std::string &mod, const char *what, int index) {
    log("[%s] %s refuse : pas de combattant %d, partie %d (hors combat, ou place vide)", mod.c_str(), what,
        number_of(index), part_of(index));
    return 0;
}

// --- effets -------------------------------------------------------------------------------------

// Événement « effet en cours » de ce combattant, 0 si le jeu n'en garde pas (parcours de f_007d8fb4).
uint32_t effect_event(uint32_t fighter, int part, int effect) {
    const uint32_t mgr = rd<uint32_t>(YW3_BATTLE_MANAGER_PTR);
    const uint32_t world = mgr ? rd<uint32_t>(mgr) : 0;
    if (!world) return 0;
    const uint32_t pool = rd<uint32_t>(world + kEvPool), nodes = pool + rd<uint32_t>(world + kEvNodes);
    const uint32_t capacity = rd<uint16_t>(world + kEvCapacity), handle = rd<uint32_t>(fighter + kHandle);
    if (!pool) return 0;
    uint32_t n = rd<uint16_t>(world + kEvFirst);
    for (uint32_t seen = 0; n < capacity && seen < capacity; ++seen, n = rd<uint16_t>(nodes + n * kEvNodeSize + 2)) {
        const uint32_t ev = pool + n * kEvSize;
        if (rd<uint8_t>(ev + 9) & kEvRemoved || rd<uint8_t>(ev + 0xa) != kEvEffect) continue;
        if (rd<uint32_t>(ev + 0xc) == handle && rd<uint8_t>(ev + 0xb) == part && rd<uint64_t>(ev) >> effect & 1) return ev;
    }
    return 0;
}

bool effect_valid(const std::string &mod, const char *what, int effect) {
    if (effect > YW3_EFFECT_KO && effect < YW3_EFFECT_COUNT && effect != YW3_EFFECT_RESERVE) return true;
    log("[%s] %s refuse : effet %d (1 a 59, sauf 4 ; K.-O. : fighter_ko)", mod.c_str(), what, effect);
    return false;
}

// Nombre de phases d'un boss (battle_boss_config) ; thread du jeu.
int count_phases(uint32_t set) {
    const uint32_t mgr = rd<uint32_t>(YW3_BOSS_PHASES_PTR);
    const uint32_t table = mgr ? rd<uint32_t>(mgr + 0x10) : 0;
    const uint32_t record = set && table ? api_game_call(YW3_BOSS_PHASES_FIND, table, set, 0, 0) : 0;
    return record ? rd<uint16_t>(record + 8) : 0;
}

// --- coups --------------------------------------------------------------------------------------

// Répartit la nouvelle valeur sur les coups d'un enchaînement, dans les mêmes proportions.
void spread(uint32_t hit, int before, int after) {
    int count = std::min<int>(rd<uint16_t>(hit + kHitCount), kHitPartMax);
    if (count == 0) {
        count = 1;
        wr<uint16_t>(hit + kHitCount, 1);
    }
    int left = after;
    for (int i = 0; i < count; ++i) {
        const uint32_t value = hit + kHitParts + static_cast<uint32_t>(i) * 4 + 2;
        int v = i == count - 1 ? left : before > 0 ? rd<uint16_t>(value) * after / before : 0;
        v = std::clamp(v, 0, left);
        wr<uint16_t>(value, static_cast<uint16_t>(v));
        left -= v;
    }
}

struct HitCall {
    Yw3HitFn fn;
    Yw3Hit *hit;
    void *user;
};
void hit_trampoline(void *p) {
    const HitCall *c = static_cast<const HitCall *>(p);
    c->fn(c->hit, c->user);
}

struct ActionCall {
    Yw3ActionFn fn;
    Yw3Action *action;
    void *user;
};
void action_trampoline(void *p) {
    const ActionCall *c = static_cast<const ActionCall *>(p);
    c->fn(c->action, c->user);
}

std::vector<Callback> callbacks(const std::vector<Callback> &from) {
    std::lock_guard<std::mutex> lock(g_mutex);
    return from; // copie : un rappel peut en déclarer un autre
}

void compute_detour(Ctx *ctx) {
    const uint32_t result = ctx->r[1], action = ctx->r[2];
    g_compute_original(ctx);
    if (!ctx->r[0] || !result) return;
    const std::vector<Callback> list = callbacks(g_on_hit);
    if (list.empty()) return;

    const uint32_t count = std::min<uint32_t>(rd<uint16_t>(result + kResCount), kHitMax);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t at = result + i * kHitSize;
        Yw3Hit h{};
        h.attacker = index_of(rd<uint32_t>(result + kResAttacker));
        h.target = index_of(rd<uint32_t>(at + kHitTarget));
        h.command = rd<uint32_t>(result + kResCommand);
        h.ability = rd<uint32_t>(result + kResAbility);
        const uint32_t config = action ? rd<uint32_t>(action + kActConfig) : 0;
        h.kind = attack_kind(config);
        h.category = attack_category(config);
        h.attacker_part = rd<uint8_t>(result + kResAttackerPart);
        h.target_part = rd<uint8_t>(at + kHitTargetPart);
        h.effects = rd<uint64_t>(at + kHitEffects);
        h.result = rd<uint32_t>(at + kHitResult) & 0x3f;
        for (uint32_t k = 0; k < std::min<uint32_t>(rd<uint16_t>(at + kHitCount), kHitPartMax); ++k)
            h.result |= rd<uint16_t>(at + kHitParts + k * 4) & (YW3_RESULT_WEAK | YW3_RESULT_RESIST);
        h.flags = rd<uint32_t>(at + kHitFlags);
        h.count = rd<uint16_t>(at + kHitCount);
        h.damage = rd<uint16_t>(at + kHitDamage);
        h.heal = rd<uint16_t>(at + kHitHeal);
        h.record = at;
        const int damage = h.damage, heal = h.heal;
        const uint64_t effects = h.effects;
        for (const Callback &c : list) {
            if (!runtime_fault(c.mod).empty()) continue;
            HitCall call{c.hit, &h, c.user};
            runtime_call(c.mod, hit_trampoline, &call); // protégé
        }
        h.damage = std::clamp(h.damage, 0, kMaxAmount);
        h.heal = std::clamp(h.heal, 0, kMaxAmount);
        uint32_t flags = rd<uint32_t>(at + kHitFlags);
        if (h.damage != damage) {
            wr<uint16_t>(at + kHitDamage, static_cast<uint16_t>(h.damage));
            if (h.damage) flags |= YW3_HIT_DAMAGE;
        }
        if (h.heal != heal) {
            wr<uint16_t>(at + kHitHeal, static_cast<uint16_t>(h.heal));
            if (h.heal) flags |= YW3_HIT_HEAL;
        }
        if (h.damage != damage) spread(at, damage, h.damage);
        else if (h.heal != heal && !h.damage) spread(at, heal, h.heal);
        wr<uint32_t>(at + kHitFlags, flags);
        if (h.effects != effects) wr<uint64_t>(at + kHitEffects, h.effects & effects); // en retirer seulement
    }
}

void action_detour(Ctx *ctx) {
    const uint32_t action = ctx->r[1];
    const uint32_t config = action ? rd<uint32_t>(action + kActConfig) : 0;
    const uint32_t number = action ? rd<uint32_t>(action) : 0;
    if (config && number != g_last_action) { // une seule annonce, même si le jeu repasse sur la même action
        g_last_action = number;
        const std::vector<Callback> list = callbacks(g_on_action);
        if (!list.empty()) {
            Yw3Action a{};
            a.attacker = index_of(rd<uint32_t>(action + kActAttacker));
            a.target = index_of(rd<uint32_t>(action + kActTarget));
            a.command = rd<uint32_t>(action + kActCommand);
            a.ability = rd<uint32_t>(action + kActAbility);
            a.kind = attack_kind(config);
            a.category = attack_category(config);
            a.attacker_part = rd<uint8_t>(action + kActAttackerPart);
            a.target_part = rd<uint8_t>(action + kActTargetPart);
            a.record = action;
            const int target = a.target, target_part = a.target_part;
            std::string by;
            for (const Callback &c : list) {
                if (!runtime_fault(c.mod).empty()) continue;
                const int before = a.cancel;
                ActionCall call{c.action, &a, c.user};
                runtime_call(c.mod, action_trampoline, &call); // protégé
                if (a.cancel && !before) by = c.mod;
            }
            if (a.cancel) {
                log("[%s] combat : attaque 0x%08x du combattant %d bloquee", by.c_str(), a.command, a.attacker);
                wr<uint32_t>(action + kActConfig, 0);
            } else if (a.target != target || a.target_part != target_part) {
                const int part = a.target != target && a.target_part == target_part ? 0 : a.target_part;
                const uint32_t f = a.target < 0 || part < 0 || part > 0xff ? 0 : fighter_addr(YW3_FIGHTER_PART(a.target, part));
                if (f) {
                    wr<uint32_t>(action + kActTarget, rd<uint32_t>(f + kHandle));
                    wr<uint8_t>(action + kActTargetPart, static_cast<uint8_t>(part));
                } else {
                    log("combat : cible %d, partie %d impossible, celle du jeu est gardee", a.target, part);
                }
            }
        }
    }
    g_action_original(ctx);
}

} // namespace

void fighters_install(RecompFn (*find)(uint32_t)) {
    hooks_set_owner("yw3_modloader");
    if (RecompFn f = find(YW3_BATTLE_COMPUTE);
        !f || !hooks_add(YW3_BATTLE_COMPUTE, f, compute_detour, &g_compute_original))
        log("chargeur : on_hit indisponible (0x%08x)", YW3_BATTLE_COMPUTE);
    if (RecompFn f = find(YW3_BATTLE_ACTION);
        !f || !hooks_add(YW3_BATTLE_ACTION, f, action_detour, &g_action_original))
        log("chargeur : on_action indisponible (0x%08x)", YW3_BATTLE_ACTION);
    hooks_set_owner("?");
}

void fighters_reset() {
    for (Seen &s : g_seen) s = {};
    g_last_action = kNoAction;
    for (int i = 0; i < kFighters; ++i) g_phase_set[i] = 0, g_phases[i] = 0;
}

void fighters_tick() {
    for (int i = 0; i < kFighters; ++i) {
        const uint32_t f = fighter_addr(i);
        Seen now;
        if (f) {
            now.handle = rd<uint32_t>(f + kHandle);
            now.ko = rd<uint32_t>(f + kStatus) & kStatusKo;
            const uint32_t set = rd<uint32_t>(f + kPhaseSet);
            if (set != g_phase_set[i]) {
                g_phase_set[i] = set;
                g_phases[i] = count_phases(set);
            }
            now.phase = set ? rd<uint8_t>(f + kPhase) : 0;
        }
        const Seen before = g_seen[i];
        g_seen[i] = now; // avant les rappels : ils peuvent modifier le combattant
        if (now.handle && now.handle != before.handle) runtime_fire(YW3_EVENT_FIGHTER_JOIN, {}, static_cast<uint32_t>(i));
        if (now.ko && !(before.ko && before.handle == now.handle))
            runtime_fire(YW3_EVENT_FIGHTER_KO, {}, static_cast<uint32_t>(i));
        if (before.handle == now.handle && before.phase && now.phase && now.phase != before.phase) {
            log("combat : le boss %d passe de la phase %d a la phase %d", i, before.phase, now.phase);
            runtime_fire(YW3_EVENT_BOSS_PHASE, {}, static_cast<uint32_t>(i));
        }
    }
}

void fighters_forget(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase_if(g_on_hit, [&](const Callback &c) { return c.mod == mod; });
    std::erase_if(g_on_action, [&](const Callback &c) { return c.mod == mod; });
}

int api_fighter_get(int index, Yw3Fighter *out) {
    if (out) std::memset(out, 0, sizeof *out);
    const uint32_t f = fighter_addr(index);
    if (!f) return 0;
    if (!out) return 1;
    const uint32_t flags = rd<uint32_t>(f + kFlags), status = rd<uint32_t>(f + kStatus);
    const uint32_t stats = f + (rd<uint8_t>(f + kAltFlag) ? kAltStats : kStats);
    out->index = index;
    out->yokai = rd<uint32_t>(f + kParam);
    out->handle = rd<uint32_t>(f + kHandle);
    out->record = f;
    out->level = rd<uint8_t>(f + kLevel);
    out->hp = rd<uint16_t>(f + kHp);
    out->hp_max = rd<uint16_t>(f + kHpMax);
    out->hp_min = rd<uint16_t>(f + kHpMin);
    out->attack = rd<uint16_t>(stats);
    out->defense = rd<uint16_t>(stats + 2);
    out->spirit = rd<uint16_t>(stats + 4);
    out->speed = rd<uint16_t>(stats + 6);
    out->soul = rd<int16_t>(f + kSoul);
    out->soul_max = rd<uint16_t>(f + kSlots + kSoulSlot * kSlotSize + 12);
    out->ko = (status & kStatusKo) != 0;
    out->reserve = (status & kStatusReserve) != 0;
    out->undying = (flags & kFlagUndying) != 0;
    out->tile = rd<int32_t>(f + kTile);
    out->effects = rd<uint64_t>(f + kStatus);
    out->part = part_of(index);
    out->parts = 1;
    const uint32_t body = battle_base() + static_cast<uint32_t>(number_of(index)) * YW3_FIGHTER_SIZE;
    if (rd<uint32_t>(body + kParts)) out->parts = std::max<int>(1, rd<uint8_t>(body + kPartCount));
    if (rd<uint32_t>(f + kPhaseSet)) {
        out->phase = rd<uint8_t>(f + kPhase);
        out->phases = g_phases[number_of(index)];
    }
    out->resist = rd<uint8_t>(f + kResist);
    out->weak = rd<uint8_t>(f + kWeak);
    out->tribe = rd<uint8_t>(f + kTribe);
    out->guard = rd<uint16_t>(f + kGuard);
    for (int i = 0; i < 8; ++i) {
        const uint32_t slot = f + kSlots + static_cast<uint32_t>(i) * kSlotSize;
        out->commands[i] = rd<uint32_t>(slot + 32) ? rd<uint32_t>(slot) : 0;
    }
    return 1;
}

__attribute__((noinline)) int api_fighter_set(int index, int what, int value) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (what < 0 || what >= YW3_FIGHTER_FIELD_COUNT) {
        log("[%s] fighter_set refuse : champ %d inconnu", mod.c_str(), what);
        return 0;
    }
    return run_or_post([mod, index, what, value] {
        const uint32_t f = fighter_addr(index);
        if (!f) return refused(mod, "fighter_set", index);
        const int hp_max = rd<uint16_t>(f + kHpMax);
        const uint16_t v = static_cast<uint16_t>(std::clamp(value, 0, kMaxAmount));
        auto stat = [&](uint32_t n) {
            wr<uint16_t>(f + kStats + n * 2, v);
            if (rd<uint8_t>(f + kAltFlag)) wr<uint16_t>(f + kAltStats + n * 2, v);
        };
        switch (what) {
        case YW3_FIGHTER_HP: // jamais 0 ici : un combattant à 0 PV sans K.-O. bloquerait le combat
            api_game_call(YW3_FIGHTER_SET_HP, f, static_cast<uint32_t>(std::clamp(value, 1, hp_max)), 0, 0);
            break;
        case YW3_FIGHTER_HP_MAX:
            wr<uint16_t>(f + kHpMax, std::max<uint16_t>(v, 1));
            if (rd<uint16_t>(f + kHp) > std::max<uint16_t>(v, 1))
                api_game_call(YW3_FIGHTER_SET_HP, f, std::max<uint16_t>(v, 1), 0, 0);
            break;
        case YW3_FIGHTER_HP_MIN: wr<uint16_t>(f + kHpMin, static_cast<uint16_t>(std::min<int>(v, hp_max))); break;
        case YW3_FIGHTER_ATTACK: stat(0); break;
        case YW3_FIGHTER_DEFENSE: stat(1); break;
        case YW3_FIGHTER_SPIRIT: stat(2); break;
        case YW3_FIGHTER_SPEED: stat(3); break;
        case YW3_FIGHTER_SOUL: {
            const int max = rd<uint16_t>(f + kSlots + kSoulSlot * kSlotSize + 12);
            wr<uint16_t>(f + kSoul, static_cast<uint16_t>(std::clamp(value, 0, max)));
            break;
        }
        case YW3_FIGHTER_UNDYING: {
            const uint32_t flags = rd<uint32_t>(f + kFlags);
            wr<uint32_t>(f + kFlags, value ? flags | kFlagUndying : flags & ~kFlagUndying);
            break;
        }
        case YW3_FIGHTER_WEAK:
        case YW3_FIGHTER_RESIST:
            if (value < YW3_ELEMENT_NONE || value > YW3_ELEMENT_HEAL) {
                log("[%s] fighter_set refuse : element %d (0 a 9)", mod.c_str(), value);
                return 0;
            }
            wr<uint8_t>(f + (what == YW3_FIGHTER_WEAK ? kWeak : kResist), static_cast<uint8_t>(value));
            break;
        case YW3_FIGHTER_GUARD: wr<uint16_t>(f + kGuard, static_cast<uint16_t>(std::clamp(value, 0, 100))); break;
        case YW3_FIGHTER_PHASE: {
            const int phases = count_phases(rd<uint32_t>(f + kPhaseSet));
            if (value < 1 || value > phases) {
                log("[%s] fighter_set refuse : phase %d, le combattant %d en a %d", mod.c_str(), value, number_of(index), phases);
                return 0;
            }
            return api_game_call(YW3_BOSS_SET_PHASE, f, static_cast<uint32_t>(value), 0, 0) ? 1 : 0;
        }
        default: return 0;
        }
        return 1;
    });
}

__attribute__((noinline)) int api_fighter_stat(int index, int what) {
    // numéros des caractéristiques pour f_007daeec
    const uint32_t n = what == YW3_FIGHTER_ATTACK ? 4 : what == YW3_FIGHTER_SPIRIT ? 5
                     : what == YW3_FIGHTER_DEFENSE ? 6 : what == YW3_FIGHTER_SPEED ? 7 : 0;
    if (!game_ctx_current() || !n) {
        log("[%s] fighter_stat refuse : %s", caller_name(__builtin_return_address(0)).c_str(),
            n ? "hors du thread du jeu" : "attaque, esprit, defense ou vitesse seulement");
        return 0;
    }
    const uint32_t f = fighter_addr(index);
    return f ? static_cast<int>(api_game_call(YW3_FIGHTER_STAT, f, n, 0, 0) & 0xffff) : 0;
}

__attribute__((noinline)) int api_fighter_ko(int index) {
    const std::string mod = caller_name(__builtin_return_address(0));
    return run_or_post([mod, index] {
        const uint32_t f = fighter_addr(index);
        if (!f) return refused(mod, "fighter_ko", index);
        if (rd<uint32_t>(f + kStatus) & kStatusKo) return 0; // déjà K.-O.
        if (rd<uint32_t>(f + kFlags) & kFlagNoKo) {
            log("[%s] fighter_ko refuse : le combattant %d (partie de boss) ne se met pas K.-O. ainsi", mod.c_str(), index);
            return 0;
        }
        // comme le poison du jeu (f_006bbe78) : 0 PV, puis K.-O. sans attaquant
        api_game_call(YW3_FIGHTER_SET_HP, f, 0, 0, 0);
        api_game_call(YW3_FIGHTER_KNOCK_OUT, f, 0, 0, 0);
        log("[%s] combat : combattant %d mis K.-O.", mod.c_str(), index);
        return 1;
    });
}

__attribute__((noinline)) int api_fighter_revive(int index) {
    const std::string mod = caller_name(__builtin_return_address(0));
    return run_or_post([mod, index] {
        if (!fighter_addr(index)) return refused(mod, "fighter_revive", index);
        const int ok = api_script_call(kCmdRevive, "ii", number_of(index), part_of(index)) != 0;
        log("[%s] combat : combattant %d ranime (%s)", mod.c_str(), index, ok ? "debout" : "toujours K.-O.");
        return ok;
    });
}

__attribute__((noinline)) int api_fighter_command(int index, uint32_t command) {
    const std::string mod = caller_name(__builtin_return_address(0));
    return run_or_post([mod, index, command] {
        const uint32_t f = fighter_addr(index);
        if (!f || !command) return refused(mod, "fighter_command", index);
        if (rd<uint32_t>(f + kStatus) & kStatusKo) {
            log("[%s] fighter_command refuse : combattant %d K.-O.", mod.c_str(), index);
            return 0;
        }
        const int ok = api_script_call(kCmdRunCommand, "iiu", number_of(index), part_of(index), command) != 0;
        log("[%s] combat : attaque 0x%08x demandee au combattant %d", mod.c_str(), command, index);
        return ok;
    });
}

__attribute__((noinline)) int api_fighter_effect(int index, int effect, int strength, int turns) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!effect_valid(mod, "fighter_effect", effect)) return 0;
    return run_or_post([mod, index, effect, strength, turns] {
        const uint32_t f = fighter_addr(index);
        if (!f) return refused(mod, "fighter_effect", index);
        const uint64_t mask = 1ull << effect;
        const bool repeats = effect == YW3_EFFECT_POISON || effect == YW3_EFFECT_REGEN;
        const uint32_t args[4] = {f, 0, static_cast<uint32_t>(mask), static_cast<uint32_t>(mask >> 32)};
        const uint32_t stack[12] = {
            rd<uint32_t>(f + kHandle), static_cast<uint32_t>(part_of(index)), // posé par lui-même
            turns > 0 ? static_cast<uint32_t>(turns) : 0xffffffffu,
            1u, // la durée baisse à chaque action du combat
            repeats ? static_cast<uint32_t>(kIntervalDefault) : 0xffffffffu,
        };
        game_call_stack(YW3_FIGHTER_ADD_EFFECT, args, static_cast<float>(std::clamp(strength, 0, 100)), stack, 12);
        const int ok = rd<uint64_t>(f + kStatus) >> effect & 1;
        log("[%s] combat : effet %d %s sur le combattant %d (force %d, duree %d)", mod.c_str(), effect,
            ok ? "pose" : "refuse par le jeu", number_of(index), strength, turns);
        return ok;
    });
}

__attribute__((noinline)) int api_fighter_effect_remove(int index, int effect) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!effect_valid(mod, "fighter_effect_remove", effect)) return 0;
    return run_or_post([mod, index, effect] {
        const uint32_t f = fighter_addr(index);
        if (!f) return refused(mod, "fighter_effect_remove", index);
        const uint64_t mask = 1ull << effect;
        api_game_call(YW3_FIGHTER_REMOVE_EFFECT, f, 0, static_cast<uint32_t>(mask), static_cast<uint32_t>(mask >> 32));
        log("[%s] combat : effet %d retire du combattant %d", mod.c_str(), effect, number_of(index));
        return 1;
    });
}

int api_fighter_effect_get(int index, int effect, Yw3Effect *out) {
    if (out) std::memset(out, 0, sizeof *out);
    const uint32_t f = fighter_addr(index);
    if (!f || effect < 0 || effect >= YW3_EFFECT_COUNT || !(rd<uint64_t>(f + kStatus) >> effect & 1)) return 0;
    if (!out) return 1;
    out->source = -1;
    if (const uint32_t ev = effect_event(f, part_of(index), effect)) {
        out->strength = static_cast<int>(rd<float>(ev + 0x24));
        out->duration = rd<int32_t>(ev + 0x14);
        out->turns = rd<int32_t>(ev + 0x18);
        out->interval = rd<int32_t>(ev + 0x1c);
        out->source = index_of(rd<uint32_t>(ev + 0x10));
    }
    return 1;
}

int api_fighter_attack_get(int index, int slot, Yw3Attack *out) {
    if (out) std::memset(out, 0, sizeof *out);
    const uint32_t f = fighter_addr(index);
    if (!f || slot < 0 || slot > 7) return 0;
    const uint32_t s = f + kSlots + static_cast<uint32_t>(slot) * kSlotSize;
    const uint32_t ability = rd<uint32_t>(s + kSlotConfig);
    if (!ability) return 0;
    if (!out) return 1;
    out->command = rd<uint32_t>(s);
    out->ability = rd<uint32_t>(ability);
    // fiche de la commande : table du jeu, lisible seulement dans son thread
    const uint32_t config = game_ctx_current() ? api_game_call(YW3_BATTLE_COMMAND_FIND, out->command, 0, 0, 0) : 0;
    out->category = attack_category(config);
    out->kind = attack_kind(config);
    out->power = rd<float>(s + kSlotPower);
    out->hits = rd<uint8_t>(s + kSlotHits);
    out->element = rd<uint8_t>(s + kSlotElement);
    out->cost = rd<uint16_t>(s + kSlotCost);
    return 1;
}

__attribute__((noinline)) int api_fighter_attack_set(int index, int slot, const Yw3Attack *attack) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!attack || slot < 0 || slot > 7 || attack->element < 0 || attack->element > YW3_ELEMENT_HEAL ||
        !(attack->power >= 0.0f && attack->power <= kMaxAmount)) {
        log("[%s] fighter_attack_set refuse : attaque %d, puissance ou element hors limites", mod.c_str(), slot);
        return 0;
    }
    return run_or_post([mod, index, slot, a = *attack] {
        const uint32_t f = fighter_addr(index);
        const uint32_t s = f + kSlots + static_cast<uint32_t>(slot) * kSlotSize;
        if (!f || !rd<uint32_t>(s + kSlotConfig)) return refused(mod, "fighter_attack_set", index);
        wr<float>(s + kSlotPower, a.power);
        wr<uint8_t>(s + kSlotHits, static_cast<uint8_t>(std::clamp(a.hits, 1, static_cast<int>(kHitPartMax))));
        wr<uint8_t>(s + kSlotElement, static_cast<uint8_t>(a.element));
        wr<uint16_t>(s + kSlotCost, static_cast<uint16_t>(std::clamp(a.cost, 0, kMaxAmount)));
        return 1;
    });
}

__attribute__((noinline)) int api_on_hit(Yw3HitFn fn, void *user) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!fn) return 0;
    std::lock_guard<std::mutex> lock(g_mutex);
    g_on_hit.push_back({mod, fn, nullptr, user});
    return 1;
}

__attribute__((noinline)) int api_on_action(Yw3ActionFn fn, void *user) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!fn) return 0;
    std::lock_guard<std::mutex> lock(g_mutex);
    g_on_action.push_back({mod, nullptr, fn, user});
    return 1;
}
