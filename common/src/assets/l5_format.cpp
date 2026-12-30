#include "assets/l5_format.h"

#include <cstring>

namespace {

uint16_t rd16(const uint8_t *p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }
uint64_t rd64(const uint8_t *p) { return rd32(p) | static_cast<uint64_t>(rd32(p + 4)) << 32; }

// --- compression ------------------------------------------------------------------------------------
bool lz10(const uint8_t *s, size_t n, size_t size, Bytes &out) {
    size_t i = 0;
    while (out.size() < size) {
        if (i >= n) return false;
        const uint8_t flags = s[i++];
        for (int bit = 0; bit < 8 && out.size() < size; ++bit) {
            if (flags & (0x80 >> bit)) {
                if (i + 1 >= n) return false;
                const uint8_t b1 = s[i], b2 = s[i + 1];
                i += 2;
                const size_t len = (b1 >> 4) + 3, disp = ((b1 & 0xF) << 8 | b2) + 1;
                if (disp > out.size()) return false;
                for (size_t k = 0; k < len; ++k) out.push_back(out[out.size() - disp]);
            } else {
                if (i >= n) return false;
                out.push_back(s[i++]);
            }
        }
    }
    out.resize(size);
    return true;
}

bool rle(const uint8_t *s, size_t n, size_t size, Bytes &out) {
    size_t i = 0;
    while (out.size() < size) {
        if (i >= n) return false;
        const uint8_t f = s[i++];
        if (f & 0x80) {
            if (i >= n) return false;
            out.insert(out.end(), (f & 0x7F) + 3, s[i++]);
        } else {
            const size_t len = f + 1;
            if (i + len > n) return false;
            out.insert(out.end(), s + i, s + i + len);
            i += len;
        }
    }
    out.resize(size);
    return true;
}

// Huffman façon Nintendo : arbre en tête, puis des mots de 32 bits lus du bit 31 au bit 0.
bool huffman(const uint8_t *s, size_t n, size_t size, int bits, Bytes &out) {
    if (n < 1) return false;
    const size_t tree_size = (static_cast<size_t>(s[0]) + 1) * 2;
    if (tree_size > n) return false;
    size_t i = tree_size, pos = 1;
    uint8_t half = 0;
    int halves = 0;
    while (out.size() < size) {
        if (i + 4 > n) return false;
        const uint32_t word = rd32(s + i);
        i += 4;
        for (int k = 31; k >= 0 && out.size() < size; --k) {
            if (pos >= tree_size) return false;
            const uint8_t node = s[pos];
            const size_t next = (pos & ~static_cast<size_t>(1)) + (node & 0x3F) * 2 + 2;
            const bool one = (word >> k) & 1;
            const bool leaf = one ? node & 0x40 : node & 0x80;
            pos = one ? next + 1 : next;
            if (!leaf) continue;
            if (pos >= tree_size) return false;
            const uint8_t v = s[pos];
            pos = 1;
            if (bits == 8) {
                out.push_back(v);
            } else { // 4 bits : poids faible d'abord
                half |= static_cast<uint8_t>((v & 0xF) << (4 * halves));
                if (++halves == 2) { out.push_back(half); half = 0; halves = 0; }
            }
        }
    }
    return true;
}

// --- ETC1 -----------------------------------------------------------------------------------------
constexpr int kEtcMod[8][2] = {{2, 8}, {5, 17}, {9, 29}, {13, 42}, {18, 60}, {24, 80}, {33, 106}, {47, 183}};

uint8_t clamp8(int v) { return static_cast<uint8_t>(v < 0 ? 0 : v > 255 ? 255 : v); }

// Bloc ETC1 de 64 bits (ordre 3DS : little-endian). rgb[i * 3], i = indice du pixel dans le bloc.
void etc1_block(uint64_t v, uint8_t rgb[16 * 3]) {
    const uint32_t hi = static_cast<uint32_t>(v >> 32), lo = static_cast<uint32_t>(v);
    const bool diff = (hi >> 1) & 1, flip = hi & 1;
    const int t[2] = {static_cast<int>((hi >> 5) & 7), static_cast<int>((hi >> 2) & 7)};
    int c[2][3];
    if (diff) {
        auto d3 = [](uint32_t x) { return static_cast<int>(x & 4 ? x - 8 : x); };
        auto e5 = [](int x) { x &= 31; return (x << 3) | (x >> 2); };
        const int r = (hi >> 27) & 31, g = (hi >> 19) & 31, b = (hi >> 11) & 31;
        c[0][0] = e5(r), c[0][1] = e5(g), c[0][2] = e5(b);
        c[1][0] = e5(r + d3((hi >> 24) & 7)), c[1][1] = e5(g + d3((hi >> 16) & 7)), c[1][2] = e5(b + d3((hi >> 8) & 7));
    } else {
        c[0][0] = ((hi >> 28) & 15) * 17, c[0][1] = ((hi >> 20) & 15) * 17, c[0][2] = ((hi >> 12) & 15) * 17;
        c[1][0] = ((hi >> 24) & 15) * 17, c[1][1] = ((hi >> 16) & 15) * 17, c[1][2] = ((hi >> 8) & 15) * 17;
    }
    for (int x = 0; x < 4; ++x)
        for (int y = 0; y < 4; ++y) {
            const int i = x * 4 + y; // ordre des bits ETC1 (colonnes)
            const int sub = flip ? y >= 2 : x >= 2;
            const int msb = (lo >> (16 + i)) & 1, lsb = (lo >> i) & 1;
            const int m = kEtcMod[t[sub]][lsb];
            const int d = msb ? -m : m;
            for (int k = 0; k < 3; ++k) rgb[i * 3 + k] = clamp8(c[sub][k] + d);
        }
}

} // namespace

