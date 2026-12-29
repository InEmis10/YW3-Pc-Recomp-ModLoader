#include "dataPatch.h"

#include "assets/rom_assets.h"
#include "logger.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

namespace {

// --- JSON minimal (objets, listes, textes, nombres, vrai/faux/null) -----------------------------
struct Json {
    enum Type { null, boolean, number, text, list, object } type = null;
    bool b = false;
    double num = 0;
    bool integer = false; // nombre écrit sans « . » ni exposant
    std::string str;
    std::vector<Json> items;
    std::vector<std::pair<std::string, Json>> fields;

    const Json *get(const char *key) const {
        for (const auto &[k, v] : fields)
            if (k == key) return &v;
        return nullptr;
    }
};

class JsonReader {
public:
    explicit JsonReader(const std::string &s) : s_(s) {}

    bool read(Json &out, std::string &error) {
        if (!value(out, 0) || (skip(), p_ != s_.size())) {
            error = error_.empty() ? "texte en trop" : error_;
            error += " (octet " + std::to_string(p_) + ")";
            return false;
        }
        return true;
    }

private:
    void skip() {
        while (p_ < s_.size() && (s_[p_] == ' ' || s_[p_] == '\t' || s_[p_] == '\r' || s_[p_] == '\n')) ++p_;
    }
    bool fail(const char *why) {
        if (error_.empty()) error_ = why;
        return false;
    }
    bool word(const char *w) {
        const size_t n = std::strlen(w);
        if (s_.compare(p_, n, w) != 0) return false;
        p_ += n;
        return true;
    }
    bool string(std::string &out) {
        if (p_ >= s_.size() || s_[p_] != '"') return fail("texte attendu");
        ++p_;
        while (p_ < s_.size() && s_[p_] != '"') {
            char c = s_[p_++];
            if (c == '\\' && p_ < s_.size()) {
                c = s_[p_++];
                switch (c) {
                case 'n': c = '\n'; break;
                case 't': c = '\t'; break;
                case 'r': c = '\r'; break;
                case 'u': { // \uXXXX -> UTF-8
                    if (p_ + 4 > s_.size()) return fail("\\u incomplet");
                    const unsigned cp = static_cast<unsigned>(std::strtoul(s_.substr(p_, 4).c_str(), nullptr, 16));
                    p_ += 4;
                    if (cp < 0x80) out += static_cast<char>(cp);
                    else if (cp < 0x800) out += static_cast<char>(0xC0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 63));
                    else
                        out += static_cast<char>(0xE0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 63)),
                            out += static_cast<char>(0x80 | (cp & 63));
                    continue;
                }
                default: break; // \" \\ \/
                }
            }
            out += c;
        }
        if (p_ >= s_.size()) return fail("texte non fermé");
        ++p_;
        return true;
    }
    bool value(Json &out, int depth) {
        if (depth > 64) return fail("trop imbriqué");
        skip();
        if (p_ >= s_.size()) return fail("fin du fichier inattendue");
        const char c = s_[p_];
        if (c == '{') {
            out.type = Json::object;
            ++p_;
            skip();
            if (p_ < s_.size() && s_[p_] == '}') return ++p_, true;
            for (;;) {
                std::string key;
                skip();
                if (!string(key)) return false;
                skip();
                if (p_ >= s_.size() || s_[p_] != ':') return fail("« : » attendu");
                ++p_;
                Json v;
                if (!value(v, depth + 1)) return false;
                out.fields.emplace_back(std::move(key), std::move(v));
                skip();
                if (p_ < s_.size() && s_[p_] == ',') { ++p_; continue; }
                if (p_ < s_.size() && s_[p_] == '}') return ++p_, true;
                return fail("« , » ou « } » attendu");
            }
        }
        if (c == '[') {
            out.type = Json::list;
            ++p_;
            skip();
            if (p_ < s_.size() && s_[p_] == ']') return ++p_, true;
            for (;;) {
                Json v;
                if (!value(v, depth + 1)) return false;
                out.items.push_back(std::move(v));
                skip();
                if (p_ < s_.size() && s_[p_] == ',') { ++p_; continue; }
                if (p_ < s_.size() && s_[p_] == ']') return ++p_, true;
                return fail("« , » ou « ] » attendu");
            }
        }
        if (c == '"') return out.type = Json::text, string(out.str);
        if (word("true")) return out.type = Json::boolean, out.b = true, true;
        if (word("false")) return out.type = Json::boolean, true;
        if (word("null")) return true;
        const size_t start = p_;
        while (p_ < s_.size() && std::strchr("+-0123456789.eE", s_[p_])) ++p_;
        if (p_ == start) return fail("valeur inconnue");
        out.type = Json::number;
        out.str = s_.substr(start, p_ - start);
        out.num = std::strtod(out.str.c_str(), nullptr);
        out.integer = out.str.find_first_of(".eE") == std::string::npos;
        return true;
    }

    const std::string &s_;
    size_t p_ = 0;
    std::string error_;
};

