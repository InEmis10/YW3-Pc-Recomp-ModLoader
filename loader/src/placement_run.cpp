#include "placement_run.h"
#include "battle.h"
#include "game_data.h"
#include "game_thread.h"
#include "hook_chain.h"
#include "input_block.h"
#include "logger.h"
#include "map_watch.h"
#include "placements.h"
#include "base_scene.h"
#include "save_ext.h"
#include "script.h"
#include "toasts.h"
#include "triggers.h"
#include "warp.h"

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>
#include <set>
#include <unordered_map>

namespace {

constexpr uint32_t kRunTrigger = 0x00528fc0u; // (r0 = résultat, r2 = pointeurs des arguments) ; YW3_EVT_RUN_TRIGGER
constexpr uint32_t kSetResult = 0x0070664cu;  // (résultat, entier)
// Le jeu garde ici l'état de la scène en cours (fenêtre de dialogue comprise) : 1 ou 2 à +44 tant qu'elle dure,
// comme la commande 13623 (« is_event_not_over ») le lit.
constexpr uint32_t kEvents = 0x00906210u, kOffEventState = 44;
// Commandes des scripts. RunNpcEvent(personnage, 1) du jeu : display_special_scene x 2, puis reserve_event("ev98_0010").
constexpr uint32_t kReserveEvent = 13608, kSceneParameter = 13010;
// UpdateMapNpcIcon du jeu : 2 choisit à nouveau la réplique de chacun (et son icône), 8 et 9 les repères des cartes.
constexpr uint32_t kUpdateMap = 14125;
// Notre scène (base_scene.h) : paramètres quête, 1 proposer ou 2 terminer ; elle écrit où elle en est dans le troisième.
constexpr uint32_t kSceneReport = 0x00933dd0u + 8; // 0 pas lancée, 1 lancée, 2 allée au bout
constexpr uint64_t kPause = 400;       // ms de calme après un combat ou une téléportation, avant l'étape suivante
constexpr uint64_t kAfterFight = 1500; // ms : l'écran revient du noir après un combat ou une téléportation
constexpr uint64_t kNoAnswer = 5000;   // ms : le jeu n'a pas montré le dialogue ou la scène demandés
constexpr uint64_t kNoFight = 20000;   // ms : le combat ou la téléportation n'a pas eu lieu
constexpr uint64_t kAgain = 2000;      // ms : une zone ne repart pas aussitôt
constexpr uint64_t kHold = 3000;       // ms : au plus, commandes coupées entre deux étapes
constexpr uint64_t kOpening = 800;     // ms : et pendant que le menu d'une quête s'ouvre
const wchar_t *const kFile = L"Data\\mods\\yw3_modloader_placements.txt";

using Step = PlacementStep;

struct Item {
    Placement p;
    uint32_t done = 0; // empreinte retenue quand l'enchaînement est terminé
    uint64_t last = 0; // dernier départ
    bool used = false; // zone : il faut en sortir avant qu'elle resserve (après un combat, le joueur revient dedans)
    uint64_t out = 0;  // zone : depuis quand le joueur en est sorti
};

// Ce que désigne un identifiant reçu par RunTrigger.
struct Mark {
    enum Kind { visible, say, end } kind;
    Item *it;
    int step, exit;
};

// L'enchaînement en cours : un seul à la fois.
struct Chain {
    Item *it = nullptr;
    int step = -1;
    enum Wait { pause, talk, battle, scene, warp } wait = pause;
    uint64_t at = 0; // pause : heure de l'étape suivante ; sinon : heure limite
    bool told = false; // personnage donné à la scène de dialogue : à remettre à zéro
    uint64_t calm = 0; // pause : ms à attendre depuis la dernière scène. 0 : comme les scripts du jeu, qui les enchaînent aussitôt
};

std::vector<Item> g_items; // ne change plus de taille après placement_install
std::unordered_map<uint32_t, Mark> g_marks;
std::mutex g_mutex; // g_done et g_saved
std::set<uint32_t> g_done; // enchaînements terminés dans la partie en cours
std::map<int, std::set<uint32_t>> g_saved; // partie -> terminés à sa dernière sauvegarde
Chain g_chain; // thread du jeu
uint64_t g_offer_at = 0; // départ de la dernière scène « proposer »
std::atomic<bool> g_forget{false}; // autre partie, ou écran titre
RecompFn g_original;

uint32_t game32(uint32_t addr) {
    uint32_t v = 0;
    if (uint8_t *mem = game_mem(); mem && addr && addr < 0x10000000u) std::memcpy(&v, mem + addr, 4);
    return v;
}

bool is_done(const Item &it) {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_done.count(it.done) != 0;
}

void mark_done(const Item &it) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_done.insert(it.done);
}

