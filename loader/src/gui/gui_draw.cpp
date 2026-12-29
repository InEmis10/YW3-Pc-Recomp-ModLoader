// Dessin : disposition, formes (arrondies), images, texte, fonds.
#include "gui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gui {
namespace {

using Poly = std::vector<SDL_FPoint>;
constexpr float kChar = 8.0f; // SDL_RenderDebugText : caractères de 8 x 8
constexpr float kPi = 3.14159265f;

SDL_Renderer *R() { return detail::renderer(); }
const Metrics &M() { return detail::state().metrics; }

void set_color(Color c) { sdl.SDL_SetRenderDrawColor(R(), c.r, c.g, c.b, c.a); }

// Contour d'un rectangle aux coins arrondis (sens des aiguilles d'une montre).
Poly rounded_poly(const SDL_FRect &r, float radius) {
    radius = std::max(0.0f, std::min({radius, r.w / 2, r.h / 2}));
    const SDL_FPoint c[4] = {{r.x + radius, r.y + radius}, {r.x + r.w - radius, r.y + radius},
                             {r.x + r.w - radius, r.y + r.h - radius}, {r.x + radius, r.y + r.h - radius}};
    constexpr int kSteps = 10;
    Poly p;
    for (int k = 0; k < 4; ++k)
        for (int s = 0; s <= kSteps; ++s) {
            const float a = kPi * (1.0f + k * 0.5f + 0.5f * s / kSteps);
            p.push_back({c[k].x + radius * std::cos(a), c[k].y + radius * std::sin(a)});
        }
    return p;
}

// Partie d'un polygone convexe au-dessus de y = limit.
Poly clip_below(const Poly &in, float limit) {
    Poly out;
    for (size_t i = 0; i < in.size(); ++i) {
        const SDL_FPoint a = in[i], b = in[(i + 1) % in.size()];
        const bool ain = a.y <= limit, bin = b.y <= limit;
        if (ain) out.push_back(a);
        if (ain != bin) out.push_back({a.x + (b.x - a.x) * (limit - a.y) / (b.y - a.y), limit});
    }
    return out;
}

// Polygone convexe, uni ou texturé : u = (x - uv.x) / uv.w, v = (y - uv.y) / uv.h (au-delà de 1 : répété).
void fill_poly(const Poly &p, Color c, SDL_Texture *tex = nullptr, SDL_FRect uv = {0, 0, 1, 1}) {
    if (p.size() < 3) return;
    const SDL_FColor fc{c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};
    std::vector<SDL_Vertex> v;
    std::vector<int> idx;
    for (const SDL_FPoint &pt : p) v.push_back({pt, fc, {(pt.x - uv.x) / uv.w, (pt.y - uv.y) / uv.h}});
    for (int i = 1; i + 1 < static_cast<int>(p.size()); ++i) idx.insert(idx.end(), {0, i, i + 1});
    sdl.SDL_RenderGeometry(R(), tex, v.data(), static_cast<int>(v.size()), idx.data(), static_cast<int>(idx.size()));
}

// Contour arrondi : anneau entre r et r agrandi de `thickness` (l'intérieur reste transparent).
void ring(const SDL_FRect &r, float radius, float thickness, Color c) {
    if (thickness <= 0) return;
    const Poly in = rounded_poly(r, radius);
    const Poly out = rounded_poly({r.x - thickness, r.y - thickness, r.w + 2 * thickness, r.h + 2 * thickness},
                                  std::max(0.0f, std::min({radius, r.w / 2, r.h / 2})) + thickness);
    const SDL_FColor fc{c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};
    std::vector<SDL_Vertex> v;
    std::vector<int> idx;
    const int n = static_cast<int>(in.size());
    for (int i = 0; i < n; ++i) {
        v.push_back({in[i], fc, {0, 0}});
        v.push_back({out[i], fc, {0, 0}});
    }
    for (int i = 0; i < n; ++i) {
        const int a = 2 * i, b = 2 * ((i + 1) % n);
        idx.insert(idx.end(), {a, a + 1, b, b, a + 1, b + 1});
    }
    sdl.SDL_RenderGeometry(R(), nullptr, v.data(), static_cast<int>(v.size()), idx.data(), static_cast<int>(idx.size()));
}

float default_radius() { return M().button_h * 0.6f; }

// Texte brut (déjà en ASCII), à l'échelle `scale`. Le découpage est aussi multiplié par l'échelle.
void raw_text(float x, float y, float scale, Color c, const char *s) {
    SDL_Rect clip{};
    const bool clipped = sdl.SDL_RenderClipEnabled(R()) && sdl.SDL_GetRenderClipRect(R(), &clip);
    sdl.SDL_SetRenderScale(R(), scale, scale);
    if (clipped) {
        const SDL_Rect scaled{static_cast<int>(clip.x / scale), static_cast<int>(clip.y / scale),
                              static_cast<int>(std::ceil(clip.w / scale)), static_cast<int>(std::ceil(clip.h / scale))};
        sdl.SDL_SetRenderClipRect(R(), &scaled);
    }
    set_color(c);
    sdl.SDL_RenderDebugText(R(), x / scale, y / scale, s);
    sdl.SDL_SetRenderScale(R(), 1.0f, 1.0f);
    if (clipped) sdl.SDL_SetRenderClipRect(R(), &clip);
}

float text_scale(int bigger) { return std::max(1.0f, M().scale + bigger); }


} // namespace

