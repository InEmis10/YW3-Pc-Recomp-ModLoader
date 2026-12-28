// Police du jeu (fnt/ft_nrm.xf), lue dans la ROM : accents, japonais, même style que les menus.
//
// Format (vérifié sur la ROM) : une archive XPCK avec
//   - 000.xi  : image IMGC en RGBA5551 (format 0x02). Chaque composante de 5 bits contient son propre
//               jeu de caractères : canal 0 = R, canal 1 = G, canal 2 = B. Vérifié sur les 2 669
//               caractères : aucun ne touche un voisin dans sa composante.
//   - FNT.bin : en-tête "FNTC" puis des tables compressées (Level-5) :
//       0x0C u16 hauteur de ligne
//       0x1C u16 x6 : (position / 4, nombre) des tailles, des caractères, des petits caractères
//       taille     : s8 décalage x, s8 décalage y, u8 largeur, u8 hauteur
//       caractère  : u16 code UTF-16, u16 (taille & 0x3FF, avance >> 10),
//                    u32 (canal & 0xF, x >> 4 & 0x3FFF, y >> 18)
#include "gui_internal.h"
#include "assets/l5_format.h"
#include "assets/rom_assets.h"
#include "logger.h"

#include <algorithm>
#include <cstring>

namespace gui::detail {
namespace {

constexpr const char *kFontPath = "fnt/ft_nrm.xf";

uint16_t rd16(const Bytes &b, size_t o) { return static_cast<uint16_t>(b[o] | b[o + 1] << 8); }
uint32_t rd32(const Bytes &b, size_t o) { return rd16(b, o) | static_cast<uint32_t>(rd16(b, o + 2)) << 16; }

bool parse_table(const Bytes &fnt, Font &f) {
    if (fnt.size() < 0x28 || std::memcmp(fnt.data(), "FNTC", 4) != 0) return false;
    f.line = rd16(fnt, 0x0C);
    const size_t sizes_off = rd16(fnt, 0x1C) * 4u, sizes_n = rd16(fnt, 0x1E);
    const size_t chars_off = rd16(fnt, 0x20) * 4u, chars_n = rd16(fnt, 0x22);
    const size_t end_off = rd16(fnt, 0x24) * 4u;
    if (f.line <= 0 || sizes_off >= chars_off || chars_off >= end_off || end_off > fnt.size()) return false;

    Bytes sizes, chars;
    if (!l5_decompress(&fnt[sizes_off], chars_off - sizes_off, sizes) || sizes.size() < sizes_n * 4) return false;
    if (!l5_decompress(&fnt[chars_off], end_off - chars_off, chars) || chars.size() < chars_n * 8) return false;

    for (size_t i = 0; i < chars_n; ++i) {
        const uint16_t code = rd16(chars, i * 8);
        const uint16_t info = rd16(chars, i * 8 + 2);
        const uint32_t img = rd32(chars, i * 8 + 4);
        const size_t si = info & 0x3FF;
        if (si >= sizes_n) continue;
        Glyph g;
        g.ox = static_cast<int8_t>(sizes[si * 4]);
        g.oy = static_cast<int8_t>(sizes[si * 4 + 1]);
        g.w = sizes[si * 4 + 2];
        g.h = sizes[si * 4 + 3];
        g.advance = info >> 10;
        g.channel = img & 0xF;
        g.x = (img >> 4) & 0x3FFF;
        g.y = img >> 18;
        if (g.channel < 3) f.glyphs[code] = g;
    }
    return !f.glyphs.empty();
}

// Recopie chaque caractère dans une nouvelle texture (« atlas »), espacés de 2 pixels transparents.
// Dans l'image du jeu, les caractères se touchent : agrandis avec filtrage linéaire, chacun
// prenait des bouts de ses voisins. Ici le filtrage ne lit que du vide autour d'eux.
// Atlas blanc, avec le canal du caractère comme transparence (couleur : SetTextureColorMod).
bool make_textures(const Image &img, Font &f) {
    SDL_Renderer *r = renderer();
    if (!r) return false;
    constexpr int kComponent[3] = {0, 1, 2}; // canal 0 = R, 1 = G, 2 = B
    constexpr int kPad = 2, kWidth = 1024;

    // rangement en étagères : de gauche à droite, nouvelle rangée quand c'est plein
    int x = 0, y = 0, row_h = 0;
    for (auto &[code, g] : f.glyphs) {
        const int cw = g.w + kPad * 2, ch = g.h + kPad * 2;
        if (x + cw > kWidth) { x = 0; y += row_h; row_h = 0; }
        g.atlas_x = x + kPad;
        g.atlas_y = y + kPad;
        x += cw;
        row_h = std::max(row_h, ch);
    }
    const int height = y + row_h;
    if (height <= 0) return false;

    std::vector<uint8_t> px(static_cast<size_t>(kWidth) * height * 4, 0);
    for (size_t i = 0; i < px.size(); i += 4) px[i] = px[i + 1] = px[i + 2] = 255;
    for (auto &[code, g] : f.glyphs) {
        for (int gy = 0; gy < g.h; ++gy)
            for (int gx = 0; gx < g.w; ++gx) {
                const int sx = g.x + gx, sy = g.y + gy;
                if (sx >= img.w || sy >= img.h) continue;
                const uint8_t a = img.rgba[(static_cast<size_t>(sy) * img.w + sx) * 4 + kComponent[g.channel]];
                px[(static_cast<size_t>(g.atlas_y + gy) * kWidth + g.atlas_x + gx) * 4 + 3] = a;
            }
        g.x = g.atlas_x;
        g.y = g.atlas_y;
        g.channel = 0; // tout est dans une seule texture
    }

    SDL_Texture *t = sdl.SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, kWidth, height);
    if (!t || !sdl.SDL_UpdateTexture(t, nullptr, px.data(), kWidth * 4)) return false;
    sdl.SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    sdl.SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    f.tex[0] = f.tex[1] = f.tex[2] = t;
    return true;
}

} // namespace

const Font *font() {
    static Font f;
    static bool tried = false;
    if (tried) return f.ok ? &f : nullptr;
    if (!renderer()) return nullptr; // hors d'une image : on réessaiera
    tried = true;

    Bytes xf, xi, fnt;
    Image img;
    if (!rom_file(kFontPath, xf) || !xpck_find(xf, "000.xi", xi) || !xpck_find(xf, "FNT.bin", fnt)) {
        log("gui : police %s introuvable, police de secours", kFontPath);
        return nullptr;
    }
    if (!imgc_decode(xi, img) || !parse_table(fnt, f) || !make_textures(img, f)) {
        log("gui : police %s illisible, police de secours", kFontPath);
        return nullptr;
    }
    f.ok = true;
    log("gui : police %s lue dans la ROM (%zu caracteres, ligne %d)", kFontPath, f.glyphs.size(), f.line);
    return &f;
}

const Glyph *Font::find(uint32_t code) const {
    const auto it = glyphs.find(code);
    if (it != glyphs.end()) return &it->second;
    const auto q = glyphs.find('?');
    return q == glyphs.end() ? nullptr : &q->second;
}

} // namespace gui::detail