const Step &step_of(const Item &it, int n) { return it.p.steps[static_cast<size_t>(n)]; }

void say_log(const Item &it, int step, const char *what) {
    log("enchainement : [%s] \"%s\", etape \"%s\" : %s", it.p.mod.c_str(), it.p.id.c_str(), step < 0 ? "?" : step_of(it, step).name.c_str(), what);
}

bool passes(const Step &s) { // « si »
    const uint32_t count = static_cast<uint32_t>(s.count);
    switch (s.what) {
    case Step::has_item: return api_item_count(s.id) >= count;
    case Step::has_money: return api_money_get() >= count;
    case Step::has_flag: return api_flag_get(s.id) != 0;
    case Step::has_yokai: return api_party_has(s.id) != 0;
    case Step::has_quest: return api_quest_get(s.id) >= s.count;
    }
    return false;
}

// Le dialogue par lequel un personnage commence quand on lui parle ; -1 : sa réplique par défaut.
int first_talk(const Item &it) {
    int n = 0;
    for (size_t guard = 0; n >= 0 && guard <= it.p.steps.size(); ++guard) {
        const Step &s = step_of(it, n);
        if (s.kind == Step::talk) return n;
        if (s.kind != Step::test) return -1;
        n = s.next[passes(s) ? 0 : 1];
    }
    return -1;
}

// Le jeu choisit aussi l'icône au-dessus du personnage avec cette réponse, à la fin de chaque scène : entre deux étapes,
// il faut donc déjà donner la réplique suivante, et celle de chaque autre personnage.
int talking_step(const Item &it) {
    if (g_chain.it == &it && g_chain.step >= 0 && (g_chain.wait == Chain::talk || step_of(it, g_chain.step).kind == Step::talk)) return g_chain.step;
    return is_done(it) ? -1 : first_talk(it);
}

void go_on(Item &it, int step, uint64_t delay) {
    const bool told = g_chain.told;
    g_chain = {&it, step, Chain::pause, GetTickCount64() + delay, told, delay ? kPause : 0};
}

void stop_chain(const char *why) {
    if (why) say_log(*g_chain.it, g_chain.step, why);
    if (g_chain.told) {
        api_script_call(kSceneParameter, "ii", 0, 0);
        api_script_call(kSceneParameter, "ii", 1, 0);
    }
    g_chain = {};
    for (const int what : {2, 8, 9}) api_script_call(kUpdateMap, "i", what); // l'enchaînement a pu changer une quête ou un drapeau
}

// La scène d'une étape « proposer » ou « terminer » est finie. Renvoie la sortie. Si le jeu ne l'a pas montrée, la quête
// avance quand même : un mod reste jouable.
size_t quest_scene_ended(const Step &s) {
    const int want = s.kind == Step::offer ? 2 : 255;
    const uint32_t report = game32(kSceneReport);
    if (report != 2 || (s.kind == Step::complete && api_quest_get(s.id) != want)) {
        say_log(*g_chain.it, g_chain.step, report == 0 ? "ERREUR : le jeu n'a pas lance la scene de quete, etape changee sans elle"
                                                       : "ERREUR : la scene de quete s'est arretee en route, etape changee sans elle");
        api_quest_set(s.id, static_cast<uint32_t>(want));
    }
    const bool done = api_quest_get(s.id) >= want;
    say_log(*g_chain.it, g_chain.step, s.kind == Step::complete ? "quete finie" : done ? "quete acceptee" : "quete refusee");
    return done || s.kind == Step::complete ? 0 : 1;
}

// Une réplique est finie : le jeu lance son action, ou celle de la réponse.
void talk_ended(const Mark &m) {
    const bool ours = g_chain.it == m.it;
    if (g_chain.it && (!ours || g_chain.wait != Chain::talk)) return; // déjà compté, ou un autre enchaînement est en cours
    char what[48];
    std::snprintf(what, sizeof what, "dialogue fini, sortie %d", m.exit + 1);
    say_log(*m.it, m.step, what);
    go_on(*m.it, step_of(*m.it, m.step).next[static_cast<size_t>(m.exit)], 0);
}

void run_trigger_detour(Ctx *ctx) {
    const uint32_t arg = game32(ctx->r[2]), id = arg ? game32(arg + 4) : 0;
    const auto found = g_marks.find(id);
    if (!id || found == g_marks.end()) return g_original(ctx);
    const Mark &m = found->second;
    uint32_t answer = 1;
    if (m.kind == Mark::visible) answer = !is_done(*m.it);
    else if (m.kind == Mark::say) answer = talking_step(*m.it) == m.step;
    else talk_ended(m);
    api_game_call(kSetResult, ctx->r[0], answer, 0, 0);
}