// --- outils ---------------------------------------------------------------------------------------
uint32_t crc32(const std::string &s) {
    static uint32_t table[256];
    if (!table[1])
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
    uint32_t c = 0xFFFFFFFFu;
    for (unsigned char ch : s) c = table[(c ^ ch) & 0xFF] ^ (c >> 8);
    return ~c;
}

uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }
void wr32(uint8_t *p, uint32_t v) {
    p[0] = static_cast<uint8_t>(v), p[1] = static_cast<uint8_t>(v >> 8), p[2] = static_cast<uint8_t>(v >> 16),
    p[3] = static_cast<uint8_t>(v >> 24);
}

bool read_file(const fs::path &p, std::string &out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

bool read_file(const fs::path &p, Bytes &out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

// --- cfg.bin --------------------------------------------------------------------------------------
// 0x00 nombre de lignes, 0x04 début des textes, 0x08 taille des textes. Lignes à 0x10 : u32 clé
// (CRC32 du nom), u8 nombre de valeurs, types sur 2 bits (0 texte, 1 entier, 2 flottant), alignés à
// 4, puis une valeur de 32 bits par colonne (pour un texte : sa position dans la zone des textes).
struct CfgRow {
    uint32_t key = 0;
    std::vector<uint8_t> type;
    std::vector<size_t> at; // position de chaque valeur dans le fichier
};

bool cfg_parse(const uint8_t *b, size_t size, std::vector<CfgRow> &rows, std::string &why) {
    if (size < 0x10) return why = "trop court", false;
    const uint32_t n = rd32(b), str_at = rd32(b + 4);
    if (str_at > size || n > size / 8) return why = "compressé ou pas un .cfg.bin (non géré)", false;
    size_t p = 0x10;
    for (uint32_t r = 0; r < n; ++r) {
        if (p + 5 > str_at) return why = "ligne tronquée", false;
        CfgRow row;
        row.key = rd32(b + p);
        const unsigned count = b[p + 4];
        const size_t types = p + 5;
        p = (types + (count + 3) / 4 + 3) & ~static_cast<size_t>(3);
        if (p + count * 4 > str_at) return why = "ligne tronquée", false;
        for (unsigned i = 0; i < count; ++i) {
            row.type.push_back(static_cast<uint8_t>(b[types + i / 4] >> (i % 4 * 2) & 3));
            row.at.push_back(p);
            p += 4;
        }
        rows.push_back(std::move(row));
    }
    return true;
}

std::string cfg_text(const uint8_t *b, size_t size, uint32_t off) {
    const uint32_t str_at = rd32(b + 4), len = rd32(b + 8);
    if (off >= len || str_at + off >= size) return {};
    const char *s = reinterpret_cast<const char *>(b + str_at + off);
    return {s, strnlen(s, std::min<size_t>(len - off, size - str_at - off))};
}

// Position d'un texte dans la zone des textes : un texte identique déjà là, sinon ajouté à la fin.
// La zone des clés qui suit (alignée sur 16 octets) est recopiée derrière, réalignée.
//   0x0C : nombre de textes.
uint32_t cfg_add_text(Bytes &cfg, const std::string &text) {
    const uint32_t str_at = rd32(&cfg[4]), len = rd32(&cfg[8]);
    for (uint32_t p = 0; p < len;) { // textes existants
        const char *s = reinterpret_cast<const char *>(&cfg[str_at + p]);
        const size_t n = strnlen(s, len - p);
        if (n == text.size() && text.compare(0, n, s, n) == 0) return p;
        p += static_cast<uint32_t>(n) + 1;
    }
    const size_t end = str_at + len, keys = (end + 15) & ~static_cast<size_t>(15);
    Bytes out(cfg.begin(), cfg.begin() + static_cast<std::ptrdiff_t>(end));
    out.insert(out.end(), text.begin(), text.end());
    out.push_back(0);
    while (out.size() % 16) out.push_back(0);
    if (keys < cfg.size()) out.insert(out.end(), cfg.begin() + static_cast<std::ptrdiff_t>(keys), cfg.end());
    wr32(&out[8], len + static_cast<uint32_t>(text.size()) + 1);
    wr32(&out[12], rd32(&out[12]) + 1);
    cfg.swap(out);
    return len;
}

// Remplace le fichier `name` d'une archive XPCK par `file` (taille quelconque) : les fichiers rangés
// après lui sont décalés. En-tête : 0x0A début des données / 4, 0x10 taille des données / 4 ; entrées
// de 12 octets : position / 4 (16 + 8 bits), taille (16 + 8 bits).
bool xpck_replace(Bytes &xa, const std::string &name, const Bytes &file) {
    size_t off = 0, size = 0;
    if (!xpck_locate(xa, name, off, size)) return false;
    const size_t count = xa[4] | (xa[5] & 0xF) << 8, info = (xa[6] | xa[7] << 8) * 4;
    const size_t data = (xa[10] | xa[11] << 8) * 4;
    const auto align = [](size_t n) { return (n + 3) & ~static_cast<size_t>(3); };
    const ptrdiff_t delta = static_cast<ptrdiff_t>(align(file.size())) - static_cast<ptrdiff_t>(align(size));
    if (file.size() > 0xFFFFFF) return false;
    for (size_t i = 0; i < count; ++i) {
        uint8_t *e = &xa[info + i * 12];
        size_t o = ((static_cast<size_t>(e[10]) << 16) | e[6] | e[7] << 8) * 4;
        if (data + o == off) { // le fichier remplacé : nouvelle taille
            e[8] = static_cast<uint8_t>(file.size()), e[9] = static_cast<uint8_t>(file.size() >> 8);
            e[11] = static_cast<uint8_t>(file.size() >> 16);
        } else if (data + o > off) {
            o = static_cast<size_t>(static_cast<ptrdiff_t>(o) + delta) / 4;
            e[6] = static_cast<uint8_t>(o), e[7] = static_cast<uint8_t>(o >> 8), e[10] = static_cast<uint8_t>(o >> 16);
        }
    }
    Bytes body(file.begin(), file.end());
    body.resize(align(file.size()), 0);
    xa.erase(xa.begin() + static_cast<ptrdiff_t>(off), xa.begin() + static_cast<ptrdiff_t>(off + align(size)));
    xa.insert(xa.begin() + static_cast<ptrdiff_t>(off), body.begin(), body.end());
    wr32(&xa[16], static_cast<uint32_t>((xa.size() - data) / 4));
    return true;
}

// Une valeur JSON -> 32 bits pour une colonne de type `type`. false (et `why`) si ça ne va pas.
bool to_raw(const Json &v, uint8_t type, uint32_t &raw, std::string &why) {
    if (v.type == Json::text && v.str.starts_with("0x")) {
        raw = static_cast<uint32_t>(std::strtoul(v.str.c_str() + 2, nullptr, 16));
        return true;
    }
    if (v.type == Json::text && v.str.starts_with("crc:")) {
        raw = crc32(v.str.substr(4));
        return true;
    }
    if (v.type != Json::number) return why = "valeur attendue : nombre, \"0x...\" ou \"crc:...\"", false;
    if (type == 2) {
        const float f = static_cast<float>(v.num);
        std::memcpy(&raw, &f, 4);
        return true;
    }
    if (!v.integer || v.num != std::floor(v.num)) return why = "colonne entière : nombre sans virgule attendu", false;
    raw = static_cast<uint32_t>(static_cast<int64_t>(v.num));
    return true;
}

bool parse_column(const std::string &k, unsigned &col) {
    char *end = nullptr;
    col = static_cast<unsigned>(std::strtoul(k.c_str(), &end, 10));
    return !k.empty() && *end == 0;
}

// Applique `edits` au .cfg.bin [b, b + size) sur place. Renvoie le nombre de valeurs changées, -1 si erreur.
int cfg_apply(Bytes &cfg, const Json &edits, const std::string &where_from) {
    std::vector<CfgRow> rows;
    std::string why;
    uint8_t *b = cfg.data();
    size_t size = cfg.size();
    if (!cfg_parse(b, size, rows, why)) {
        log("patchs : %s : %s", where_from.c_str(), why.c_str());
        return -1;
    }
    int changed = 0;
    for (size_t e = 0; e < edits.items.size(); ++e) {
        const Json &ed = edits.items[e];
        const std::string at = where_from + " modif " + std::to_string(e);
        const Json *row = ed.get("row"), *set = ed.get("set"), *where = ed.get("where"), *nth = ed.get("nth");
        if (!row || row->type != Json::text || !set || set->type != Json::object) {
            log("patchs : %s : il faut \"row\" (texte) et \"set\" (objet)", at.c_str());
            continue;
        }
        const uint32_t key = row->str.starts_with("0x") ? static_cast<uint32_t>(std::strtoul(row->str.c_str() + 2, nullptr, 16))
                                                         : crc32(row->str);
        std::vector<CfgRow *> hits;
        for (CfgRow &r : rows) {
            if (r.key != key) continue;
            bool ok = true;
            if (where && where->type == Json::object)
                for (const auto &[k, v] : where->fields) {
                    unsigned col;
                    if (!parse_column(k, col) || col >= r.type.size()) { ok = false; break; }
                    const uint32_t have = rd32(b + r.at[col]);
                    if (r.type[col] == 0) ok = v.type == Json::text && cfg_text(b, size, have) == v.str;
                    else {
                        uint32_t want;
                        std::string ignore;
                        ok = to_raw(v, r.type[col], want, ignore) && want == have;
                    }
                    if (!ok) break;
                }
            if (ok) hits.push_back(&r);
        }
        if (nth && nth->type == Json::number) {
            const size_t i = static_cast<size_t>(nth->num);
            if (nth->num < 0 || i >= hits.size()) {
                log("patchs : %s : ligne %s n°%zu introuvable (%zu trouvée(s))", at.c_str(), row->str.c_str(), i, hits.size());
                continue;
            }
            hits = {hits[i]};
        }
        if (hits.empty()) {
            log("patchs : %s : aucune ligne %s ne correspond", at.c_str(), row->str.c_str());
            continue;
        }
        for (CfgRow *r : hits)
            for (const auto &[k, v] : set->fields) {
                unsigned col;
                uint32_t raw;
                if (!parse_column(k, col) || col >= r->type.size()) {
                    log("patchs : %s : colonne \"%s\" absente (la ligne en a %zu)", at.c_str(), k.c_str(), r->type.size());
                    continue;
                }
                if (r->type[col] == 0) { // texte : ajouté à la zone des textes (les lignes ne bougent pas)
                    if (v.type != Json::text) {
                        log("patchs : %s : colonne %u : texte attendu", at.c_str(), col);
                        continue;
                    }
                    const uint32_t pos = cfg_add_text(cfg, v.str);
                    b = cfg.data();
                    size = cfg.size();
                    wr32(b + r->at[col], pos);
                    ++changed;
                    continue;
                }
                if (!to_raw(v, r->type[col], raw, why)) {
                    log("patchs : %s : colonne %u : %s", at.c_str(), col, why.c_str());
                    continue;
                }
                wr32(b + r->at[col], raw);
                ++changed;
            }
    }
    return changed;
}

struct Patch {
    std::string mod, source; // pour le journal
    Json edits;
};

} // namespace

int apply_data_patches(const fs::path &game_dir) {
    std::error_code ec;
    const fs::path root = game_dir / L"Data" / L"mods" / L"yw3";
    const fs::path out_root = root / L"~patches";
    fs::remove_all(out_root, ec); // fait par nous seuls, refait à chaque lancement

    std::vector<fs::path> enabled; // ordre alphabétique, comme le jeu
    for (const auto &e : fs::directory_iterator(root, ec)) {
        if (!e.is_directory(ec) || e.path().filename().wstring().starts_with(L"~")) continue;
        if (!fs::exists(e.path() / L"disabled", ec)) enabled.push_back(e.path());
    }
    std::sort(enabled.begin(), enabled.end());

    // fichier visé ("file|inner") -> modifs, dans l'ordre des mods puis des fichiers
    std::map<std::string, std::vector<Patch>> targets;
    for (const fs::path &mod : enabled) {
        std::vector<fs::path> files;
        for (const auto &e : fs::directory_iterator(mod / L"patches", ec))
            if (e.is_regular_file(ec) && e.path().extension() == L".json") files.push_back(e.path());
        std::sort(files.begin(), files.end());
        for (const fs::path &f : files) {
            const std::string name = mod.filename().string() + "/patches/" + f.filename().string();
            std::string text, error;
            Json doc;
            if (!read_file(f, text) || !JsonReader(text).read(doc, error)) {
                log("patchs : %s illisible : %s", name.c_str(), error.empty() ? "fichier introuvable" : error.c_str());
                continue;
            }
            std::vector<const Json *> entries;
            if (doc.type == Json::list)
                for (const Json &j : doc.items) entries.push_back(&j);
            else entries.push_back(&doc);
            for (const Json *j : entries) {
                const Json *file = j->get("file"), *inner = j->get("inner"), *edits = j->get("edits");
                if (!file || file->type != Json::text || !edits || edits->type != Json::list) {
                    log("patchs : %s : il faut \"file\" (texte) et \"edits\" (liste)", name.c_str());
                    continue;
                }
                std::string target = file->str;
                if (inner && inner->type == Json::text && !inner->str.empty()) target += "|" + inner->str;
                targets[target].push_back({mod.filename().string(), name, *edits});
            }
        }
    }

    int written = 0;
    for (auto &[target, patches] : targets) {
        const size_t bar = target.find('|');
        const std::string file = target.substr(0, bar), inner = bar == std::string::npos ? "" : target.substr(bar + 1);

        // le fichier de départ : celui du dernier mod qui le remplace déjà (include\), sinon la ROM
        Bytes data;
        std::string base = "ROM";
        for (const fs::path &mod : enabled) {
            const fs::path p = mod / L"include" / fs::path(std::u8string(file.begin(), file.end()));
            if (fs::is_regular_file(p, ec) && read_file(p, data)) base = mod.filename().string();
        }
        if (base == "ROM" && !rom_file(file.c_str(), data)) {
            log("patchs : %s introuvable dans les archives du jeu", file.c_str());
            continue;
        }
        if (base == "ROM" && rom_has_copies()) base = "ROM, version Infinite Inferno si elle le change";

        size_t off = 0, size = data.size();
        if (!inner.empty() && !xpck_locate(data, inner, off, size)) {
            log("patchs : %s introuvable dans %s", inner.c_str(), file.c_str());
            continue;
        }
        Bytes cfg(data.begin() + static_cast<std::ptrdiff_t>(off), data.begin() + static_cast<std::ptrdiff_t>(off + size));
        int changed = 0;
        for (const Patch &p : patches) {
            const int n = cfg_apply(cfg, p.edits, p.source);
            if (n > 0) changed += n;
        }
        if (!changed) continue;
        if (inner.empty()) data.swap(cfg);
        else if (cfg.size() == size) std::copy(cfg.begin(), cfg.end(), data.begin() + static_cast<std::ptrdiff_t>(off));
        else if (!xpck_replace(data, inner, cfg)) {
            log("patchs : %s : impossible de reconstruire %s", target.c_str(), file.c_str());
            continue;
        }

        const fs::path dst = out_root / L"include" / fs::path(std::u8string(file.begin(), file.end()));
        fs::create_directories(dst.parent_path(), ec);
        std::ofstream o(dst, std::ios::binary);
        o.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
        if (!o) {
            log("patchs : impossible d'écrire %s", dst.string().c_str());
            continue;
        }
        ++written;
        log("patchs : %s : %d valeur(s) changée(s) (%zu fichier(s) de patch, base : %s)", target.c_str(), changed,
            patches.size(), base.c_str());
    }
    if (!written) fs::remove_all(out_root, ec);
    else log("patchs : %d fichier(s) modifié(s) dans %s", written, out_root.string().c_str());
    return written;
}