// --- disposition -------------------------------------------------------------------------------
SDL_FRect centered(float w, float h) { return {(M().w - w) / 2, (M().h - h) / 2, w, h}; }
SDL_FRect top_right(float w, float h) { return {M().w - w - M().pad * 2, M().pad * 2, w, h}; }
SDL_FRect inset(const SDL_FRect &r, float d) { return {r.x + d, r.y + d, std::max(0.0f, r.w - 2 * d), std::max(0.0f, r.h - 2 * d)}; }
SDL_FRect cut_top(SDL_FRect &r, float h, float gap) {
    const SDL_FRect out{r.x, r.y, r.w, h};
    r.y += h + gap; r.h = std::max(0.0f, r.h - h - gap);
    return out;
}
SDL_FRect cut_bottom(SDL_FRect &r, float h, float gap) {
    r.h = std::max(0.0f, r.h - h - gap);
    return {r.x, r.y + r.h + gap, r.w, h};
}
SDL_FRect cut_left(SDL_FRect &r, float w, float gap) {
    const SDL_FRect out{r.x, r.y, w, r.h};
    r.x += w + gap; r.w = std::max(0.0f, r.w - w - gap);
    return out;
}
SDL_FRect cut_right(SDL_FRect &r, float w, float gap) {
    r.w = std::max(0.0f, r.w - w - gap);
    return {r.x + r.w + gap, r.y, w, r.h};
}
bool contains(const SDL_FRect &r, SDL_FPoint p) { return p.x >= r.x && p.y >= r.y && p.x < r.x + r.w && p.y < r.y + r.h; }

// --- dessin ------------------------------------------------------------------------------------
void fill(const SDL_FRect &r, Color c) {
    set_color(c);
    sdl.SDL_RenderFillRect(R(), &r);
}

void rounded(const SDL_FRect &r, float radius, Color c) { fill_poly(rounded_poly(r, radius), c); }

void box(const SDL_FRect &r, Color inside, float radius, float outline) {
    if (radius < 0) radius = M().pad * 1.5f;
    if (outline < 0) outline = std::max(1.0f, M().scale);
    fill_poly(rounded_poly(r, radius), inside);
    ring(r, radius, outline, color::black);
}

void image(SDL_Texture *tex, const SDL_FRect &dst, const SDL_FRect *src, Color tint) {
    if (!tex) return;
    sdl.SDL_SetTextureColorMod(tex, tint.r, tint.g, tint.b);
    sdl.SDL_SetTextureAlphaMod(tex, tint.a);
    sdl.SDL_RenderTexture(R(), tex, src, &dst);
    sdl.SDL_SetTextureColorMod(tex, 255, 255, 255);
    sdl.SDL_SetTextureAlphaMod(tex, 255);
}

