// Écriture d'images IMGC (.xi) : l'inverse de imgc_decode (l5_format.cpp), tuile par tuile.
#include "assets/l5_format.h"

#include <algorithm>
#include <cstring>
#include <map>
#include <unordered_map>

namespace {

uint16_t rd16(const uint8_t *p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }
void wr32(uint8_t *p, uint32_t v) {
    for (int i = 0; i < 4; ++i) p[i] = static_cast<uint8_t>(v >> (i * 8));
}

// --- compression LZ10, comme les images du jeu -----------------------------------------------------
// En-tête u32 : taille * 8 + méthode 1. Puis un octet de drapeaux pour 8 éléments (bit fort d'abord) :
// 0 = un octet tel quel, 1 = copie de 3 à 18 octets prise jusqu'à 4096 octets plus haut.
Bytes lz10_compress(const Bytes &in) {
    Bytes out(4);
    wr32(out.data(), static_cast<uint32_t>(in.size() << 3 | 1));
    std::unordered_map<uint32_t, std::vector<size_t>> seen; // 3 octets -> positions, de la plus ancienne à la plus récente
    const auto key = [&](size_t i) { return in[i] | in[i + 1] << 8 | in[i + 2] << 16; };
    const auto remember = [&](size_t i) { if (i + 3 <= in.size()) seen[static_cast<uint32_t>(key(i))].push_back(i); };
    for (size_t i = 0; i < in.size();) {
        const size_t flags = out.size();
        out.push_back(0);
        for (int bit = 0; bit < 8 && i < in.size(); ++bit) {
            size_t best = 0, from = 0;
            if (i + 3 <= in.size())
                if (const auto it = seen.find(static_cast<uint32_t>(key(i))); it != seen.end()) {
                    int tries = 32;
                    for (size_t k = it->second.size(); k-- > 0 && tries-- > 0 && best < 18;) {
                        const size_t at = it->second[k];
                        if (i - at > 4096) break;
                        size_t n = 0;
                        while (n < 18 && i + n < in.size() && in[at + n] == in[i + n]) ++n;
                        if (n > best) best = n, from = at;
                    }
                }
            if (best >= 3) {
                const size_t disp = i - from - 1;
                out[flags] |= static_cast<uint8_t>(0x80 >> bit);
                out.push_back(static_cast<uint8_t>((best - 3) << 4 | disp >> 8));
                out.push_back(static_cast<uint8_t>(disp));
                for (size_t n = 0; n < best; ++n) remember(i++);
            } else {
                out.push_back(in[i]);
                remember(i++);
            }
        }
    }
    return out;
}

} // namespace

Bytes l5_compress(const Bytes &in) {
    Bytes out = lz10_compress(in);
    if (out.size() < in.size() + 4) return out;
    out.resize(4);
    wr32(out.data(), static_cast<uint32_t>(in.size() << 3));
    out.insert(out.end(), in.begin(), in.end());
    return out;
}

