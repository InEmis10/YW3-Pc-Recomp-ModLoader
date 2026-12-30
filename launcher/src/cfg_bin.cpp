#include "cfgBin.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {

uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }

void put32(std::vector<uint8_t> &out, uint32_t v) {
    for (int i = 0; i < 4; ++i) out.push_back(static_cast<uint8_t>(v >> (i * 8)));
}

size_t align(size_t n, size_t to) { return (n + to - 1) & ~(to - 1); }

bool strip_end(std::string &s, const char *end) {
    if (!s.ends_with(end)) return false;
    s.resize(s.size() - std::strlen(end));
    return true;
}

} // namespace

uint32_t crc32_text(const std::string &s) {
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

bool CfgBin::read(const uint8_t *b, size_t size, std::string &why) {
    if (size < 0x10) return why = "trop court", false;
    const uint32_t n = rd32(b), str_at = rd32(b + 4), str_len = rd32(b + 8);
    if (str_at > size || str_len > size - str_at || n > size / 8) return why = "compressé ou pas un .cfg.bin (non géré)", false;
    rows.clear();
    size_t p = 0x10;
    for (uint32_t r = 0; r < n; ++r) {
        if (p + 5 > str_at) return why = "ligne tronquée", false;
        CfgRow row;
        row.key = rd32(b + p);
        const unsigned count = b[p + 4];
        const size_t types = p + 5, type_bytes = (count + 3) / 4;
        p = align(types + type_bytes, 4);
        if (p + count * 4 > str_at) return why = "ligne tronquée", false;
        row.types.assign(b + types, b + types + type_bytes);
        for (unsigned i = 0; i < count; ++i, p += 4) row.values.push_back(rd32(b + p));
        rows.push_back(std::move(row));
    }
    texts_.assign(reinterpret_cast<const char *>(b + str_at), str_len);
    text_count_ = rd32(b + 0xC);
    text_at_.clear();
    for (size_t at = 0; at < texts_.size();) {
        const size_t len = strnlen(texts_.data() + at, texts_.size() - at);
        text_at_.emplace(texts_.substr(at, len), static_cast<uint32_t>(at));
        at += len + 1;
    }

    // table des noms : taille, nombre, début et taille des noms, puis {CRC32, position du nom}
    names_.clear();
    const size_t keys = align(str_at + str_len, 16);
    tail_.clear();
    if (keys < size) tail_.assign(b + keys, b + size);
    if (tail_.size() >= 16) {
        const uint8_t *t = tail_.data();
        const uint32_t count = rd32(t + 4), at = rd32(t + 8);
        for (uint32_t i = 0; i < count && 16 + (i + 1) * 8 <= tail_.size(); ++i) {
            const size_t s = static_cast<size_t>(at) + rd32(t + 16 + i * 8 + 4);
            if (s >= tail_.size()) continue;
            const char *str = reinterpret_cast<const char *>(t + s);
            names_.emplace(rd32(t + 16 + i * 8), std::string(str, strnlen(str, tail_.size() - s)));
        }
    }
    return true;
}

std::vector<uint8_t> CfgBin::write() const {
    std::vector<uint8_t> out;
    const auto pad = [&](size_t to) { out.resize(align(out.size(), to), 0xFF); };
    put32(out, static_cast<uint32_t>(rows.size()));
    put32(out, 0); // début des textes, connu plus bas
    put32(out, static_cast<uint32_t>(texts_.size()));
    put32(out, text_count_);
    for (const CfgRow &r : rows) {
        put32(out, r.key);
        out.push_back(static_cast<uint8_t>(r.values.size()));
        out.insert(out.end(), r.types.begin(), r.types.end());
        pad(4);
        for (uint32_t v : r.values) put32(out, v);
    }
    pad(16);
    const uint32_t str_at = static_cast<uint32_t>(out.size());
    for (int i = 0; i < 4; ++i) out[4 + static_cast<size_t>(i)] = static_cast<uint8_t>(str_at >> (i * 8));
    out.insert(out.end(), texts_.begin(), texts_.end());
    pad(16);
    out.insert(out.end(), tail_.begin(), tail_.end());
    return out;
}

std::string CfgBin::text(uint32_t pos) const {
    if (pos >= texts_.size()) return {};
    return {texts_.data() + pos, strnlen(texts_.data() + pos, texts_.size() - pos)};
}

uint32_t CfgBin::add_text(const std::string &s) {
    if (const auto it = text_at_.find(s); it != text_at_.end()) return it->second;
    if (!texts_.empty() && texts_.back() != '\0') texts_.push_back('\0');
    const uint32_t at = static_cast<uint32_t>(texts_.size());
    texts_ += s;
    texts_.push_back('\0');
    ++text_count_;
    text_at_.emplace(s, at);
    return at;
}

std::string CfgBin::name(uint32_t key) const {
    if (const auto it = names_.find(key); it != names_.end()) return it->second;
    char hex[16];
    std::snprintf(hex, sizeof hex, "0x%08x", key);
    return hex;
}

int CfgBin::marker(uint32_t key, std::string &base) const {
    const auto it = names_.find(key);
    if (it == names_.end()) return 0;
    base = it->second;
    if (strip_end(base, "_LIST_BEG") || strip_end(base, "_LIST_BEGIN") || strip_end(base, "_BEGIN") || strip_end(base, "_BEG"))
        return 1;
    if (strip_end(base, "_LIST_END") || strip_end(base, "_END")) return -1;
    return 0;
}

bool CfgBin::list_of(size_t row, List &out) const {
    const std::string own = name(rows[row].key);
    std::string base;
    int depth = 0;
    size_t begin = row;
    for (;;) { // remonte jusqu'au début de la liste qui entoure la ligne
        if (begin == 0) return false;
        const int m = marker(rows[--begin].key, base);
        if (m < 0) ++depth;
        else if (m > 0 && depth-- == 0) break;
    }
    if (base != own) return false; // ligne rattachée à un élément d'une autre liste
    depth = 0;
    for (size_t i = begin + 1; i < rows.size(); ++i) {
        const int m = marker(rows[i].key, base);
        if (m > 0) ++depth;
        else if (m < 0 && depth-- == 0) return out = {begin, i}, true;
    }
    return false;
}

bool CfgBin::list_named(const std::string &row_name, List &out) const {
    std::string base;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (marker(rows[i].key, base) != 1 || base != row_name) continue;
        for (size_t k = i + 1, depth = 0; k < rows.size(); ++k) {
            const int m = marker(rows[k].key, base);
            if (m > 0) ++depth;
            else if (m < 0 && depth-- == 0) return out = {i, k}, true;
        }
    }
    return false;
}