void image_9grid(SDL_Texture *tex, const SDL_FRect &src, const SDL_FRect &dst, float left, float right, float top,
                 float bottom, Color tint) {
    if (!tex) return;
    sdl.SDL_SetTextureColorMod(tex, tint.r, tint.g, tint.b);
    sdl.SDL_SetTextureAlphaMod(tex, tint.a);
    sdl.SDL_RenderTexture9Grid(R(), tex, &src, left, right, top, bottom, dst.h / src.h, &dst);
    sdl.SDL_SetTextureColorMod(tex, 255, 255, 255);
    sdl.SDL_SetTextureAlphaMod(tex, 255);
}

void highlight(const SDL_FRect &r, Color c) {
    const float t = std::max(2.0f, M().scale * 1.5f);
    ring(r, std::min(r.h / 2, default_radius() * 1.5f), t, c);
}

void clip(const SDL_FRect &r) {
    const SDL_Rect c{static_cast<int>(r.x), static_cast<int>(r.y), static_cast<int>(r.w), static_cast<int>(r.h)};
    sdl.SDL_SetRenderClipRect(R(), &c);
}
void unclip() { sdl.SDL_SetRenderClipRect(R(), nullptr); }

// --- texte -------------------------------------------------------------------------------------
std::string ascii(const std::string &utf8) {
    static const struct { const char *from; char to; } kFold[] = {
        {"à", 'a'}, {"â", 'a'}, {"ä", 'a'}, {"ç", 'c'}, {"é", 'e'}, {"è", 'e'}, {"ê", 'e'}, {"ë", 'e'},
        {"î", 'i'}, {"ï", 'i'}, {"ô", 'o'}, {"ö", 'o'}, {"ù", 'u'}, {"û", 'u'}, {"ü", 'u'}, {"ÿ", 'y'},
        {"À", 'A'}, {"Â", 'A'}, {"Ç", 'C'}, {"É", 'E'}, {"È", 'E'}, {"Ê", 'E'}, {"Î", 'I'}, {"Ô", 'O'},
        {"Ù", 'U'}, {"Û", 'U'}, {"œ", 'o'}, {"’", '\''}, {"«", '"'}, {"»", '"'}};
    std::string out;
    for (size_t i = 0; i < utf8.size();) {
        const unsigned char c = static_cast<unsigned char>(utf8[i]);
        if (c < 0x80) { out += static_cast<char>(c); ++i; continue; }
        const size_t len = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : 2;
        char repl = '?';
        for (const auto &f : kFold)
            if (utf8.compare(i, std::strlen(f.from), f.from) == 0) { repl = f.to; break; }
        out += repl;
        i += len;
    }
    return out;
}

// --- police du jeu ---
namespace {

// Décode l'UTF-8 en codes Unicode (un octet invalide donne '?').
std::vector<uint32_t> codes(const std::string &s) {
    std::vector<uint32_t> out;
    for (size_t i = 0; i < s.size();) {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        const int len = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 0;
        if (len == 0 || i + len > s.size()) { out.push_back('?'); ++i; continue; }
        uint32_t cp = len == 1 ? c : c & (0x3F >> (len - 1));
        for (int k = 1; k < len; ++k) cp = cp << 6 | (static_cast<unsigned char>(s[i + k]) & 0x3F);
        out.push_back(cp);
        i += len;
    }
    return out;
}

// La ligne de la police (18 pixels 3DS) occupe la même hauteur que l'ancienne ligne de texte
// (12 x échelle) : les mises en page restent valables.
float font_scale(const detail::Font &f, int bigger) { return 12.0f * text_scale(bigger) / static_cast<float>(f.line); }

float game_width(const detail::Font &f, const std::string &s, int bigger) {
    float w = 0;
    for (uint32_t cp : codes(s))
        if (const detail::Glyph *g = f.find(cp)) w += static_cast<float>(g->advance);
    return w * font_scale(f, bigger);
}

void game_text(const detail::Font &f, float x, float y, float scale, Color c, const std::string &s) {
    for (uint32_t cp : codes(s)) {
        const detail::Glyph *g = f.find(cp);
        if (!g) continue;
        if (g->w && g->h) {
            SDL_Texture *t = f.tex[g->channel];
            sdl.SDL_SetTextureColorMod(t, c.r, c.g, c.b);
            sdl.SDL_SetTextureAlphaMod(t, c.a);
            const SDL_FRect src{static_cast<float>(g->x), static_cast<float>(g->y), static_cast<float>(g->w),
                                static_cast<float>(g->h)};
            const SDL_FRect dst{x + g->ox * scale, y + g->oy * scale, g->w * scale, g->h * scale};
            sdl.SDL_RenderTexture(R(), t, &src, &dst);
        }
        x += static_cast<float>(g->advance) * scale;
    }
}

} // namespace

