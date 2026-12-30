#include "patchConflicts.h"

#include "patchReport.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <set>

namespace fs = std::filesystem;

namespace {
constexpr size_t kExamples = 3;

struct Conflict {
    int count = 0;
    std::set<std::string> files;
    std::vector<std::string> examples;
};
std::map<std::pair<std::string, std::string>, Conflict> g_conflicts; // (gagnant, perdant)

bool same_content(const fs::path &a, const fs::path &b) {
    std::error_code ec;
    if (fs::file_size(a, ec) != fs::file_size(b, ec)) return false;
    std::ifstream fa(a, std::ios::binary), fb(b, std::ios::binary);
    return fa && fb && std::equal(std::istreambuf_iterator<char>(fa), {}, std::istreambuf_iterator<char>(fb), {});
}
} // namespace

void PatchTrack::open(CfgBin &cfg) {
    if (tags_.empty()) // première lecture : les lignes du jeu
        for (CfgRow &r : cfg.rows) adopt(r);
    else // ce que close a vu : mêmes lignes, même ordre
        for (size_t i = 0; i < cfg.rows.size() && i < tags_.size(); ++i) cfg.rows[i].tag = tags_[i];
}

void PatchTrack::close(const CfgBin &cfg) {
    tags_.clear();
    for (const CfgRow &r : cfg.rows) tags_.push_back(r.tag);
}

std::string PatchTrack::wrote(const CfgRow &row, size_t col, bool erases) {
    std::string &owner = owner_[{row.tag, col}];
    const std::string lost = erases && owner != mod ? owner : std::string();
    owner = mod;
    return lost;
}

std::string PatchTrack::removes(const CfgRow &row) const {
    for (auto it = owner_.lower_bound({row.tag, 0}); it != owner_.end() && it->first.first == row.tag; ++it)
        if (it->second != mod) return it->second;
    return {};
}

void conflict_add(const std::string &winner, const std::string &loser, const std::string &file, const std::string &what) {
    Conflict &c = g_conflicts[{winner, loser}];
    ++c.count;
    c.files.insert(file);
    if (c.examples.size() < kExamples) c.examples.push_back(what);
}

void conflict_scan_files(const std::vector<fs::path> &mods) {
    std::map<std::string, fs::path> owner; // "include/data/..." -> dossier du dernier mod qui l'a
    for (const fs::path &mod : mods)
        for (const wchar_t *part : {L"include", L"romfs", L"loose", L"textures"}) {
            std::error_code ec;
            for (fs::recursive_directory_iterator it(mod / part, ec), end; !ec && it != end; it.increment(ec)) {
                std::error_code file_ec;
                if (!it->is_regular_file(file_ec)) continue;
                const fs::path rel = it->path().lexically_relative(mod);
                const std::u8string u8 = rel.generic_u8string();
                const std::string name(u8.begin(), u8.end());
                fs::path &last = owner[name];
                if (!last.empty() && !same_content(last / rel, it->path()))
                    conflict_add(mod.filename().string(), last.filename().string(), name, name + " (fichier entier)");
                last = mod;
            }
        }
}

void conflict_clear() { g_conflicts.clear(); }

void conflict_report() {
    for (const auto &[pair, c] : g_conflicts) {
        const auto &[winner, loser] = pair;
        std::string examples;
        for (const std::string &e : c.examples) examples += (examples.empty() ? "" : " ; ") + e;
        if (static_cast<size_t>(c.count) > c.examples.size()) examples += "...";
        const int files = static_cast<int>(c.files.size());
        patch_report(PatchNote::warning, loser, "conflit : %d modif(s) effacée(s) par %s, dans %d fichier(s) : %s", c.count,
                     winner.c_str(), files, examples.c_str());
        patch_report(PatchNote::warning, winner, "conflit : efface %d modif(s) de %s, dans %d fichier(s) : %s", c.count,
                     loser.c_str(), files, examples.c_str());
    }
}
