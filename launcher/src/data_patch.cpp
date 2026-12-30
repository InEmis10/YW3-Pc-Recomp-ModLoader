#include "dataPatch.h"

#include "addedContent.h"
#include "cfgBin.h"
#include "gameColumns.h"
#include "gameNames.h"
#include "imagePatch.h"
#include "json.h"
#include "logger.h"
#include "look_alias.h"
#include "mod_options.h"
#include "patchConflicts.h"
#include "patchReport.h"
#include "patchValues.h"
#include "placementTables.h"
#include "questPhotos.h"
#include "assets/rom_assets.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

namespace {

// --- outils ---------------------------------------------------------------------------------------
bool read_file(const fs::path &p, Bytes &out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

fs::path utf8_path(const std::string &s) { return fs::path(std::u8string(s.begin(), s.end())); }

void replace_all(std::string &s, const std::string &from, const std::string &to) {
    for (size_t at = 0; (at = s.find(from, at)) != std::string::npos; at += to.size()) s.replace(at, from.size(), to);
}

// « * » : n'importe quels caractères, sauf « / ».
bool glob_match(const char *pattern, const char *s) {
    for (; *pattern; ++pattern, ++s) {
        if (*pattern == '*') {
            for (;; ++s) {
                if (glob_match(pattern + 1, s)) return true;
                if (!*s || *s == '/') return false;
            }
        }
        if (*pattern != *s) return false;
    }
    return !*s;
}

bool has_star(const std::string &s) { return s.find('*') != std::string::npos; }

// Fichiers du jeu qui correspondent à `pattern` (lui-même s'il n'a pas de « * »).
std::vector<std::string> game_files(const std::string &pattern) {
    if (!has_star(pattern)) return {pattern};
    std::vector<RomEntry> all;
    rom_list(pattern.substr(0, pattern.find('*')).c_str(), all);
    std::set<std::string> found;
    for (const RomEntry &f : all)
        if (glob_match(pattern.c_str(), f.path.c_str())) found.insert(f.path);
    return {found.begin(), found.end()};
}

// Le jeu écrit les retours à la ligne « \n » en toutes lettres (deux caractères).
std::string game_text(const std::string &s) {
    std::string out;
    for (char c : s) {
        if (c == '\n') out += "\\n";
        else if (c != '\r') out += c;
    }
    return out;
}

struct Changes {
    int values = 0, added = 0, removed = 0, images = 0;
    bool any() const { return values || added || removed || images; }
    void add(const Changes &o) { values += o.values, added += o.added, removed += o.removed, images += o.images; }
    std::string text() const {
        std::string s;
        const auto part = [&](int n, const char *what) { if (n) s += (s.empty() ? "" : ", ") + std::to_string(n) + what; };
        part(values, " valeur(s) changée(s)");
        part(added, " ligne(s) ajoutée(s)");
        part(removed, " ligne(s) retirée(s)");
        part(images, " image(s) remplacée(s)");
        return s;
    }
};

constexpr PatchNote kError = PatchNote::error, kWarning = PatchNote::warning;

// --- lignes ----------------------------------------------------------------------------------------
// Une colonne par son nom ou son numéro. false : déjà signalé.
bool column_of(const std::string &row, const std::string &key, unsigned &col, const std::string &at) {
    if (find_column(row, key, col)) return true;
    const std::string names = column_names(row);
    if (names.empty()) patch_report(kError, at, "colonne \"%s\" : les colonnes de %s n'ont pas de nom, donne son numéro", key.c_str(), row.c_str());
    else patch_report(kError, at, "colonne \"%s\" inconnue dans %s (noms : %s)", key.c_str(), row.c_str(), names.c_str());
    return false;
}

// Une valeur, pour un message : texte entre guillemets, nombre, ou identifiant en hexadécimal.
std::string shown(const CfgBin &cfg, uint8_t type, uint32_t raw) {
    char s[32];
    if (type == CfgBin::kText) {
        if (raw == CfgBin::kNoText) return "(aucun texte)";
        std::string t = cfg.text(raw);
        if (size_t n = 40; t.size() > n) {
            while (n > 0 && (static_cast<uint8_t>(t[n]) & 0xC0) == 0x80) --n; // pas au milieu d'un caractère
            t.resize(n), t += "...";
        }
        return "« " + t + " »";
    }
    if (type == CfgBin::kFloat) {
        float f;
        std::memcpy(&f, &raw, 4);
        std::snprintf(s, sizeof s, "%g", f);
    } else if (const int32_t v = static_cast<int32_t>(raw); v > -1000000 && v < 1000000) std::snprintf(s, sizeof s, "%d", v);
    else std::snprintf(s, sizeof s, "0x%08x", raw);
    return s;
}

// Une ligne, pour un message : "ITEM_CONSUME 0x9fdc6c02" (colonne « id », sinon la première).
std::string shown_row(const CfgBin &cfg, const CfgRow &row, const std::string &row_name) {
    unsigned id = 0;
    find_column(row_name, "id", id);
    return id < row.values.size() ? row_name + " " + shown(cfg, row.type(id), row.values[id]) : row_name;
}

// Change les colonnes de `row` d'après l'objet `set`. false si une valeur est refusée (les autres
// sont changées quand même).
bool set_columns(CfgBin &cfg, CfgRow &row, const std::string &row_name, const Json &set, const std::string &at,
                 Changes &done, PatchTrack &track) {
    bool all = true;
    for (const auto &[k, v] : set.fields) {
        unsigned col;
        if (!column_of(row_name, k, col, at)) {
            all = false;
            continue;
        }
        if (col >= row.values.size()) {
            patch_report(kError, at, "colonne \"%s\" absente (la ligne en a %zu)", k.c_str(), row.values.size());
            all = false;
            continue;
        }
        const uint32_t before = row.values[col];
        if (row.type(col) == CfgBin::kText) {
            if (v.type != Json::text && v.type != Json::null) {
                patch_report(kError, at, "colonne \"%s\" : texte attendu", k.c_str());
                all = false;
                continue;
            }
            row.values[col] = v.type == Json::null ? CfgBin::kNoText : cfg.add_text(game_text(v.str));
        } else {
            uint32_t raw = row.values[col];
            std::string why;
            if (is_math(v) ? !apply_math(v.str, row.type(col), raw, why)
                           : !value_raw(v, row.type(col), column_at(row_name, col), raw, why)) {
                patch_report(kError, at, "colonne \"%s\" : %s", k.c_str(), why.c_str());
                all = false;
                continue;
            }
            row.values[col] = raw;
        }
        // un calcul part de la valeur de l'autre mod : les deux comptent, ce n'est pas un conflit
        const std::string lost = track.wrote(row, col, row.values[col] != before && !(row.type(col) != CfgBin::kText && is_math(v)));
        if (!lost.empty())
            conflict_add(track.mod, lost, track.file, shown_row(cfg, row, row_name) + ", " + k + " : " +
                         shown(cfg, row.type(col), before) + " devient " + shown(cfg, row.type(col), row.values[col]));
        ++done.values;
    }
    return all;
}

// Une case de texte et ce que "where" demande : texte égal, "!=...", null, ou une liste (l'un d'eux).
bool text_matches(const CfgBin &cfg, uint32_t pos, const Json &want) {
    if (want.type == Json::list)
        return std::any_of(want.items.begin(), want.items.end(), [&](const Json &one) { return text_matches(cfg, pos, one); });
    if (want.type == Json::null) return pos == CfgBin::kNoText;
    if (!want.is_text()) return false;
    if (want.str.starts_with("!=")) return cfg.text(pos) != game_text(want.str.substr(2));
    return pos != CfgBin::kNoText && cfg.text(pos) == game_text(want.str);
}

// Numéros des lignes `key` qui ont les valeurs de `where`. false si `where` est faux (déjà signalé).
bool find_rows(const CfgBin &cfg, uint32_t key, const std::string &row_name, const Json *where, const std::string &at,
               std::vector<size_t> &hits) {
    std::vector<std::pair<unsigned, const Json *>> wants;
    if (where && where->type != Json::object) return patch_report(kError, at, "\"where\" : objet attendu"), false;
    if (where)
        for (const auto &[k, v] : where->fields) {
            unsigned col;
            if (!column_of(row_name, k, col, at)) return false;
            wants.emplace_back(col, &v);
        }
    for (size_t i = 0; i < cfg.rows.size(); ++i) {
        const CfgRow &r = cfg.rows[i];
        if (r.key != key) continue;
        bool ok = true;
        for (const auto &[col, v] : wants) {
            std::string why;
            if (col >= r.values.size()) ok = false;
            else if (r.type(col) == CfgBin::kText) ok = text_matches(cfg, r.values[col], *v);
            else ok = matches(*v, r.type(col), column_at(row_name, col), r.values[col], why);
            // un nom inconnu ne correspondrait à rien : autant le dire
            if (!why.empty()) return patch_report(kError, at, "\"where\" : %s", why.c_str()), false;
            if (!ok) break;
        }
        if (ok) hits.push_back(i);
    }
    return true;
}

bool is_true(const Json *j) { return j && j->type == Json::boolean && j->b; }

// { "row", "where", "nth", "set" } ; avec "copy" ou "delete" : ajoute ou retire des éléments.
// Renvoie le nombre de lignes trouvées, -1 si la modif est fausse (déjà signalé).
int apply_row_edit(CfgBin &cfg, const Json &ed, const std::string &at, Changes &done, PatchTrack &track) {
    const Json *row = ed.get("row"), *set = ed.get("set"), *nth = ed.get("nth");
    const bool copy = is_true(ed.get("copy")), remove = is_true(ed.get("delete"));
    const auto wrong = [&](const char *why) { return patch_report(kError, at, "%s", why), -1; };
    if (!row || !row->is_text()) return wrong("il faut \"row\" (texte)");
    if (copy && remove) return wrong("\"copy\" et \"delete\" ensemble");
    if (!remove && (!set || (set->type != Json::object && !(copy && set->type == Json::list))))
        return wrong("il faut \"set\" (objet ; avec \"copy\", aussi une liste d'objets)");
    if (remove && !ed.get("where") && !nth) return wrong("\"delete\" demande \"where\" ou \"nth\"");
    if (nth && (nth->type != Json::number || nth->num < 0)) return wrong("\"nth\" : nombre attendu, 0 = la première");

    const bool hex = row->str.starts_with("0x");
    const uint32_t key = hex ? static_cast<uint32_t>(std::strtoul(row->str.c_str() + 2, nullptr, 16)) : crc32_text(row->str);
    const std::string name = hex ? cfg.name(key) : row->str;
    std::vector<size_t> hits;
    if (!find_rows(cfg, key, name, ed.get("where"), at, hits)) return -1;
    if (nth) {
        const size_t i = static_cast<size_t>(nth->num);
        if (i >= hits.size()) return 0;
        hits = {hits[i]};
    }
    if (hits.empty()) return 0;
    const int found = static_cast<int>(hits.size());

    if (remove) {
        for (const auto &r : cfg.rows) // X_REF_Y : [première ligne Y, nombre]
            if (cfg.name(r.key).find("_REF_") != std::string::npos) {
                patch_report(kWarning, at, "ce fichier désigne des lignes par leur numéro (%s) : en retirer peut décaler "
                             "les suivantes", cfg.name(r.key).c_str());
                break;
            }
        for (size_t i = hits.size(); i-- > 0;) { // de la fin vers le début
            std::string lost;
            for (size_t r = hits[i]; r < cfg.element_end(hits[i]) && lost.empty(); ++r) lost = track.removes(cfg.rows[r]);
            if (!lost.empty()) conflict_add(track.mod, lost, track.file, shown_row(cfg, cfg.rows[hits[i]], name) + " retirée");
            cfg.erase(hits[i]);
        }
        done.removed += found;
        return found;
    }
    if (!copy) {
        for (size_t i : hits)
            if (!set_columns(cfg, cfg.rows[i], name, *set, at, done, track)) break; // la même erreur à chaque ligne : une fois suffit
        return found;
    }

    // copie : la ligne trouvée et celles qui lui appartiennent, à la fin de sa liste
    const size_t from = hits[0];
    const std::vector<CfgRow> element(cfg.rows.begin() + static_cast<std::ptrdiff_t>(from),
                                      cfg.rows.begin() + static_cast<std::ptrdiff_t>(cfg.element_end(from)));
    std::vector<const Json *> sets;
    if (set->type == Json::list)
        for (const Json &j : set->items) sets.push_back(&j);
    else sets.push_back(set);

    // colonne « id », ou première colonne unique dans la table : une copie doit avoir la sienne
    unsigned id = 0;
    find_column(name, "id", id);
    size_t same = 0, total = 0;
    if (id < element[0].values.size() && element[0].type(id) == CfgBin::kInt)
        for (const CfgRow &r : cfg.rows)
            if (r.key == key && r.values.size() > id) ++total, same += r.values[id] == element[0].values[id];

    for (const Json *one : sets) {
        if (one->type != Json::object) {
            patch_report(kError, at, "\"set\" : objet attendu");
            continue;
        }
        std::vector<CfgRow> added = element;
        for (CfgRow &r : added) track.adopt(r);
        Changes ignored;
        if (!set_columns(cfg, added[0], name, *one, at, ignored, track)) { // une copie à moitié faite serait un doublon
            patch_report(kError, at, "copie abandonnée");
            continue;
        }
        if (same == 1 && total > 1)
            for (const CfgRow &r : cfg.rows)
                if (r.key == key && r.values.size() > id && r.values[id] == added[0].values[id]) {
                    patch_report(kWarning, at, "l'identifiant 0x%08x (colonne %u) existe déjà : en donner un nouveau, par "
                                 "exemple \"crc:mon_mod_...\"", r.values[id], id);
                    break;
                }
        CfgBin::List list;
        cfg.insert(cfg.list_of(from, list) ? list.end : cfg.element_end(from), added);
        if (id < added[0].values.size()) content_added(track.mod, track.file, name, added[0].values[id]);
        ++done.added;
    }
    return found;
}

// --- textes ----------------------------------------------------------------------------------------
// Textes : { "id", "name" et / ou "text" } change ou ajoute ; { "find", "name" ou "text" } remplace
// tous les textes égaux. "name" = NOUN_INFO (noms, colonne 5), "text" = TEXT_INFO (phrases, colonne 2).
void apply_text_edit(CfgBin &cfg, const Json &ed, const std::string &at, Changes &done, PatchTrack &track) {
    const Json *id = ed.get("id"), *find = ed.get("find");
    uint32_t want = 0;
    std::string why;
    if (id && !value_raw(*id, CfgBin::kInt, nullptr, want, why)) return patch_report(kError, at, "\"id\" : %s", why.c_str());
    if (!id && (!find || find->type != Json::text)) return patch_report(kError, at, "il faut \"id\", \"of\" ou \"find\"");

    bool any = false;
    for (const bool noun : {true, false}) {
        const Json *value = ed.get(noun ? "name" : "text");
        if (!value) continue;
        any = true;
        if (value->type != Json::text) {
            patch_report(kError, at, "\"%s\" : texte attendu", noun ? "name" : "text");
            continue;
        }
        const std::string row_name = noun ? "NOUN_INFO" : "TEXT_INFO", text = game_text(value->str);
        const uint32_t key = crc32_text(row_name);
        const size_t col = noun ? 5 : 2;
        const CfgRow *model = nullptr;
        int hits = 0;
        const std::string searched = find ? game_text(find->str) : "";
        const uint32_t pos = cfg.add_text(text);
        for (CfgRow &r : cfg.rows) {
            if (r.key != key || r.values.size() <= col || r.type(col) != CfgBin::kText) continue;
            if (!model) model = &r;
            if (id ? r.values[0] != want : r.values[col] == CfgBin::kNoText || cfg.text(r.values[col]) != searched) continue;
            const uint32_t before = r.values[col];
            r.values[col] = pos;
            const std::string lost = track.wrote(r, col, before != pos);
            if (!lost.empty())
                conflict_add(track.mod, lost, track.file, shown(cfg, CfgBin::kText, before) + " devient " + shown(cfg, CfgBin::kText, pos));
            ++hits;
        }
        done.values += hits;
        if (hits) continue;
        if (find) {
            patch_report(kError, at, "texte introuvable : « %.200s »", find->str.c_str());
            continue;
        }
        // nouvel identifiant : une ligne de plus, comme celles du fichier
        CfgRow r;
        r.key = key;
        if (model) r.types = model->types, r.values.resize(model->values.size());
        else if (noun) r.types = {0x05, 0x00, 0x50, 0x05}, r.values.resize(14);
        else r.types = {0x05}, r.values.resize(3);
        for (size_t c = 0; c < r.values.size(); ++c) r.values[c] = r.type(c) == CfgBin::kText ? CfgBin::kNoText : 0;
        r.values[0] = want;
        r.values[col] = pos;
        CfgBin::List list;
        if (!cfg.list_named(row_name, list)) {
            patch_report(kError, at, "ce fichier n'a pas de liste %s, \"%s\" ne peut pas y être ajouté", row_name.c_str(), noun ? "name" : "text");
            continue;
        }
        track.adopt(r);
        track.wrote(r, col, false);
        cfg.insert(list.end, {r});
        ++done.added;
    }
    if (!any) patch_report(kError, at, "il faut \"name\" ou \"text\"");
}


// --- patchs d'un fichier -----------------------------------------------------------------------------
struct Patch {
    enum Kind { rows, texts, image, place } kind = rows;
    std::string source;     // "mon_mod/patches/1_prix.json" : pour les messages
    std::string inner;      // fichier visé dans l'archive ; vide = le fichier lui-même ; peut avoir des « * »
    std::vector<Json> edits;
    std::vector<int> found; // par modif : lignes trouvées, dans tous les fichiers visés (-1 : modif fausse)
    fs::path png;           // image
    ImageArea area;
    Placement placed;       // place : un élément de placements.json
    bool icon = false;      // icône : le PNG est réduit pour la petite, sans le signaler
    bool star = false;      // vise plusieurs fichiers : tous n'ont pas à correspondre
    int files = 0;          // fichiers vraiment traités
    Changes done;

    std::string mod() const { return source.substr(0, source.find('/')); }
};

using Patches = std::vector<Patch>;                       // dans l'ordre des mods puis des fichiers
using Targets = std::map<std::string, std::vector<size_t>>; // fichier -> patchs

// "{file}" dans une valeur : nom du fichier visé, pour un identifiant différent dans chacun.
void fill_file_name(Json &j, const std::string &name) {
    for (Json &one : j.items) fill_file_name(one, name);
    for (auto &[k, v] : j.fields) fill_file_name(v, name);
    if (j.is_text()) replace_all(j.str, "{file}", name);
}

// Applique un patch de lignes ou de textes. false si le fichier est illisible (déjà signalé).
bool apply_to_cfg(Bytes &data, Patch &p, const std::string &file, PatchTrack &track) {
    CfgBin cfg;
    std::string why;
    if (!cfg.read(data.data(), data.size(), why)) return patch_report(kError, p.source, "%s : %s", file.c_str(), why.c_str()), false;
    track.mod = p.mod();
    track.file = file;
    track.open(cfg);
    std::string stem = file.substr(file.find_last_of('/') + 1);
    stem.resize(std::min(stem.find(".cfg.bin"), stem.size()));
    Changes mine;
    if (p.kind == Patch::place) {
        const int n = placement_apply(cfg, file, p.placed, track, why);
        if (n < 0) patch_report(kError, p.source, "%s : %s", file.c_str(), why.c_str());
        else (p.placed.kind == Placement::move ? mine.values : mine.added) += n;
    }
    for (size_t e = 0; e < p.edits.size(); ++e) {
        Json ed = p.edits[e];
        fill_file_name(ed, stem);
        // un patch de textes est déjà découpé modif par modif : sa source dit laquelle
        if (p.kind == Patch::texts) apply_text_edit(cfg, ed, p.source, mine, track);
        else if (p.found[e] >= 0) { // une modif fausse le reste dans les autres fichiers : une fois suffit
            const int n = apply_row_edit(cfg, ed, p.source + " modif " + std::to_string(e), mine, track);
            p.found[e] = n < 0 ? -1 : p.found[e] + n;
        }
    }
    track.close(cfg);
    if (mine.any()) data = cfg.write();
    p.done.add(mine);
    return true;
}

bool apply_to_image(Bytes &data, Patch &p, const std::string &file) {
    std::string note, why;
    if (!image_patch(data, p.png, p.area, note, why)) return patch_report(kError, p.source, "%s : %s", file.c_str(), why.c_str()), false;
    if (!note.empty() && !p.icon) patch_report(kWarning, p.source, "%s", note.c_str());
    ++p.done.images;
    return true;
}

// --- lecture des patchs des mods -----------------------------------------------------------------------
class Loader {
public:
    Patches patches;
    Targets targets;

    void read_mod(const fs::path &dir) {
        dir_ = dir;
        mod_ = dir.filename().string();
        std::string why;
        const std::vector<ModOption> options = mod_options(dir, why);
        if (!why.empty()) patch_report(kError, mod_ + "/info.json", "%s", why.c_str());
        options_ = mod_option_values(dir, options);

        std::error_code ec;
        std::vector<fs::path> files;
        for (const auto &e : fs::directory_iterator(dir / L"patches", ec))
            if (e.is_regular_file(ec) && e.path().extension() == L".json") files.push_back(e.path());
        std::sort(files.begin(), files.end());
        for (const fs::path &f : files) read_patch_file(f);
        read_images();
        read_placements();
    }

private:
    void add(Patch p, const std::string &file) {
        const std::vector<std::string> files = game_files(file);
        if (files.empty()) return patch_report(kError, p.source, "aucun fichier du jeu ne correspond à %s", file.c_str());
        p.star = has_star(file) || has_star(p.inner);
        p.found.resize(p.edits.size(), 0);
        patches.push_back(std::move(p));
        for (const std::string &one : files) targets[one].push_back(patches.size() - 1);
    }

    // "if" d'un patch ou d'une modif. Faux aussi si la condition est illisible (signalé).
    bool wanted(const Json &j, const std::string &at) {
        bool yes = true;
        std::string why;
        if (condition_true(j.get("if"), options_, yes, why)) return yes;
        patch_report(kError, at, "%s", why.c_str());
        return false;
    }

    void read_patch_file(const fs::path &f) {
        const std::string name = mod_ + "/patches/" + f.filename().string();
        std::string error;
        Json doc;
        if (!json_file(f, doc, error)) return patch_report(kError, name, "illisible : %s", error.c_str());
        std::vector<Json *> entries;
        if (doc.type == Json::list)
            for (Json &j : doc.items) entries.push_back(&j);
        else entries.push_back(&doc);
        for (Json *j : entries) {
            if (j->type != Json::object) {
                patch_report(kError, name, "objet { } attendu");
                continue;
            }
            if (!wanted(*j, name)) continue;
            if (!fill_options(*j, options_, error)) {
                patch_report(kError, name, "%s", error.c_str());
                continue;
            }
            if (const Json *flags = j->get("flags")) read_flags(*flags, name);
            else if (j->get("image") || j->get("icon")) read_image_patch(*j, name);
            else if (j->get("file") || j->get("table")) read_row_patch(*j, name);
            else read_text_patch(*j, name);
        }
    }

    // { "flags": { "bits": ["mon_mod_porte"], "bytes": ["mon_mod_visites"] } } : drapeaux ajoutés par le mod,
    // gardés dans son extension de sauvegarde (addedContent.h)
    void read_flags(const Json &j, const std::string &name) {
        if (j.type != Json::object) return patch_report(kError, name, "\"flags\" : objet { \"bits\", \"bytes\" } attendu");
        for (const auto &[kind, list] : j.fields) {
            if ((kind != "bits" && kind != "bytes") || list.type != Json::list) {
                patch_report(kError, name, "\"flags\" : \"%s\" inconnu, il faut \"bits\" ou \"bytes\" (liste de noms)", kind.c_str());
                continue;
            }
            for (const Json &one : list.items) {
                std::string flag = one.is_text() ? one.str : "";
                if (flag.starts_with("crc:")) flag.erase(0, 4);
                if (flag.empty()) {
                    patch_report(kError, name, "\"flags\" : nom de drapeau attendu (texte)");
                    continue;
                }
                const uint32_t id = flag.starts_with("0x") ? static_cast<uint32_t>(std::strtoul(flag.c_str(), nullptr, 16)) : crc32_text(flag);
                if (!content_flag(name, flag, id, kind == "bytes"))
                    patch_report(kError, name, "le drapeau \"%s\" est déjà au jeu : choisis un autre nom", flag.c_str());
            }
        }
    }

    // Les modifs dont le "if" est vrai, avec leur numéro dans le fichier.
    std::vector<std::pair<size_t, Json>> edits_of(const Json &j, const std::string &name) {
        std::vector<std::pair<size_t, Json>> out;
        const Json *edits = j.get("edits");
        if (!edits || edits->type != Json::list) return patch_report(kError, name, "il faut \"edits\" (liste)"), out;
        for (size_t e = 0; e < edits->items.size(); ++e)
            if (wanted(edits->items[e], name + " modif " + std::to_string(e))) out.emplace_back(e, edits->items[e]);
        return out;
    }

    void read_row_patch(const Json &j, const std::string &name) {
        const Json *file = j.get("file"), *table = j.get("table"), *inner = j.get("inner");
        std::string path = file && file->is_text() ? file->str : "";
        if (path.empty() && table && table->is_text()) {
            path = table_path(table->str);
            if (path.empty())
                return patch_report(kError, name, "\"table\": \"%s\" inconnue (tables : %s)", table->str.c_str(), table_names().c_str());
        }
        if (path.empty()) return patch_report(kError, name, "il faut \"file\" ou \"table\" (texte)");
        Patch p;
        p.source = name;
        if (inner && inner->is_text()) p.inner = inner->str;
        // garde la place des modifs écartées par "if" : les messages donnent leur numéro
        for (auto &[e, ed] : edits_of(j, name)) {
            p.edits.resize(e + 1);
            p.edits[e] = std::move(ed);
        }
        if (p.edits.empty()) return;
        for (const Json &ed : p.edits) p.found.push_back(ed.type == Json::null ? -1 : 0);
        add(std::move(p), path);
    }

    // { "text": "item", "lang": "fr", "edits": [...] } : range chaque modif dans le bon fichier de textes.
    // "text" : nom court ("item" = data/res/text/item_text_<langue>.cfg.bin) ou chemin avec {lang} ;
    // inutile pour les modifs { "of": "item:...", ... }, qui savent où sont leurs textes.
    void read_text_patch(const Json &doc, const std::string &name) {
        const Json *table = doc.get("text"), *lang = doc.get("lang");
        std::vector<std::string> langs = game_languages();
        if (lang && lang->is_text()) {
            // une langue absente de cette ROM : normal (mod en plusieurs langues), rien à faire
            if (std::find(langs.begin(), langs.end(), lang->str) == langs.end())
                return log("patchs : %s : langue \"%s\" absente de cette ROM, ignorée", name.c_str(), lang->str.c_str());
            langs = {lang->str};
        }
        const std::string own = table && table->is_text() ? table->str : "";
        for (const auto &[e, ed] : edits_of(doc, name)) {
            const std::string at = name + " modif " + std::to_string(e);
            std::vector<std::pair<std::string, Json>> parts; // table -> modif
            if (const Json *of = ed.get("of"); of && of->is_text()) parts = parts_of(*of, ed, at);
            else if (own.empty()) patch_report(kError, at, "il faut \"text\" (nom du fichier de textes) ou \"of\"");
            else parts.emplace_back(own, ed);

            for (const auto &[t, part] : parts) {
                std::string last;
                for (const std::string &l : langs) {
                    std::string path = t.find('/') == std::string::npos ? "data/res/text/" + t + "_text_{lang}.cfg.bin" : t;
                    replace_all(path, "{lang}", l);
                    if (path == last) break; // chemin sans {lang} : une seule fois
                    last = path;
                    Patch p;
                    p.kind = Patch::texts;
                    p.source = at;
                    p.edits = {part};
                    add(std::move(p), path);
                }
            }
        }
    }

    // "of": "item:..." -> où sont son nom et sa description
    std::vector<std::pair<std::string, Json>> parts_of(const Json &of, const Json &ed, const std::string &at) {
        std::vector<std::pair<std::string, Json>> parts;
        GameName g;
        std::string why;
        if (!find_game_name(of.str, g, why)) return patch_report(kError, at, "%s", why.c_str()), parts;
        for (const bool noun : {true, false}) {
            const char *field = noun ? "name" : "text";
            const Json *value = ed.get(field);
            const uint32_t id = noun ? g.name_text : g.desc_text;
            if (!value) continue;
            if (!id) {
                patch_report(kError, at, "%s n'a pas de %s", of.str.c_str(), noun ? "nom" : "description");
                continue;
            }
            char hex[16];
            std::snprintf(hex, sizeof hex, "0x%08x", id);
            Json part;
            part.type = Json::object;
            part.fields = {{"id", Json::of_text(hex)}, {field, *value}};
            parts.emplace_back(noun ? g.name_table : g.desc_table, part);
        }
        return parts;
    }

    // { "image": "data/menu/....xi", "inner", "png": "images/x.png", "x", "y", "w", "h" }
    // { "icon": "item:..." ou [colonne, rangée], "png": "images/x.png" } : l'icône d'un objet, petite et grande
    void read_image_patch(const Json &j, const std::string &name) {
        const Json *image = j.get("image"), *icon = j.get("icon"), *png = j.get("png"), *inner = j.get("inner");
        if (!png || !png->is_text()) return patch_report(kError, name, "il faut \"png\" : chemin dans le dossier du mod, comme \"images/x.png\"");
        Patch p;
        p.kind = Patch::image;
        p.source = name;
        p.png = dir_ / utf8_path(png->str);
        if (!icon) {
            const auto whole = [&](const char *key) {
                const Json *v = j.get(key);
                return v && v->type == Json::number ? static_cast<int>(v->num) : 0;
            };
            if (!image->is_text()) return patch_report(kError, name, "\"image\" : chemin attendu");
            if (inner && inner->is_text()) p.inner = inner->str;
            p.area = {whole("x"), whole("y"), whole("w"), whole("h")};
            return add(std::move(p), image->str);
        }
        int x = -1, y = -1;
        if (icon->type == Json::list && icon->items.size() == 2) {
            x = static_cast<int>(icon->items[0].num), y = static_cast<int>(icon->items[1].num);
        } else if (icon->is_text()) {
            GameName g;
            std::string why;
            if (!icon->str.starts_with("item:")) return patch_report(kError, name, "\"icon\" : \"item:...\" ou [colonne, rangée] attendu");
            if (!find_game_name(icon->str, g, why)) return patch_report(kError, name, "%s", why.c_str());
            if (!find_item_icon(g.id, x, y)) return patch_report(kError, name, "%s n'a pas d'icône", icon->str.c_str());
        }
        if (x < 0 || x > 31 || y < 0 || y > 31) return patch_report(kError, name, "\"icon\" : colonne et rangée de 0 à 31 attendues");
        p.icon = true;
        char big[64];
        std::snprintf(big, sizeof big, "data/menu/item_icon/item_%04d.xi", y * 32 + x + 1);
        std::vector<RomEntry> there;
        rom_list(big, there);
        if (there.empty()) patch_report(kWarning, name, "pas de grande image pour la case [%d, %d], seule la petite change", x, y);
        else add(p, big);
        p.area = {x * 32, y * 32, 32, 32};
        add(std::move(p), "data/menu/item_icon/item_icon.xi");
    }

    // images\data\...\x.png remplace data/.../x.xi ; dans une archive : images\data\...\a.xa\000.png
    void read_images() {
        std::error_code ec;
        const fs::path root = dir_ / L"images";
        std::vector<fs::path> files;
        for (const auto &e : fs::recursive_directory_iterator(root / L"data", ec))
            if (e.is_regular_file(ec) && e.path().extension() == L".png") files.push_back(e.path());
        std::sort(files.begin(), files.end());
        for (const fs::path &f : files) {
            fs::path rel = f.lexically_relative(root);
            rel.replace_extension(L".xi");
            const std::u8string u8 = rel.generic_u8string();
            std::string path(u8.begin(), u8.end());
            Patch p;
            p.kind = Patch::image;
            p.source = mod_ + "/images/" + path.substr(5, path.size() - 7) + "png";
            p.png = f;
            for (const char *ext : {".xa/", ".pck/", ".xc/", ".xr/"})
                if (const size_t at = path.find(ext); at != std::string::npos) {
                    const size_t end = at + std::strlen(ext);
                    p.inner = path.substr(end);
                    path.resize(end - 1);
                    break;
                }
            add(std::move(p), path);
        }
    }

    // placements.json : personnages, coffres et déplacements posés sur les cartes (page « Cartes » de l'éditeur)
    void read_placements() {
        std::vector<std::string> errors;
        for (const Placement &one : placements_read(dir_, errors)) {
            const std::string at = mod_ + "/placements.json \"" + one.id + "\"";
            std::string why;
            for (const auto &[file, inner] : placement_files(one, why)) {
                Patch p;
                p.kind = Patch::place;
                p.source = at;
                p.inner = inner;
                p.placed = one;
                add(std::move(p), file);
            }
            if (!why.empty()) patch_report(kError, at, "%s", why.c_str());
        }
        for (const std::string &e : errors) patch_report(kError, e.substr(0, e.find(" : ")), "%s", e.substr(e.find(" : ") + 3).c_str());
    }

    fs::path dir_;
    std::string mod_;
    Options options_;
};

// Deux zones d'une même image se touchent ? (largeur ou hauteur 0 : jusqu'au bord de l'image)
bool overlap(const ImageArea &a, const ImageArea &b) {
    const auto cross = [](int at, int size, int at2, int size2) {
        return (!size2 || at < at2 + size2) && (!size || at2 < at + size);
    };
    return cross(a.x, a.w, b.x, b.w) && cross(a.y, a.h, b.y, b.h);
}

// Applique tous les patchs d'un fichier du jeu à `data`. false si rien n'a changé.
bool patch_file(const std::string &file, Bytes &data, const std::vector<size_t> &wanted, Patches &patches) {
    bool changed = false;
    std::map<std::string, PatchTrack> tracks;                // table (dans l'archive ou non) -> qui a écrit quoi
    std::map<std::string, std::vector<const Patch *>> drawn; // image -> patchs déjà posés dessus
    const auto apply = [&](Bytes &bytes, Patch &p, const std::string &name) {
        const Changes before = p.done;
        ++p.files;
        if (p.kind == Patch::place && name.ends_with("/npc.pck")) { // la position d'un nouveau personnage : un fichier de plus
            std::string why;
            if (!placement_add_files(bytes, p.placed, why)) return patch_report(kError, p.source, "%s : %s", name.c_str(), why.c_str()), false;
            ++p.done.added;
            return changed = true;
        }
        const bool ok = p.kind == Patch::image ? apply_to_image(bytes, p, name) : apply_to_cfg(bytes, p, name, tracks[name]);
        if (ok && p.kind == Patch::image) {
            for (const Patch *other : drawn[name])
                if (other->mod() != p.mod() && overlap(other->area, p.area))
                    conflict_add(p.mod(), other->mod(), file, "image " + name);
            drawn[name].push_back(&p);
        }
        const bool any = ok && (p.done.values != before.values || p.done.added != before.added ||
                                p.done.removed != before.removed || p.done.images != before.images);
        changed |= any;
        return any;
    };
    const std::vector<std::string> names = xpck_names(data);
    for (const size_t i : wanted) {
        Patch &p = patches[i];
        if (p.inner.empty()) {
            apply(data, p, file);
            continue;
        }
        for (const std::string &name : names) {
            if (!glob_match(p.inner.c_str(), name.c_str())) continue;
            Bytes inside;
            if (!xpck_find(data, name, inside) || !apply(inside, p, name)) continue;
            if (!xpck_replace(data, name, inside)) patch_report(kError, p.source, "impossible de reconstruire %s", file.c_str());
        }
    }
    return changed;
}

} // namespace

int apply_data_patches(const fs::path &game_dir, const fs::path &mods_dir) {
    std::error_code ec;
    const fs::path root = mods_dir.empty() ? game_dir / L"Data" / L"mods" / L"yw3" : mods_dir;
    const fs::path out_root = root / L"~patches";
    fs::remove_all(out_root, ec); // fait par nous seuls, refait à chaque lancement
    patch_report_clear();
    conflict_clear();
    content_clear();

    std::vector<fs::path> enabled; // ordre alphabétique, comme le jeu
    for (const auto &e : fs::directory_iterator(root, ec)) {
        if (!e.is_directory(ec) || e.path().filename().wstring().starts_with(L"~")) continue;
        if (!fs::exists(e.path() / L"disabled", ec)) enabled.push_back(e.path());
    }
    std::sort(enabled.begin(), enabled.end());
    conflict_scan_files(enabled);

    // Yo-kai ajoutés qui reprennent les fichiers d'un autre (apparences.txt)
    std::vector<std::string> look_errors;
    const std::vector<LookAlias> looks = look_aliases(enabled, look_errors);
    for (const std::string &e : look_errors) patch_report(kError, e.substr(0, e.find(" : ")), "%s", e.substr(e.find(" : ") + 3).c_str());

    Loader mods;
    for (const fs::path &mod : enabled) mods.read_mod(mod);

    int written = 0;
    for (const auto &[file, wanted] : mods.targets) {
        // le fichier de départ : celui du dernier mod qui le remplace déjà (include\), sinon la ROM
        Bytes data;
        std::string base;
        const auto start_from = [&](const std::string &path) {
            for (const fs::path &mod : enabled) {
                const fs::path p = mod / L"include" / utf8_path(path);
                if (fs::is_regular_file(p, ec) && read_file(p, data)) base = mod.filename().string();
            }
            if (base.empty() && rom_file(path.c_str(), data)) base = "ROM";
            return !base.empty();
        };
        // absent du jeu : l'image d'un Yo-kai ajouté part de celle dont il reprend les fichiers (taille, format)
        std::string like = file;
        for (int step = 0; !start_from(like) && step < 4 && look_alias_path(looks, like); ++step) {}
        if (base.empty()) {
            std::string told; // une fois par mod
            for (size_t i : wanted)
                if (mods.patches[i].source != told)
                    patch_report(kError, told = mods.patches[i].source, "%s introuvable dans les archives du jeu", file.c_str());
            for (size_t i : wanted) mods.patches[i].files = -1; // déjà dit : pas de second message plus bas
            continue;
        }
        if (base == "ROM" && rom_has_copies()) base = "ROM, version Infinite Inferno si elle le change";
        if (like != file) base += ", " + like;
        if (!patch_file(file, data, wanted, mods.patches)) continue;
        content_prepare_quests(file, data);

        const fs::path dst = out_root / L"include" / utf8_path(file);
        fs::create_directories(dst.parent_path(), ec);
        std::ofstream o(dst, std::ios::binary);
        o.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
        o.close();
        if (!o) {
            for (size_t i : wanted) patch_report(kError, mods.patches[i].source, "impossible d'écrire %s", file.c_str());
            continue;
        }
        ++written;
        log("patchs : %s modifié (base : %s)", file.c_str(), base.c_str());
    }

    written += quest_photos_write(out_root, enabled);

    // ce qui n'a rien trouvé, puis un résumé par mod
    std::vector<std::pair<std::string, Changes>> totals;
    for (const Patch &p : mods.patches) {
        if (p.files == 0) patch_report(kError, p.source, "%s introuvable dans l'archive", p.inner.c_str());
        for (size_t e = 0; e < p.found.size() && p.kind == Patch::rows && p.files > 0; ++e)
            if (p.found[e] == 0) {
                const Json *row = p.edits[e].get("row");
                patch_report(kError, p.source + " modif " + std::to_string(e), "aucune ligne %s ne correspond%s",
                             row ? row->str.c_str() : "?", p.star ? " dans les fichiers visés" : "");
            }
        if (totals.empty() || totals.back().first != p.mod()) totals.emplace_back(p.mod(), Changes{});
        totals.back().second.add(p.done);
    }
    for (const auto &[mod, done] : totals)
        if (done.any()) patch_report(PatchNote::ok, mod, "%s", done.text().c_str());
    conflict_report();
    content_check(root.parent_path(), game_dir);
    patch_report_save(root.parent_path() / L"yw3_modloader_patchs.txt");

    if (!written) fs::remove_all(out_root, ec);
    else log("patchs : %d fichier(s) modifié(s) dans %s", written, out_root.string().c_str());
    return written;
}