float text_width(const std::string &s, int bigger) {
    if (const detail::Font *f = detail::font()) return game_width(*f, s, bigger);
    return static_cast<float>(ascii(s).size()) * kChar * text_scale(bigger);
}

float text_height(int bigger) {
    if (detail::font()) return 12.0f * text_scale(bigger);
    return kChar * text_scale(bigger);
}

void text(float x, float y, const std::string &s, const TextStyle &st) {
    const float k = st.shrink > 0 ? st.shrink : 1.0f;
    const float w = text_width(s, st.bigger) * k;
    if (st.align == Align::center) x -= w / 2;
    else if (st.align == Align::right) x -= w;

    if (const detail::Font *f = detail::font()) {
        const float scale = font_scale(*f, st.bigger) * k;
        if (st.outline) {
            const float o = std::max(1.0f, scale * 0.75f);
            for (int dx = -1; dx <= 1; ++dx)
                for (int dy = -1; dy <= 1; ++dy)
                    if (dx || dy) game_text(*f, x + dx * o, y + dy * o, scale, color::outline, s);
        }
        game_text(*f, x, y, scale, st.color, s);
        return;
    }

    // police de secours : police de débogage SDL, ASCII seulement
    const std::string a = ascii(s);
    const float scale = text_scale(st.bigger) * k;
    if (st.outline) {
        const float o = std::max(1.0f, scale / 2);
        for (int dx = -1; dx <= 1; ++dx)
            for (int dy = -1; dy <= 1; ++dy)
                if (dx || dy) raw_text(x + dx * o, y + dy * o, scale, color::outline, a.c_str());
    }
    raw_text(x, y, scale, st.color, a.c_str());
}

namespace detail {

void draw_tooltip(const std::string &s, SDL_FPoint at) {
    const Metrics &m = M();
    const float max_w = std::max(m.button_h * 6, m.w * 0.35f);
    const float w = std::min(text_width(s) + m.pad * 2, max_w);
    // hauteur : on mesure le paragraphe hors de l'écran
    const float lines_h = paragraph({-100000, -100000, w - m.pad * 2, 100000}, s);
    SDL_FRect r{at.x + m.pad * 2, at.y + m.pad * 3, w, lines_h + m.pad * 2};
    r.x = std::min(r.x, m.w - r.w - m.pad);
    if (r.y + r.h > m.h - m.pad) r.y = at.y - r.h - m.pad;
    box(r, {20, 22, 32, 235});
    paragraph(inset(r, m.pad), s);
}

} // namespace detail

std::string fit(const std::string &s, float w, int bigger) {
    if (text_width(s, bigger) <= w) return s;
    std::string cut = s;
    while (!cut.empty()) {
        size_t n = cut.size() - 1;
        while (n > 0 && (static_cast<unsigned char>(cut[n]) & 0xC0) == 0x80) --n; // début du dernier caractère
        cut.erase(n);
        if (text_width(cut + "..", bigger) <= w) return cut + "..";
    }
    return {};
}

