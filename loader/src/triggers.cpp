#include "triggers.h"
#include "game_data.h"
#include "gui/gui.h"
#include "logger.h"
#include "map_watch.h"
#include "mod_runtime.h"

#include <algorithm>
#include <mutex>
#include <vector>

namespace {

struct Entry {
    int id;
    std::string mod;
    Yw3Trigger t;
    bool inside = false;
};

std::mutex g_mutex;
std::vector<Entry> g_entries;
int g_next_id = 1;

std::string caller_name(void *ret) {
    std::string mod = runtime_caller(ret);
    return mod.empty() ? "?" : mod;
}

struct Call {
    std::string mod;
    Yw3TriggerFn fn;
    int id, kind;
    void *user;
};

void call_trampoline(void *p) {
    const Call *c = static_cast<const Call *>(p);
    c->fn(c->id, c->kind, c->user);
}

} // namespace

void triggers_tick() {
    std::vector<SDL_Keycode> keys = gui::take_game_keys();
    float pos[3] = {};
    const uint32_t map = api_map_id();
    const bool have_pos = map && api_player_pos(pos);

    std::vector<Call> calls; // rappels faits hors du verrou (un rappel peut ajouter ou retirer)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (Entry &e : g_entries) {
            bool in = false;
            if (have_pos && (e.t.map == 0 || e.t.map == map)) {
                const float dx = pos[0] - e.t.x, dy = pos[1] - e.t.y, dz = pos[2] - e.t.z;
                const float h = e.t.height > 0 ? e.t.height : e.t.radius;
                in = dx * dx + dz * dz <= e.t.radius * e.t.radius && dy >= -h && dy <= h;
            }
            if (in != e.inside) {
                e.inside = in;
                calls.push_back({e.mod, e.t.fn, e.id, in ? YW3_TRIGGER_ENTER : YW3_TRIGGER_LEAVE, e.t.user});
            }
            if (in && e.t.key && std::find(keys.begin(), keys.end(), static_cast<SDL_Keycode>(e.t.key)) != keys.end())
                calls.push_back({e.mod, e.t.fn, e.id, YW3_TRIGGER_TALK, e.t.user});
        }
    }
    for (Call &c : calls)
        if (runtime_fault(c.mod).empty()) runtime_call(c.mod, call_trampoline, &c); // protégé
}

void triggers_forget(const std::string &mod) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase_if(g_entries, [&](const Entry &e) { return e.mod == mod; });
}

int triggers_add(const std::string &mod, const Yw3Trigger &trigger) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const int id = g_next_id++;
    g_entries.push_back({id, mod, trigger});
    return id;
}

__attribute__((noinline)) int api_trigger_add(const Yw3Trigger *trigger) {
    const std::string mod = caller_name(__builtin_return_address(0));
    if (!trigger || !trigger->fn || trigger->radius <= 0) {
        log("[%s] trigger_add refuse : il faut fn et un rayon > 0", mod.c_str());
        return 0;
    }
    return triggers_add(mod, *trigger);
}

void api_trigger_remove(int id) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase_if(g_entries, [&](const Entry &e) { return e.id == id; });
}
