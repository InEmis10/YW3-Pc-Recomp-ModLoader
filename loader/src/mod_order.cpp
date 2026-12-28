#include "mod_order.h"

#include <map>
#include <set>
#include <string>

std::vector<size_t> mod_load_order(std::vector<ModInfo> &mods) {
    std::map<std::string, size_t> by_id;
    for (size_t i = 0; i < mods.size(); ++i) by_id[mods[i].id] = i;

    auto fail = [&](ModInfo &m, const std::string &why) {
        m.state = ModState::failed;
        m.error = why;
    };

    // 1. dépendances absentes ou désactivées ; on recommence tant qu'un échec en entraîne d'autres
    for (bool again = true; again;) {
        again = false;
        for (ModInfo &m : mods) {
            if (m.state != ModState::pending) continue;
            for (const std::string &dep : m.dependencies) {
                const auto it = by_id.find(dep);
                if (it == by_id.end()) { fail(m, "dependance manquante : " + dep); again = true; break; }
                const ModInfo &d = mods[it->second];
                if (d.state == ModState::disabled) { fail(m, "dependance desactivee : " + dep); again = true; break; }
                if (d.state == ModState::failed) { fail(m, "dependance en erreur : " + dep); again = true; break; }
            }
        }
    }

    // 2. tri topologique (algorithme de Kahn), le plus petit nom d'abord à égalité
    std::map<size_t, std::set<size_t>> after; // i -> mods à charger après i
    std::map<size_t, int> waiting;            // nombre de mods à charger avant i
    for (size_t i = 0; i < mods.size(); ++i) {
        if (mods[i].state != ModState::pending) continue;
        waiting[i];
        std::vector<std::string> before = mods[i].dependencies;
        before.insert(before.end(), mods[i].load_after.begin(), mods[i].load_after.end());
        for (const std::string &b : before) {
            const auto it = by_id.find(b);
            if (it == by_id.end() || it->second == i || mods[it->second].state != ModState::pending) continue;
            if (after[it->second].insert(i).second) ++waiting[i];
        }
    }

    auto by_name = [&](size_t a, size_t b) { return mods[a].id < mods[b].id; };
    std::set<size_t, decltype(by_name)> ready(by_name);
    for (const auto &[i, n] : waiting)
        if (n == 0) ready.insert(i);

    std::vector<size_t> order;
    while (!ready.empty()) {
        const size_t i = *ready.begin();
        ready.erase(ready.begin());
        mods[i].load_order = static_cast<int>(order.size());
        order.push_back(i);
        for (size_t j : after[i])
            if (--waiting[j] == 0) ready.insert(j);
    }

    // 3. ce qui reste attend toujours : dépendance circulaire
    for (const auto &[i, n] : waiting)
        if (n > 0) fail(mods[i], "dependance circulaire");
    return order;
}