namespace {

// --- ETC1 ------------------------------------------------------------------------------------------
constexpr int kEtcMod[8][2] = {{2, 8}, {5, 17}, {9, 29}, {13, 42}, {18, 60}, {24, 80}, {33, 106}, {47, 183}};

struct Sub { // la moitié d'un bloc 4x4
    int n = 0;
    int px[8][4] = {}; // R G B, poids (0 = transparent : sa couleur ne compte pas)
    int bit[8] = {};   // place du pixel dans le bloc
};

struct SubFit {
    int error = -1, table = 0;
    uint32_t bits = 0; // indices des 16 pixels : bit fort en haut, bit faible en bas
};

SubFit fit_sub(const Sub &s, const int color[3]) {
    SubFit best;
    for (int t = 0; t < 8; ++t) {
        SubFit f;
        f.error = 0, f.table = t;
        for (int p = 0; p < s.n; ++p) {
            int least = -1;
            uint32_t bits = 0;
            for (int m = 0; m < 4; ++m) { // bit fort = négatif, bit faible = grand écart
                const int d = (m & 2 ? -1 : 1) * kEtcMod[t][m & 1];
                int e = 0;
                for (int k = 0; k < 3; ++k) {
                    const int diff = std::clamp(color[k] + d, 0, 255) - s.px[p][k];
                    e += diff * diff;
                }
                if (least < 0 || e < least) least = e, bits = static_cast<uint32_t>(m >> 1) << (16 + s.bit[p]) | static_cast<uint32_t>(m & 1) << s.bit[p];
            }
            f.error += least * s.px[p][3];
            f.bits |= bits;
        }
        if (best.error < 0 || f.error < best.error) best = f;
    }
    return best;
}

// pixels[i] = R G B A, i = place dans le bloc (la même que etc1_block de l5_format.cpp)
uint64_t etc1_encode(const uint8_t pixels[16][4]) {
    const auto e4 = [](int v) { return v * 17; };
    const auto e5 = [](int v) { return v << 3 | v >> 2; };
    int best_error = -1;
    uint64_t best = 0;
    // pixels transparents : leur couleur ne compte pas, sauf si tout le bloc l'est
    const bool any = std::any_of(pixels, pixels + 16, [](const uint8_t *c) { return c[3] >= 8; });
    for (uint32_t flip = 0; flip < 2; ++flip) {
        Sub sub[2];
        int mean[2][3] = {};
        for (int i = 0; i < 16; ++i) {
            const int x = i / 4, y = i % 4;
            Sub &s = sub[flip ? y >= 2 : x >= 2];
            for (int k = 0; k < 3; ++k) s.px[s.n][k] = pixels[i][k];
            s.px[s.n][3] = !any || pixels[i][3] >= 8;
            s.bit[s.n++] = i;
        }
        for (int h = 0; h < 2; ++h) {
            int weight = 0;
            for (int p = 0; p < 8; ++p) {
                weight += sub[h].px[p][3];
                for (int k = 0; k < 3; ++k) mean[h][k] += sub[h].px[p][k] * sub[h].px[p][3];
            }
            for (int k = 0; k < 3; ++k) mean[h][k] = weight ? (mean[h][k] + weight / 2) / weight : 0;
        }
        for (const bool diff : {true, false}) {
            const int top = diff ? 31 : 15;
            SubFit fit[2];
            int color[2][3] = {};
            for (int h = 0; h < 2; ++h)
                for (int shift = -1; shift <= 1; ++shift) { // autour de la moyenne : plus sombre, plus clair
                    int c[3], full[3];
                    bool ok = true;
                    for (int k = 0; k < 3; ++k) {
                        c[k] = std::clamp((mean[h][k] * top + 127) / 255 + shift, 0, top);
                        // mode « écart » : la seconde couleur est à -4..3 de la première
                        if (diff && h == 1) ok &= c[k] - color[0][k] >= -4 && c[k] - color[0][k] <= 3;
                        full[k] = diff ? e5(c[k]) : e4(c[k]);
                    }
                    if (!ok) continue;
                    const SubFit f = fit_sub(sub[h], full);
                    if (fit[h].error < 0 || f.error < fit[h].error) {
                        fit[h] = f;
                        std::copy(c, c + 3, color[h]);
                    }
                }
            if (fit[1].error < 0) continue; // écart trop grand
            const int error = fit[0].error + fit[1].error;
            if (best_error >= 0 && error >= best_error) continue;
            best_error = error;
            uint32_t hi = 0;
            for (int k = 0; k < 3; ++k) {
                const int at = 24 - 8 * k; // octet de la composante
                if (diff) hi |= static_cast<uint32_t>(color[0][k] << 3 | ((color[1][k] - color[0][k]) & 7)) << at;
                else hi |= static_cast<uint32_t>(color[0][k] << 4 | color[1][k]) << at;
            }
            hi |= static_cast<uint32_t>(fit[0].table << 5 | fit[1].table << 2) | (diff ? 2u : 0u) | flip;
            best = static_cast<uint64_t>(hi) << 32 | (fit[0].bits | fit[1].bits);
        }
    }
    return best;
}

// --- pixels non compressés : l'inverse de read_pixel ------------------------------------------------
int pixel_bytes(uint8_t format) {
    switch (format) {
    case 0x00: return 4;
    case 0x03: return 3;
    case 0x01: case 0x04: case 0x0A: return 2;
    case 0x0B: return 1;
    default: return 0;
    }
}

void write_pixel(uint8_t format, const uint8_t *c, uint8_t *p) {
    const auto to = [](int v, int top) { return (v * top + 127) / 255; };
    const int grey = (c[0] * 299 + c[1] * 587 + c[2] * 114 + 500) / 1000;
    int v = 0;
    switch (format) {
    case 0x00: p[0] = c[3], p[1] = c[2], p[2] = c[1], p[3] = c[0]; return;
    case 0x03: p[0] = c[2], p[1] = c[1], p[2] = c[0]; return;
    case 0x0B: p[0] = static_cast<uint8_t>(to(grey, 15) << 4 | to(c[3], 15)); return;
    case 0x01: v = to(c[0], 15) << 12 | to(c[1], 15) << 8 | to(c[2], 15) << 4 | to(c[3], 15); break;
    case 0x04: v = to(c[0], 31) << 11 | to(c[1], 63) << 5 | to(c[2], 31); break;
    case 0x0A: v = grey << 8 | c[3]; break;
    default: break;
    }
    p[0] = static_cast<uint8_t>(v), p[1] = static_cast<uint8_t>(v >> 8);
}

} // namespace