// Une scène, un dialogue ou un changement de carte occupe-t-il le jeu ?
bool scene_running() {
    const uint32_t events = game32(kEvents);
    const uint32_t state = events ? game32(events + kOffEventState) : 1;
    return state == 1 || state == 2;
}

// Fait une étape. Vrai : passer tout de suite à la suivante (g_chain.step).
bool do_step(uint64_t now) {
    Item &it = *g_chain.it;
    const Step &s = step_of(it, g_chain.step);
    const auto wait = [&](Chain::Wait w, uint64_t limit) { return g_chain.wait = w, g_chain.at = now + limit, false; };
    int ok = 1, exit = 0;
    const char *what = "";
    switch (s.kind) {
    case Step::talk:
        say_log(it, g_chain.step, "dialogue");
        g_chain.told = true;
        wait(Chain::talk, kNoAnswer); // avant l'appel : le jeu demande aussitôt quelle réplique
        api_script_call(kSceneParameter, "ii", 0, static_cast<int>(it.p.speaker_key()));
        api_script_call(kSceneParameter, "ii", 1, 1);
        api_script_call(kReserveEvent, "sis", "ev98_0010", 0, "NPC");
        return false;
    case Step::scene:
        say_log(it, g_chain.step, s.text.c_str());
        api_script_call(kReserveEvent, "si", s.text.c_str(), 0);
        return wait(Chain::scene, kNoAnswer);
    case Step::battle:
        say_log(it, g_chain.step, "combat");
        if (api_battle_start(s.id, 0)) return wait(Chain::battle, kNoFight);
        return stop_chain("combat refuse par le jeu"), false;
    case Step::warp:
        say_log(it, g_chain.step, "teleportation");
        if (s.placed ? api_warp_to(s.id, s.pos[0], s.pos[1], s.pos[2], s.pos[3]) : api_warp(s.id)) return wait(Chain::warp, kNoFight);
        return stop_chain("teleportation refusee par le jeu"), false;
    case Step::yokai:
        what = "Yo-kai donne";
        ok = api_yokai_give(s.id, static_cast<uint32_t>(s.count));
        break;
    case Step::item:
        what = s.count > 0 ? "objet donne" : "objet retire";
        if (s.count > 0) ok = api_item_give(s.id, static_cast<uint32_t>(s.count));
        else api_item_remove(s.id, static_cast<uint32_t>(-s.count));
        break;
    case Step::money:
        what = s.count > 0 ? "argent donne" : "argent retire";
        api_money_add(s.count);
        break;
    case Step::message:
        what = "message";
        if (!s.text.empty()) api_notify(s.text.c_str(), 5000);
        break;
    case Step::flag:
        what = "drapeau";
        api_flag_set(s.id, s.count != 0);
        break;
    case Step::quest:
        what = s.count == 255 ? "quete finie" : "etape de la quete changee";
        api_quest_set(s.id, static_cast<uint32_t>(s.count));
        ok = api_quest_get(s.id) == s.count;
        break;
    case Step::offer:
    case Step::complete:
        if (api_quest_get(s.id) >= (s.kind == Step::offer ? 2 : 255)) { // déjà fait : pas deux récompenses
            what = "quete deja a cette etape";
            break;
        }
        say_log(it, g_chain.step, s.kind == Step::offer ? "menu de la quete" : "fin de la quete");
        g_chain.told = true;
        api_script_call(kSceneParameter, "ii", 0, static_cast<int>(s.id));
        api_script_call(kSceneParameter, "ii", 1, s.kind == Step::offer ? 1 : 2);
        api_script_call(kSceneParameter, "ii", 2, 0);
        // sans type, comme RunEvent pour les quêtes du jeu : avec « MAP », l'interface d'exploration resterait affichée et
        // la recompilation déplacerait les fenêtres de quête avec elle
        api_script_call(kReserveEvent, "si", kBaseSceneName, 0);
        if (s.kind == Step::offer) g_offer_at = now;
        return wait(Chain::scene, kNoAnswer);
    case Step::test:
        exit = passes(s) ? 0 : 1;
        what = exit ? "si : non" : "si : oui";
        break;
    case Step::finish:
        what = "termine pour cette partie";
        mark_done(it);
        break;
    }
    if (!ok) return stop_chain("REFUSE par le jeu, enchainement arrete"), false;
    say_log(it, g_chain.step, what);
    g_chain.step = s.next[static_cast<size_t>(exit)];
    return true;
}