// Fin de fichier : {taille, nombre, début et taille des noms}, {CRC32, position} par nom dans l'ordre des
// lignes, les noms, puis 16 octets « t2b » ; chaque partie est alignée à 16 (0xFF).
bool CfgBin::add_names(const std::vector<std::string> &names) {
    if (tail_.size() < 16) return false;
    const uint32_t size = rd32(&tail_[0]), count = rd32(&tail_[4]), at = rd32(&tail_[8]), len = rd32(&tail_[12]);
    if (at < 16 + count * 8 || size < at + len || size > tail_.size()) return false;
    std::vector<uint8_t> keys(tail_.begin() + 16, tail_.begin() + 16 + count * 8);
    std::vector<uint8_t> strings(tail_.begin() + at, tail_.begin() + at + len);
    uint32_t added = 0;
    for (const std::string &name : names) {
        const uint32_t key = crc32_text(name);
        if (!names_.emplace(key, name).second) continue;
        put32(keys, key), put32(keys, static_cast<uint32_t>(strings.size()));
        strings.insert(strings.end(), name.begin(), name.end());
        strings.push_back(0);
        ++added;
    }
    const uint32_t new_at = static_cast<uint32_t>(align(16 + keys.size(), 16)), new_len = static_cast<uint32_t>(strings.size());
    std::vector<uint8_t> out;
    for (const uint32_t v : {static_cast<uint32_t>(align(new_at + new_len, 16)), count + added, new_at, new_len}) put32(out, v);
    out.insert(out.end(), keys.begin(), keys.end());
    out.resize(new_at, 0xFF);
    out.insert(out.end(), strings.begin(), strings.end());
    out.resize(align(out.size(), 16), 0xFF);
    out.insert(out.end(), tail_.begin() + size, tail_.end());
    tail_ = std::move(out);
    return true;
}

bool CfgBin::add_list(const std::string &row_name) {
    if (!add_names({row_name + "_BEGIN", row_name, row_name + "_END"})) return false;
    CfgRow begin, end;
    begin.key = crc32_text(row_name + "_BEGIN"), begin.types = {kInt}, begin.values = {0};
    end.key = crc32_text(row_name + "_END");
    rows.push_back(begin), rows.push_back(end);
    return true;
}

size_t CfgBin::element_end(size_t row) const {
    List l;
    if (!list_of(row, l)) return row + 1;
    std::string base;
    int depth = 0;
    for (size_t i = row + 1; i < l.end; ++i) {
        if (depth == 0 && rows[i].key == rows[row].key) return i;
        depth += marker(rows[i].key, base);
    }
    return l.end;
}

size_t CfgBin::count(const List &l) const {
    std::string base, own, ignored;
    marker(rows[l.begin].key, own);
    const uint32_t key = crc32_text(own);
    size_t n = 0;
    int depth = 0;
    for (size_t i = l.begin + 1; i < l.end; ++i) {
        if (depth == 0 && rows[i].key == key) ++n;
        depth += marker(rows[i].key, ignored);
    }
    return n;
}

// Le nombre d'éléments est la dernière valeur de X_LIST_BEG. Quelques listes y rangent une capacité
// plus grande (VALUE_INFO : 256) : elle ne change que si elle devient trop petite.
void CfgBin::set_count(size_t begin, size_t before, size_t after) {
    CfgRow &r = rows[begin];
    if (r.values.empty() || r.type(r.values.size() - 1) != kInt) return;
    uint32_t &n = r.values.back();
    if (n == before || n < after) n = static_cast<uint32_t>(after);
}

void CfgBin::insert(size_t at, const std::vector<CfgRow> &element) {
    if (element.empty() || at > rows.size()) return;
    rows.insert(rows.begin() + static_cast<std::ptrdiff_t>(at), element.begin(), element.end());
    List l;
    if (!list_of(at, l)) return;
    const size_t n = count(l);
    set_count(l.begin, n - 1, n);
}

void CfgBin::erase(size_t row) {
    List l;
    const size_t end = element_end(row);
    const bool listed = list_of(row, l);
    const size_t n = listed ? count(l) : 0;
    rows.erase(rows.begin() + static_cast<std::ptrdiff_t>(row), rows.begin() + static_cast<std::ptrdiff_t>(end));
    if (listed) set_count(l.begin, n, n - 1);
}
