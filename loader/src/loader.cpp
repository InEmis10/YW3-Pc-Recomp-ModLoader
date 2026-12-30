// yw3_modloader.dll : chargée dans Engine.exe par YW3Mods.exe.
//
// Principe : Engine.exe charge le jeu (Data\modules\yw3_eur_fr.dll) avec SDL_LoadObject, puis
// demande son export "clockwork_module" avec SDL_LoadFunction. On remplace SDL_LoadFunction dans la
// table d'imports d'Engine.exe : pour "clockwork_module", on rend notre fonction, qui appelle la
// vraie, récupère l'hôte (mémoire 3DS, svc, call_indirect) et la table des fonctions, charge les
// mods, puis rend au jeu une table éventuellement modifiée.
#include <windows.h>

#include "recomp_module.h"
#include "yw3mod.h"
#include "logger.h"
#include "overlay.h"
#include "menu_watch.h"
#include "mod_info.h"
#include "pe_patch.h"
#include "hook_chain.h"
#include "mod_order.h"
#include "safe_call.h"
#include "mod_runtime.h"
#include "placement_run.h"
#include "save_ext.h"
#include "input_block.h"
#include "map_watch.h"
#include "assets/rom_assets.h"
#include "mod_settings.h"
#include "battle.h"
#include "data_overlay.h"
#include "fighters.h"
#include "party.h"
#include "triggers.h"
#include "api_gui.h"
#include "api_extra.h"
#include "game_thread.h"
#include "toasts.h"
#include "warp.h"
#include "game_data.h"
#include "script.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace {

    ClockworkModuleEntry real_entry = nullptr; // le vrai clockwork_module du jeu
    ClockworkHost host_copy{};                 // ce qu'Engine.exe donne au jeu
    ClockworkGame game_copy{};                 // ce qu'on rend à Engine.exe

    const RecompEntry *g_functions = nullptr;
    size_t g_function_count = 0;
    std::vector<ModInfo> g_mods; // tous les mods trouvés (code et données), avec leur état

    RecompFn api_find(uint32_t arm_addr) {
        arm_addr &= ~1u;
        const RecompEntry *end = g_functions + g_function_count;
        const RecompEntry *it = std::lower_bound(g_functions, end, arm_addr,
            [](const RecompEntry &e, uint32_t a) { return e.addr < a; });
        return it != end && it->addr == arm_addr ? it->fn : nullptr;
    }

    int api_rom_list(const char *prefix, void (*fn)(const char *path, void *user), void *user) {
        std::vector<RomEntry> files;
        if (!prefix || !rom_list(prefix, files)) return -1;
        if (fn)
            for (const RomEntry &f : files) fn(f.path.c_str(), user);
        return static_cast<int>(files.size());
    }

    void api_call(Ctx *ctx, uint32_t arm_addr) {
        if (!ctx) return;
        if (RecompFn fn = api_find(arm_addr)) fn(ctx);
        else log("call 0x%08x : aucune fonction du jeu à cette adresse", arm_addr);
    }

    int api_hook(uint32_t arm_addr, RecompFn detour, RecompFn *original) {
        if (!detour || !original) {
            log("hook 0x%08x refuse : detour ou original nul", arm_addr);
            return 0;
        }
        RecompFn target = api_find(arm_addr);
        if (!target) {
            log("hook 0x%08x refuse : aucune fonction du jeu a cette adresse", arm_addr);
            return 0;
        }
        return hooks_add(arm_addr, target, detour, original); // plusieurs mods par fonction : hook_chain
    }

    // ---------------------------------------------------------------------------------------------
    // Chargement des mods : Data\mods\yw3\<mod>\mod.dll.
    //   1. on liste les dossiers et on lit leur info.json ;
    //   2. on écarte les mods désactivés, puis on calcule l'ordre (dépendances, LoadAfter) ;
    //   3. on charge chaque mod dans cet ordre, en rattrapant un plantage de Yw3ModInit.
    // Un mod qui échoue est marqué en erreur (visible dans la fenêtre « Mods ») ; le jeu démarre
    // quoi qu'il arrive.
    // ---------------------------------------------------------------------------------------------
    std::vector<ModInfo> scan_mods() {
        namespace fs = std::filesystem;
        std::vector<ModInfo> mods;
        std::error_code ec, dir_ec;
        // sans dir_ec, un dossier absent lèverait une exception jusque dans Engine.exe
        for (const auto &entry : fs::directory_iterator(L"Data\\mods\\yw3", dir_ec)) {
            if (!entry.is_directory(ec)) continue;
            if (entry.path().filename().wstring().starts_with(L"~")) continue; // ~patches : fait par le lanceur
            ModInfo m;
            m.dir = entry.path();
            m.id = entry.path().filename().string();
            m.has_code = fs::exists(m.dir / L"mod.dll", ec);
            // les mods de données sont appliqués par le jeu (Clockwork), dans ce même dossier
            for (const char *part : {"romfs", "include", "loose", "textures", "patches", "images"})
                if (fs::is_directory(m.dir / part, ec)) m.data_parts.emplace_back(part);
            if (fs::exists(m.dir / L"placements.json", ec)) m.data_parts.emplace_back("placements");
            if (!read_mod_info(m.dir / L"info.json", m) && m.has_code)
                log("mod %s : pas d'info.json lisible", m.id.c_str());
            if (mod_disabled_on_disk(m)) m.state = ModState::disabled;
            else if (!m.has_code) m.state = ModState::data; // rien à charger pour nous
            if (m.state != ModState::disabled) settings_declare_options(m.id, m.dir); // "Options" d'info.json
            mods.push_back(std::move(m));
        }
        if (dir_ec) log("mods : Data\\mods\\yw3 illisible (%s)", dir_ec.message().c_str());
        return mods;
    }

    void fail(ModInfo &m, const std::string &why) {
        m.state = ModState::failed;
        m.error = why;
        log("mod %s : %s", m.id.c_str(), why.c_str());
    }

    void load_one(ModInfo &m, const Yw3Api &api) {
        // une dépendance a pu échouer pendant son propre chargement
        for (const std::string &dep : m.dependencies) {
            const auto it = std::find_if(g_mods.begin(), g_mods.end(), [&](const ModInfo &o) { return o.id == dep; });
            if (it == g_mods.end() || (it->state != ModState::loaded && it->state != ModState::data))
                return fail(m, "dependance non chargee : " + dep);
        }

        HMODULE h = LoadLibraryW((m.dir / L"mod.dll").c_str());
        if (!h) return fail(m, "mod.dll ne se charge pas (erreur " + std::to_string(GetLastError()) + ")");
        runtime_register(h, m.id, m.dir); // api->log, api->on... reconnaissent ce mod à son code

        // compilé pour une API plus récente que celle du chargeur : refusé avant tout appel
        const auto *wanted = reinterpret_cast<const int *>(GetProcAddress(h, YW3MOD_API_VERSION_NAME));
        if (wanted && *wanted > YW3MOD_API_VERSION) {
            runtime_forget(m.id);
            FreeLibrary(h);
            return fail(m, "demande l'API " + std::to_string(*wanted) + ", le chargeur fournit l'API " +
                               std::to_string(YW3MOD_API_VERSION) + " : mets le chargeur a jour");
        }

        auto init = reinterpret_cast<Yw3ModInitFn>(GetProcAddress(h, YW3MOD_INIT_NAME));
        if (!init) {
            runtime_forget(m.id);
            FreeLibrary(h);
            return fail(m, std::string("pas d'export ") + YW3MOD_INIT_NAME);
        }

        log("mod %s : initialisation...", m.id.c_str());
        hooks_set_owner(m.id);
        int result = 0;
        std::string crash;
        if (!safe_init(init, &api, result, crash)) {
            hooks_undo(m.id);
            runtime_forget(m.id); // pas de FreeLibrary : le mod a pu laisser des choses en route
            return fail(m, crash);
        }
        if (!result) {
            hooks_undo(m.id);
            runtime_forget(m.id); // ses rappels pointeraient dans une DLL déchargée
            FreeLibrary(h);
            return fail(m, "a refuse de se charger (Yw3ModInit a renvoye 0)");
        }
        m.state = ModState::loaded;
        log("mod %s : charge", m.id.c_str());
    }

    void load_mods(const Yw3Api &api) {
        g_mods = scan_mods();
        for (const std::string &note : read_patch_report(L"Data\\mods\\yw3_modloader_patchs.txt", g_mods)) // écrit par le lanceur
            overlay_note(note);
        const std::vector<size_t> order = mod_load_order(g_mods);
        for (const ModInfo &m : g_mods) // écartés avant le chargement (désactivés, dépendances)
            if (m.state == ModState::disabled) log("mod %s : desactive", m.id.c_str());
            else if (m.state == ModState::failed) log("mod %s : %s", m.id.c_str(), m.error.c_str());
            else if (m.state == ModState::data) log("mod %s : donnees seulement, applique par le jeu", m.id.c_str());
        for (size_t i : order) load_one(g_mods[i], api);
        std::vector<std::filesystem::path> placed;
        std::vector<std::pair<std::string, std::filesystem::path>> active;
        for (const ModInfo &m : g_mods)
            if (m.state == ModState::loaded || m.state == ModState::data) placed.push_back(m.dir), active.emplace_back(m.id, m.dir);
        placement_install(placed, api_find);
        save_ext_install(active, api_find);
        hooks_set_owner("?");

        int loaded = 0, code = 0;
        for (const ModInfo &m : g_mods) {
            loaded += m.state == ModState::loaded;
            code += m.has_code;
        }
        log("mods : %d mods de code charges sur %d, %zu mods en tout", loaded, code, g_mods.size());
        overlay_set_mods(g_mods); // la fenêtre « Mods »
    }

    const ClockworkGame *my_clockwork_module(const ClockworkHost *host) {
        const ClockworkGame *game = real_entry(host);
        if (!game) return nullptr;
        host_copy = *host;
        game_copy = *game;
        log("jeu : %zu fonctions", game->function_count);

        g_functions = game->functions;
        g_function_count = game->function_count;

        hooks_init();

        static Yw3Api api{}; // static : les mods gardent ce pointeur

        api.version = YW3MOD_API_VERSION;
        api.mem = host->mem;
        api.log = api_log; // préfixe le nom du mod, garde ses lignes pour l'onglet « Journal »
        api.hook = api_hook;
        api.find = api_find;
        api.call = api_call;
        api.on = api_on;
        api.gui = api_gui();
        api.setting_bool = api_setting_bool;
        api.setting_int = api_setting_int;
        api.setting_choice = api_setting_choice;
        api.mod_id = api_mod_id;
        api.input_lock = api_input_lock;
        api.map_id = api_map_id;
        api.map_previous = api_map_previous;
        api.map_name = api_map_name;
        api.rom_list = api_rom_list;
        // version 5
        api.event_value = api_event_value;
        api.game_call = api_game_call;
        api.on_game_thread = api_on_game_thread;
        api.game_scratch = api_game_scratch; // version 6
        api.warp = api_warp;                 // version 7
        api.warp_to = api_warp_to;
        api.player_pos = api_player_pos;     // version 8
        api.flag_get = api_flag_get;
        api.flag_set = api_flag_set;
        api.flag_byte_get = api_flag_byte_get;
        api.flag_byte_set = api_flag_byte_set;
        api.money_get = api_money_get;
        api.money_add = api_money_add;
        api.item_count = api_item_count;
        api.item_give = api_item_give;
        api.item_remove = api_item_remove;
        api.party_count = api_party_count;
        api.party_has = api_party_has;
        api.script_call = api_script_call;   // version 9
        api.script_run = api_script_run;
        api.script_handler = api_script_handler;
        api.yokai_give = api_yokai_give;
        api.battle_start = api_battle_start;
        api.battle_current = api_battle_current;
        api.party_get = api_party_get;
        api.party_set_level = api_party_set_level;
        api.party_set_exp = api_party_set_exp;
        api.trigger_add = api_trigger_add;
        api.trigger_remove = api_trigger_remove;
        api.fighter_get = api_fighter_get;   // version 11
        api.fighter_stat = api_fighter_stat;
        api.fighter_set = api_fighter_set;
        api.fighter_ko = api_fighter_ko;
        api.fighter_revive = api_fighter_revive;
        api.fighter_command = api_fighter_command;
        api.fighter_effect = api_fighter_effect;
        api.fighter_effect_remove = api_fighter_effect_remove;
        api.fighter_effect_get = api_fighter_effect_get;
        api.fighter_attack_get = api_fighter_attack_get;
        api.fighter_attack_set = api_fighter_attack_set;
        api.on_action = api_on_action;
        api.on_hit = api_on_hit;
        api.quest_get = api_quest_get;
        api.quest_set = api_quest_set;
        api.save_get = api_save_get;
        api.save_set = api_save_set;
        api.run_on_game = api_run_on_game;
        api.after = api_after;
        api.every = api_every;
        api.cancel = api_cancel;
        api.notify = api_notify;
        api.mem_read = api_mem_read;
        api.mem_write = api_mem_write;
        api.store_get = api_store_get;
        api.store_set = api_store_set;
        api.share = api_share;
        api.shared = api_shared;
        api.rom_read = api_rom_read;
        api.free_mem = api_free;
        api.crc32 = api_crc32;
        api.mod_dir = api_mod_dir;
        map_watch_init(host->mem);
        api_extra_init(host->mem);
        game_thread_install(api_find, host->mem); // avant les mods : le tick du chargeur passe en dernier
        data_overlay_install(api_find);
        battle_install(api_find);
        fighters_install(api_find);

        load_mods(api);
        return &game_copy;
    }

    using LoadFunctionFn = void *(*)(void *so, const char *name);
    LoadFunctionFn real_load_function = nullptr;

    void *my_load_function(void *so, const char *name) {
        void *p = real_load_function(so, name);
        if (p && name && std::strcmp(name, CLOCKWORK_MODULE_ENTRY) == 0) {
            real_entry = reinterpret_cast<ClockworkModuleEntry>(p);
            return reinterpret_cast<void *>(&my_clockwork_module);
        }
        return p;
    }


}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        log_init("chargeur"); // ajoute au journal vidé par le lanceur (Data\mods\yw3_modloader.log)
        log("Yw3ModLoader " YW3_VERSION ", API version %d", YW3MOD_API_VERSION);
        if (patch_import("SDL3.dll", "SDL_LoadFunction", reinterpret_cast<void *>(&my_load_function),
                         reinterpret_cast<void **>(&real_load_function)))
            log("SDL_LoadFunction intercepté");
        else
            log("SDL_LoadFunction introuvable : mods de code désactivés");
        menu_watch_install(); // écran titre ou pas : archives de menu lues dans la ROM
        overlay_install(); // bouton "Mods" par-dessus le jeu (SDL_RenderPresent / SDL_PollEvent)
    }
    return TRUE;
}