void run_chain(uint64_t now) {
    if (!g_chain.it) return;
    const bool busy = scene_running();
    switch (g_chain.wait) {
    case Chain::talk: // la suite vient de talk_ended
        if (busy) g_chain.at = now + kNoAnswer;
        else if (now > g_chain.at) stop_chain("le jeu n'a pas montre ce dialogue, enchainement arrete");
        return;
    case Chain::scene:
        if (busy) g_chain.at = now; // fini dès qu'elle s'arrête
        else if (now >= g_chain.at) {
            const Step &s = step_of(*g_chain.it, g_chain.step);
            const size_t exit = s.kind == Step::scene ? 0 : quest_scene_ended(s);
            go_on(*g_chain.it, s.next[exit], 0);
        }
        return;
    case Chain::battle: // la suite vient de placement_battle_end
        if (api_battle_current(nullptr)) g_chain.at = now + kNoFight;
        else if (now > g_chain.at) stop_chain("le combat n'a pas eu lieu, enchainement arrete");
        return;
    case Chain::warp:
        if (now > g_chain.at) stop_chain("la carte n'a pas change, enchainement arrete");
        else if (!busy && now + kNoFight > g_chain.at + kAfterFight && api_map_id() == step_of(*g_chain.it, g_chain.step).id)
            go_on(*g_chain.it, step_of(*g_chain.it, g_chain.step).next[0], kAfterFight);
        return;
    case Chain::pause:
        if (busy || api_battle_current(nullptr)) {
            g_chain.at = std::max(g_chain.at, now + g_chain.calm);
            return;
        }
        if (now < g_chain.at) return;
        break;
    }
    if (g_chain.told && g_chain.step >= 0) { // comme RunNpcEvent quand la scène est finie
        api_script_call(kSceneParameter, "ii", 0, 0);
        api_script_call(kSceneParameter, "ii", 1, 0);
        g_chain.told = false;
    }
    for (int guard = 0; g_chain.it; ++guard) {
        if (g_chain.step < 0) return stop_chain(nullptr);
        if (guard > 200) return stop_chain("boucle sans attente, enchainement arrete");
        if (!do_step(now)) return;
    }
}

// Entre deux étapes, la carte réapparaît un instant : le joueur ne doit ni partir, ni reparler au personnage. Jamais
// pendant une scène ou un combat, qui ont besoin des touches, ni plus de kHold si le jeu ne suit pas. Le menu d'une
// quête, lui, s'ouvre commandes coupées : une direction y choisit « Non », et le bouton de retour répond « Non ».
void hold_player(uint64_t now) {
    static uint64_t busy_at = 0;
    static bool held = false;
    const bool ours = g_chain.it && api_map_id();
    const bool busy = ours && (scene_running() || api_battle_current(nullptr));
    if (!ours || busy) busy_at = now;
    const bool opening = ours && g_chain.wait == Chain::scene && now - g_offer_at < kOpening;
    const bool hold = opening || (ours && !busy && now - busy_at < kHold);
    if (hold != held) input_lock_set("enchainement", InputLock::game, held = hold);
}

void on_zone(int, int kind, void *user) {
    Item &it = *static_cast<Item *>(user);
    if (it.p.key ? kind != YW3_TRIGGER_TALK : kind != YW3_TRIGGER_ENTER || it.used) return;
    const uint64_t now = GetTickCount64();
    if (g_chain.it || is_done(it) || (it.last && now - it.last < kAgain)) return;
    it.last = now;
    it.used = true;
    go_on(it, 0, 0);
}

// Réarme une zone quand le joueur en est dehors depuis une seconde, sur sa carte.
void watch_exit(Item &it, uint64_t now) {
    float pos[3];
    const bool outside = api_map_id() == placement_crc(it.p.map) && api_player_pos(pos) &&
                         std::hypot(pos[0] - it.p.x, pos[2] - it.p.z) > it.p.radius;
    if (!outside) it.out = 0;
    else if (!it.out) it.out = now;
    else if (now - it.out > 1000) it.used = false, it.out = 0;
}

void read_file() {
    std::ifstream in(std::filesystem::path(kFile), std::ios::binary);
    int slot;
    uint32_t key;
    for (std::string line; std::getline(in, line);)
        if (std::sscanf(line.c_str(), "%d %x", &slot, &key) == 2) g_saved[slot].insert(key);
}

} // namespace