bool l5_decompress(const uint8_t *src, size_t size, Bytes &out) {
    out.clear();
    if (size < 4) return false;
    const uint32_t h = rd32(src);
    const size_t len = h >> 3;
    const uint8_t *s = src + 4;
    const size_t n = size - 4;
    out.reserve(len);
    switch (h & 7) {
    case 0:
        if (len > n) return false;
        out.assign(s, s + len);
        return true;
    case 1: return lz10(s, n, len, out);
    case 2: return huffman(s, n, len, 4, out);
    case 3: return huffman(s, n, len, 8, out);
    case 4: return rle(s, n, len, out);
    default: return false; // 5 (zlib) : pas utilisé par les fichiers lus ici
    }
}

bool xpck_locate(const Bytes &xa, const std::string &name, size_t &offset, size_t &size) {
    if (xa.size() < 0x14 || std::memcmp(xa.data(), "XPCK", 4) != 0) return false;
    const size_t count = xa[4] | (xa[5] & 0xF) << 8;
    const size_t info = rd16(&xa[6]) * 4, names = rd16(&xa[8]) * 4, data = rd16(&xa[10]) * 4;
    const size_t names_size = rd16(&xa[14]) * 4;
    if (names + names_size > xa.size() || info + count * 12 > xa.size()) return false;

    Bytes table;
    if (!l5_decompress(&xa[names], names_size, table)) return false;
    for (size_t i = 0; i < count; ++i) {
        const uint8_t *e = &xa[info + i * 12];
        const size_t name_off = rd16(e + 4);
        const size_t off = ((static_cast<size_t>(e[10]) << 16) | rd16(e + 6)) * 4;
        const size_t len = (static_cast<size_t>(e[11]) << 16) | rd16(e + 8);
        if (name_off >= table.size()) continue;
        const char *n = reinterpret_cast<const char *>(&table[name_off]);
        if (strnlen(n, table.size() - name_off) == name.size() && name.compare(0, name.size(), n, name.size()) == 0) {
            if (data + off + len > xa.size()) return false;
            offset = data + off;
            size = len;
            return true;
        }
    }
    return false;
}

