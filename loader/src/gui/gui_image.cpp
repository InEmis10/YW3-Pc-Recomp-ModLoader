// Images de l'interface : depuis la ROM (lues et décodées en mémoire) ou depuis le dossier d'un mod (PNG).
#include "gui_internal.h"
#include "assets/rom_assets.h"
#include "logger.h"

#include <filesystem>
#include <map>
#include <string>

namespace gui {
namespace {

std::map<std::string, SDL_Texture *> g_cache; // clé -> texture (nullptr : introuvable, on ne réessaie pas)

SDL_Texture *finish(SDL_Texture *t) {
    if (!t) return nullptr;
    sdl.SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    sdl.SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    return t;
}

SDL_Texture *load_rom(const char *archive, const char *image) {
    SDL_Renderer *r = detail::renderer();
    Image img;
    if (!r || !rom_image(archive, image, img)) return nullptr;
    SDL_Texture *t = sdl.SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, img.w, img.h);
    if (!t || !sdl.SDL_UpdateTexture(t, nullptr, img.rgba.data(), img.w * 4)) return nullptr;
    log("gui : %s/%s lu dans la ROM (%dx%d)", archive, image, img.w, img.h);
    return finish(t);
}

SDL_Texture *load_png(const std::filesystem::path &file) {
    SDL_Renderer *r = detail::renderer();
    std::error_code ec;
    if (!r || !std::filesystem::exists(file, ec)) return nullptr;
    const std::u8string utf8 = file.u8string(); // SDL attend de l'UTF-8
    SDL_Surface *s = sdl.SDL_LoadPNG(reinterpret_cast<const char *>(utf8.c_str()));
    if (!s) {
        log("gui : %s illisible (PNG attendu)", reinterpret_cast<const char *>(utf8.c_str()));
        return nullptr;
    }
    SDL_Texture *t = sdl.SDL_CreateTextureFromSurface(r, s);
    sdl.SDL_DestroySurface(s);
    if (t) log("gui : %s charge", reinterpret_cast<const char *>(utf8.c_str()));
    return finish(t);
}

template <class F> SDL_Texture *cached(const std::string &key, F load) {
    auto it = g_cache.find(key);
    if (it != g_cache.end()) return it->second;
    return g_cache[key] = load();
}

} // namespace

SDL_Texture *from_rom(const char *archive, const char *image) {
    if (!archive || !image) return nullptr;
    return cached(std::string("rom:") + archive + "/" + image, [&] { return load_rom(archive, image); });
}

SDL_Texture *from_mod(const char *mod, const char *path) {
    if (!mod || !path) return nullptr;
    // le dossier courant de l'Engine est celui du jeu
    const std::filesystem::path file = std::filesystem::path(L"Data\\mods\\yw3") /
                                       std::filesystem::path(std::u8string(reinterpret_cast<const char8_t *>(mod))) /
                                       std::filesystem::path(std::u8string(reinterpret_cast<const char8_t *>(path)));
    return cached(std::string("mod:") + mod + "/" + path, [&] { return load_png(file); });
}

SDL_Texture *from_mod_or_rom(const char *mod, const char *path, const char *archive, const char *image) {
    SDL_Texture *t = from_mod(mod, path);
    return t ? t : from_rom(archive, image);
}

SDL_FPoint texture_size(SDL_Texture *tex) {
    SDL_FPoint s{0, 0};
    if (tex) sdl.SDL_GetTextureSize(tex, &s.x, &s.y);
    return s;
}

} // namespace gui