void placement_install(const std::vector<std::filesystem::path> &mods, RecompFn (*find)(uint32_t)) {
    for (const std::filesystem::path &dir : mods) {
        std::vector<std::string> errors; // déjà signalées par le lanceur (fenêtre « Mods »)
        for (Placement &p : placements_read(dir, errors)) {
            if (!p.chained()) continue;
            Item it;
            it.done = p.key_of("action"); // le même qu'avant les étapes : les parties déjà commencées le gardent
            it.p = std::move(p);
            g_items.push_back(std::move(it));
        }
    }
    if (g_items.empty()) return;
    read_file();
    int zones = 0, people = 0;
    for (Item &it : g_items) { // les adresses ne bougent plus
        if (it.p.kind == Placement::npc) {
            ++people;
            g_marks[it.p.visible_key()] = {Mark::visible, &it, -1, 0};
        }
        for (size_t n = 0; n < it.p.steps.size(); ++n) {
            const Step &s = it.p.steps[n];
            if (s.kind != Step::talk) continue;
            g_marks[it.p.say_key(s)] = {Mark::say, &it, static_cast<int>(n), 0};
            for (size_t e = 0; e < s.next.size(); ++e) g_marks[it.p.end_key(s, e)] = {Mark::end, &it, static_cast<int>(n), static_cast<int>(e)};
        }
        if (it.p.kind == Placement::npc) continue;
        Yw3Trigger t{};
        t.map = placement_crc(it.p.map);
        t.x = it.p.x, t.y = it.p.y, t.z = it.p.z;
        t.radius = it.p.radius;
        t.key = it.p.key ? YW3_KEY_RETURN : 0;
        t.fn = on_zone;
        t.user = &it;
        triggers_add(it.p.mod, t);
        ++zones;
    }
    hooks_set_owner("yw3_modloader");
    if (RecompFn f = find(kRunTrigger); !g_marks.empty() && (!f || !hooks_add(kRunTrigger, f, run_trigger_detour, &g_original)))
        log("chargeur : enchainements indisponibles (0x%08x)", kRunTrigger);
    hooks_set_owner("?");
    log("enchainements : %d personnage(s), %d zone(s)", people, zones);
}

void placement_tick() {
    if (g_items.empty()) return;
    const uint64_t now = GetTickCount64();
    if (!api_map_id()) return hold_player(now);
    if (g_forget.exchange(false)) g_chain = {};
    for (Item &it : g_items)
        if (it.used) watch_exit(it, now);
    run_chain(now);
    hold_player(now);
}

void placement_title() {
    g_forget = true;
    std::lock_guard<std::mutex> lock(g_mutex);
    g_done.clear();
}

void placement_save_loaded(int slot) {
    g_forget = true;
    std::lock_guard<std::mutex> lock(g_mutex);
    const auto it = g_saved.find(slot);
    g_done = it != g_saved.end() ? it->second : std::set<uint32_t>{};
}

void placement_save_written(int slot) {
    if (g_items.empty()) return;
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_saved[slot] == g_done) return;
    g_saved[slot] = g_done;
    std::ofstream out(std::filesystem::path(kFile), std::ios::binary | std::ios::trunc);
    out << "# Enchainements termines : numero de la partie, identifiant.\n";
    char line[32];
    for (const auto &[n, keys] : g_saved)
        for (const uint32_t k : keys) {
            std::snprintf(line, sizeof line, "%d %08x\n", n, k);
            out << line;
        }
    if (!out) log("placements : yw3_modloader_placements.txt n'a pas pu etre ecrit");
}

void placement_battle_end(uint32_t battle, bool won) {
    if (!g_chain.it || g_chain.wait != Chain::battle) return;
    const Step &s = step_of(*g_chain.it, g_chain.step);
    if (s.id != battle) return;
    say_log(*g_chain.it, g_chain.step, won ? "combat gagne" : "combat perdu, ou fuite");
    // la carte revient maintenant : un personnage qui n'a plus rien à dire avant « fin » ne doit pas y réapparaître
    size_t guard = 0;
    for (int n = s.next[won ? 0 : 1]; g_chain.it->p.vanish && n >= 0 && guard <= g_chain.it->p.steps.size(); ++guard) {
        const Step &then = step_of(*g_chain.it, n);
        if (then.kind == Step::finish) mark_done(*g_chain.it);
        if (then.kind == Step::finish || then.kind == Step::talk || then.kind == Step::scene || then.kind == Step::offer || then.kind == Step::complete || then.kind == Step::battle || then.kind == Step::warp || then.kind == Step::test) break;
        n = then.next[0];
    }
    go_on(*g_chain.it, s.next[won ? 0 : 1], kAfterFight);
}