std::vector<std::string> xpck_names(const Bytes &xa) {
    std::vector<std::string> out;
    if (xa.size() < 0x14 || std::memcmp(xa.data(), "XPCK", 4) != 0) return out;
    const size_t count = xa[4] | (xa[5] & 0xF) << 8;
    const size_t info = rd16(&xa[6]) * 4, names = rd16(&xa[8]) * 4, names_size = rd16(&xa[14]) * 4;
    if (names + names_size > xa.size() || info + count * 12 > xa.size()) return out;
    Bytes table;
    if (!l5_decompress(&xa[names], names_size, table)) return out;
    for (size_t i = 0; i < count; ++i) {
        const size_t at = rd16(&xa[info + i * 12 + 4]);
        if (at >= table.size()) continue;
        const char *n = reinterpret_cast<const char *>(&table[at]);
        out.emplace_back(n, strnlen(n, table.size() - at));
    }
    return out;
}

bool xpck_find(const Bytes &xa, const std::string &name, Bytes &out) {
    size_t off = 0, len = 0;
    if (!xpck_locate(xa, name, off, len)) return false;
    out.assign(xa.begin() + static_cast<std::ptrdiff_t>(off), xa.begin() + static_cast<std::ptrdiff_t>(off + len));
    return true;
}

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
    const size_t words = (xa.size() - data) / 4;
    for (size_t i = 0; i < 4; ++i) xa[16 + i] = static_cast<uint8_t>(words >> (8 * i));
    return true;
}

// En-tête (u16, en mots de 4 octets) : 0x06 fiches, 0x08 noms, 0x0A données, 0x0C taille des fiches, 0x0E taille des
// noms, 0x10 (u32) taille des données ; 0x04 : nombre de fichiers (12 bits). Fiche de 12 octets : CRC32 du nom,
// place du nom, place et taille du fichier. Les fiches sont triées par CRC32 (vérifié sur 220 archives du jeu).
bool xpck_add(Bytes &xa, const std::string &name, const Bytes &file) {
    size_t off = 0, len = 0;
    if (xpck_names(xa).empty() || xpck_locate(xa, name, off, len)) return false;
    const size_t count = xa[4] | (xa[5] & 0xF) << 8;
    const size_t info = rd16(&xa[6]) * 4, names = rd16(&xa[8]) * 4, data = rd16(&xa[10]) * 4, names_size = rd16(&xa[14]) * 4;
    Bytes table;
    if (names != info + count * 12 || data < names + names_size || !l5_decompress(&xa[names], names_size, table)) return false;

    uint32_t crc = 0xFFFFFFFFu;
    for (const char c : name) {
        crc ^= static_cast<uint8_t>(c);
        for (int k = 0; k < 8; ++k) crc = crc >> 1 ^ (crc & 1 ? 0xEDB88320u : 0);
    }
    crc = ~crc;

    Bytes body(xa.begin() + static_cast<std::ptrdiff_t>(data), xa.end());
    body.resize((body.size() + 3) & ~static_cast<size_t>(3), 0);
    const size_t at = body.size() / 4, name_at = table.size();
    body.insert(body.end(), file.begin(), file.end());
    body.resize((body.size() + 3) & ~static_cast<size_t>(3), 0);
    table.insert(table.end(), name.begin(), name.end());
    table.push_back(0);

    const size_t new_names = info + (count + 1) * 12, stored = (4 + table.size() + 3) & ~static_cast<size_t>(3);
    const size_t new_data = new_names + stored;
    if (count + 1 > 0xFFF || name_at > 0xFFFF || at > 0xFFFFFF || file.size() > 0xFFFFFF || new_data / 4 > 0xFFFF) return false;

    const auto put16 = [](uint8_t *p, size_t v) { p[0] = static_cast<uint8_t>(v), p[1] = static_cast<uint8_t>(v >> 8); };
    const auto put32 = [&](uint8_t *p, size_t v) { put16(p, v), put16(p + 2, v >> 16); };
    uint8_t entry[12];
    put32(entry, crc), put16(entry + 4, name_at), put16(entry + 6, at), put16(entry + 8, file.size());
    entry[10] = static_cast<uint8_t>(at >> 16), entry[11] = static_cast<uint8_t>(file.size() >> 16);

    size_t place = 0;
    const auto crc_of = [&](size_t i) { const uint8_t *e = &xa[info + i * 12]; return static_cast<uint32_t>(rd16(e) | rd16(e + 2) << 16); };
    while (place < count && crc_of(place) < crc) ++place;

    Bytes out(xa.begin(), xa.begin() + static_cast<std::ptrdiff_t>(info + count * 12));
    out.insert(out.begin() + static_cast<std::ptrdiff_t>(info + place * 12), entry, entry + 12);
    out.resize(new_data, 0);
    put32(&out[new_names], table.size() << 3); // méthode 0 : non compressé, comme un tiers des archives du jeu
    std::copy(table.begin(), table.end(), out.begin() + static_cast<std::ptrdiff_t>(new_names + 4));
    out[4] = static_cast<uint8_t>(count + 1);
    out[5] = static_cast<uint8_t>((xa[5] & 0xF0) | (count + 1) >> 8);
    put16(&out[8], new_names / 4), put16(&out[10], new_data / 4), put16(&out[12], (count + 1) * 3), put16(&out[14], stored / 4);
    put32(&out[16], body.size() / 4);
    out.insert(out.end(), body.begin(), body.end());
    xa = std::move(out);
    return true;
}