bool imgc_encode(const Bytes &original, const Image &wanted, Bytes &out, std::string &why) {
    Image before;
    if (!imgc_decode(original, before)) return why = "image d'origine illisible", false;
    if (before.w != wanted.w || before.h != wanted.h) return why = "tailles différentes", false;
    const uint8_t format = original[0x0A];
    const bool etc = format == 0x1B || format == 0x1C;
    const int bpp = pixel_bytes(format);
    if (!etc && !bpp) return why = "format de police, non géré", false;

    const size_t tile_bytes = rd16(&original[0x0E]), table_off = rd32(&original[0x1C]);
    const size_t table_size = rd32(&original[0x38]), data_size = rd32(&original[0x3C]);
    Bytes table, data;
    if (!l5_decompress(&original[table_off], table_size, table) ||
        !l5_decompress(&original[table_off + table_size], data_size, data)) return why = "image d'origine illisible", false;
    const bool wide = table.size() >= 2 && rd16(table.data()) == 0x453;
    const size_t head = wide ? 8 : 0, each = wide ? 4 : 2, entries = (table.size() - head) / each;
    const size_t block_bytes = format == 0x1C ? 16 : 8;
    if (tile_bytes < (etc ? block_bytes * 4 : static_cast<size_t>(64 * bpp))) return why = "tuiles de taille inattendue", false;
    constexpr int kBlockPos[4][2] = {{0, 0}, {0, 4}, {4, 0}, {4, 4}}; // comme imgc_decode

    const int tiles_x = wanted.w / 8;
    const size_t tiles = static_cast<size_t>(tiles_x) * ((wanted.h + 7) / 8);
    std::map<Bytes, uint32_t> known; // tuiles identiques : une seule fois dans le fichier
    Bytes new_data;
    for (size_t t = 0; t < entries && t < tiles; ++t) {
        uint8_t *entry = &table[head + t * each];
        const uint32_t old = wide ? rd32(entry) : rd16(entry);
        const bool empty = old == (wide ? 0xFFFFFFFFu : 0xFFFFu);
        const int tx = static_cast<int>(t % static_cast<size_t>(tiles_x)) * 8, ty = static_cast<int>(t / static_cast<size_t>(tiles_x)) * 8;
        bool same = true;
        for (int y = ty; y < std::min(ty + 8, wanted.h) && same; ++y) {
            const size_t at = (static_cast<size_t>(y) * static_cast<size_t>(wanted.w) + static_cast<size_t>(tx)) * 4;
            same = std::memcmp(&before.rgba[at], &wanted.rgba[at], 32) == 0;
        }
        if (same && empty) continue; // tuile vide : reste vide

        Bytes tile(tile_bytes, 0);
        if (same) {
            std::copy_n(data.begin() + static_cast<std::ptrdiff_t>(old * tile_bytes), tile_bytes, tile.begin());
        } else {
            const auto pixel = [&](int x, int y, uint8_t *c) { // sous l'image (hauteur non multiple de 8) : transparent
                if (ty + y >= wanted.h) std::memset(c, 0, 4);
                else std::memcpy(c, &wanted.rgba[(static_cast<size_t>(ty + y) * static_cast<size_t>(wanted.w) + static_cast<size_t>(tx + x)) * 4], 4);
            };
            if (!etc) {
                for (int i = 0; i < 64; ++i) { // ordre « Z », comme imgc_decode
                    uint8_t c[4];
                    pixel((i >> 1 & 1) | (i >> 2 & 2) | (i >> 3 & 4), (i & 1) | (i >> 1 & 2) | (i >> 2 & 4), c);
                    write_pixel(format, c, &tile[static_cast<size_t>(i * bpp)]);
                }
            } else {
                for (int b = 0; b < 4; ++b) {
                    uint8_t px[16][4];
                    uint64_t alpha = 0;
                    for (int i = 0; i < 16; ++i) {
                        pixel(kBlockPos[b][0] + i % 4, kBlockPos[b][1] + i / 4, px[i]);
                        alpha |= static_cast<uint64_t>((px[i][3] * 15 + 127) / 255) << (4 * i);
                        if (format == 0x1B) px[i][3] = 255; // pas de transparence : toutes les couleurs comptent
                    }
                    const uint64_t color = etc1_encode(px);
                    uint8_t *p = &tile[static_cast<size_t>(b) * block_bytes];
                    const auto put = [&](uint64_t v) { for (int i = 0; i < 8; ++i) *p++ = static_cast<uint8_t>(v >> (8 * i)); };
                    if (format == 0x1C) put(alpha);
                    put(color);
                }
            }
        }
        const uint32_t next = static_cast<uint32_t>(new_data.size() / tile_bytes);
        const auto [it, added] = known.emplace(tile, next);
        if (added) new_data.insert(new_data.end(), tile.begin(), tile.end());
        if (!wide && it->second >= 0xFFFF) return why = "trop de tuiles différentes", false;
        entry[0] = static_cast<uint8_t>(it->second), entry[1] = static_cast<uint8_t>(it->second >> 8);
        if (wide) entry[2] = static_cast<uint8_t>(it->second >> 16), entry[3] = static_cast<uint8_t>(it->second >> 24);
    }

    // en-tête d'origine ; 0x34 taille de la table, 0x38 la même arrondie à 4, 0x3C taille des tuiles
    Bytes packed_table = lz10_compress(table);
    const Bytes packed_data = lz10_compress(new_data);
    out.assign(original.begin(), original.begin() + static_cast<std::ptrdiff_t>(table_off));
    wr32(&out[0x34], static_cast<uint32_t>(packed_table.size()));
    packed_table.resize((packed_table.size() + 3) & ~static_cast<size_t>(3), 0);
    wr32(&out[0x38], static_cast<uint32_t>(packed_table.size()));
    wr32(&out[0x3C], static_cast<uint32_t>(packed_data.size()));
    out.insert(out.end(), packed_table.begin(), packed_table.end());
    out.insert(out.end(), packed_data.begin(), packed_data.end());
    out.resize((out.size() + 3) & ~static_cast<size_t>(3), 0);
    return true;
}