// Coupe aux espaces selon la largeur réelle du texte (police proportionnelle) ; un mot trop long
// est coupé au caractère.
float paragraph(const SDL_FRect &area, const std::string &s, const TextStyle &st) {
    const float line = 12.0f * text_scale(st.bigger);
    std::vector<std::string> lines;
    std::string cur;
    auto fits = [&](const std::string &t) { return text_width(t, st.bigger) <= area.w; };
    auto push_word = [&](std::string word) {
        const std::string joined = cur.empty() ? word : cur + " " + word;
        if (fits(joined)) { cur = joined; return; }
        if (!cur.empty()) { lines.push_back(cur); cur.clear(); }
        while (!word.empty() && !fits(word)) { // mot plus large que la zone
            size_t cut = word.size();
            while (cut > 1 && !fits(word.substr(0, cut))) {
                --cut;
                while (cut > 1 && (static_cast<unsigned char>(word[cut]) & 0xC0) == 0x80) --cut; // pas au milieu d'un caractère
            }
            lines.push_back(word.substr(0, cut));
            word.erase(0, cut);
        }
        cur = word;
    };
    std::string word;
    for (char c : s) {
        if (c == ' ') { if (!word.empty()) push_word(word); word.clear(); }
        else if (c == '\n') { if (!word.empty()) push_word(word); word.clear(); lines.push_back(cur); cur.clear(); }
        else word += c;
    }
    if (!word.empty()) push_word(word);
    if (!cur.empty()) lines.push_back(cur);

    float y = area.y;
    TextStyle left = st;
    left.align = Align::left;
    for (const std::string &l : lines) {
        if (y + line > area.y + area.h) break;
        text(area.x, y, l, left);
        y += line;
    }
    return y - area.y;
}

// --- fonds -------------------------------------------------------------------------------------
Background make_background(SDL_Texture *gradient, SDL_Texture *pattern, SDL_Texture *header) {
    Background bg;
    if (gradient) bg.layers.push_back({Layer::stretch, gradient});
    if (pattern) bg.layers.push_back({Layer::tile, pattern, texture_size(pattern).x});
    if (header) {
        bg.header = 1.9f;
        bg.layers.push_back({Layer::header, header, bg.header});
    }
    return bg;
}

Background shop_background() {
    Background bg = make_background(from_rom(YW3_BG_SHOP_GRADIENT), nullptr, from_rom(YW3_BG_SHOP_HEADER));
    // motifs entre le dégradé et le bandeau : cercles (grands) puis points
    auto at = bg.layers.begin() + (bg.layers.empty() ? 0 : 1);
    if (SDL_Texture *dots = from_rom(YW3_BG_SHOP_DOTS)) at = bg.layers.insert(at, {Layer::tile, dots, 64});
    if (SDL_Texture *circles = from_rom(YW3_BG_SHOP_CIRCLES)) bg.layers.insert(at, {Layer::tile, circles, 192});
    return bg;
}

void background(const SDL_FRect &r, const Background &bg, float radius) {
    if (radius < 0) radius = default_radius();
    const float outline = M().outline;
    const Poly shape = rounded_poly(r, radius);
    if (bg.layers.empty() || bg.layers.front().mode != Layer::stretch) fill_poly(shape, bg.fallback);
    for (const Layer &l : bg.layers) {
        if (!l.tex) continue;
        switch (l.mode) {
        case Layer::stretch: fill_poly(shape, l.tint, l.tex, r); break;
        case Layer::tile: {
            const float s = l.size * M().scale;
            fill_poly(shape, l.tint, l.tex, {r.x, r.y, s, s});
            break;
        }
        case Layer::header: {
            const float h = l.size * M().button_h;
            fill_poly(clip_below(shape, r.y + h), l.tint, l.tex, {r.x, r.y, r.w, h});
            break;
        }
        }
    }
    ring(r, radius, outline, color::black);
}

} // namespace gui