namespace {

// Formats non compressés : un pixel de `format` -> R G B A.
// Valeurs 16 bits en petit-boutiste. Vérifiés sur des images du jeu (aide, cartes, polices...).
int pixel_bytes(uint8_t format) {
    switch (format) {
    case 0x00: return 4;                         // RGBA8888 (octets A B G R)
    case 0x03: return 3;                         // RGB888 (octets B G R)
    case 0x01: case 0x02: case 0x04: case 0x0A: return 2;
    case 0x0B: return 1;                         // LA44
    default: return 0;
    }
}

void read_pixel(uint8_t format, const uint8_t *p, uint8_t *o) {
    auto n4 = [](unsigned v) { return static_cast<uint8_t>((v & 15) * 17); };
    auto n5 = [](unsigned v) { return static_cast<uint8_t>((v & 31) * 255 / 31); };
    auto n6 = [](unsigned v) { return static_cast<uint8_t>((v & 63) * 255 / 63); };
    const unsigned v = p[0] | (format == 0x00 || format == 0x03 || format == 0x0B ? 0 : p[1] << 8);
    switch (format) {
    case 0x00: o[0] = p[3], o[1] = p[2], o[2] = p[1], o[3] = p[0]; break;
    case 0x03: o[0] = p[2], o[1] = p[1], o[2] = p[0], o[3] = 255; break;
    case 0x01: o[0] = n4(v >> 12), o[1] = n4(v >> 8), o[2] = n4(v >> 4), o[3] = n4(v); break; // RGBA4444
    // RGBA5551. Utilisé seulement par les polices (fnt/*.xf) : un jeu de caractères par composante
    // de 5 bits (R, G, B), voir gui_font.cpp. Vérifié : lu en 4444, les caractères se mélangeaient.
    case 0x02: o[0] = n5(v >> 11), o[1] = n5(v >> 6), o[2] = n5(v >> 1), o[3] = v & 1 ? 255 : 0; break;
    case 0x04: o[0] = n5(v >> 11), o[1] = n6(v >> 5), o[2] = n5(v), o[3] = 255; break;   // RGB565
    case 0x0A: o[0] = o[1] = o[2] = static_cast<uint8_t>(v >> 8), o[3] = static_cast<uint8_t>(v); break; // LA88
    case 0x0B: o[0] = o[1] = o[2] = n4(v >> 4), o[3] = n4(v); break;                   // LA44
    default: break;
    }
}

} // namespace

bool imgc_decode(const Bytes &xi, Image &out) {
    if (xi.size() < 0x48 || std::memcmp(xi.data(), "IMGC", 4) != 0) return false;
    const uint8_t format = xi[0x0A];
    const size_t tile_bytes = rd16(&xi[0x0E]);
    const int w = rd16(&xi[0x10]), h = rd16(&xi[0x12]);
    const size_t table_off = rd32(&xi[0x1C]), table_size = rd32(&xi[0x38]), data_size = rd32(&xi[0x3C]);
    const bool etc = format == 0x1B || format == 0x1C;
    const int bpp = pixel_bytes(format);
    if (!etc && bpp == 0) return false;
    if (w <= 0 || h <= 0 || w % 8) return false; // hauteur pas forcément multiple de 8 (polices)
    if (table_off + table_size + data_size > xi.size()) return false;

    Bytes table, data;
    if (!l5_decompress(&xi[table_off], table_size, table)) return false;
    if (!l5_decompress(&xi[table_off + table_size], data_size, data)) return false;

    // table des tuiles : u16 (ou u32 après un en-tête de 8 octets commençant par 0x0453)
    const bool wide = table.size() >= 2 && rd16(table.data()) == 0x453;
    const size_t entries = wide ? (table.size() - 8) / 4 : table.size() / 2;
    auto entry = [&](size_t i) -> uint32_t { return wide ? rd32(&table[8 + i * 4]) : rd16(&table[i * 2]); };

    out.w = w, out.h = h;
    out.rgba.assign(static_cast<size_t>(w) * h * 4, 0);
    const int tiles_x = w / 8;
    const size_t block_bytes = format == 0x1C ? 16 : 8;
    // dans une tuile 8x8 : 4 blocs 4x4, et pixels indexés y*4+x (vérifié sur les textures du jeu)
    constexpr int kBlockPos[4][2] = {{0, 0}, {0, 4}, {4, 0}, {4, 4}};

    const size_t tiles = static_cast<size_t>(tiles_x) * ((h + 7) / 8);

    for (size_t t = 0; t < entries && t < tiles; ++t) {
        const uint32_t ti = entry(t);
        if (ti == 0xFFFF || ti == 0xFFFFFFFFu) continue; // tuile vide
        if ((ti + 1) * tile_bytes > data.size()) return false;
        const uint8_t *tile = &data[ti * tile_bytes];
        const int tx = static_cast<int>(t % tiles_x) * 8, ty = static_cast<int>(t / tiles_x) * 8;

        if (!etc) {
            // 64 pixels dans l'ordre « Z » : bits de l'indice = y0 x0 y1 x1 y2 x2 (vérifié sur les données)
            if (tile_bytes < static_cast<size_t>(64 * bpp)) return false;
            for (int i = 0; i < 64; ++i) {
                const int x = (i >> 1 & 1) | (i >> 2 & 2) | (i >> 3 & 4);
                const int y = (i & 1) | (i >> 1 & 2) | (i >> 2 & 4);
                if (ty + y >= h) continue;
                read_pixel(format, tile + i * bpp, &out.rgba[(static_cast<size_t>(ty + y) * w + tx + x) * 4]);
            }
            continue;
        }

        for (int b = 0; b < 4; ++b) {
            const uint8_t *blk = tile + b * block_bytes;
            const uint64_t alpha = format == 0x1C ? rd64(blk) : ~0ull;
            uint8_t rgb[16 * 3];
            etc1_block(rd64(format == 0x1C ? blk + 8 : blk), rgb);
            for (int x = 0; x < 4; ++x)
                for (int y = 0; y < 4; ++y) {
                    const int i = y * 4 + x;
                    const int px = tx + kBlockPos[b][0] + x, py = ty + kBlockPos[b][1] + y;
                    if (py >= h) continue;
                    uint8_t *o = &out.rgba[(static_cast<size_t>(py) * w + px) * 4];
                    o[0] = rgb[i * 3], o[1] = rgb[i * 3 + 1], o[2] = rgb[i * 3 + 2];
                    o[3] = static_cast<uint8_t>(((alpha >> (4 * i)) & 15) * 17);
                }
        }
    }
    return true;
}
