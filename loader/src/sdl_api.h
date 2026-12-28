#ifndef YW3MODLOADER_SDL_API_H
#define YW3MODLOADER_SDL_API_H

// Fonctions SDL3 utilisées par le chargeur, prises dans le SDL3.dll du jeu avec GetProcAddress :
// le chargeur n'est pas lié à SDL3, les en-têtes (third_party/SDL3) ne servent qu'aux types.
//
//   if (sdl_load()) sdl.SDL_RenderFillRect(r, &rect);
#include <SDL3/SDL.h>

#define YW3_SDL_FUNCTIONS(X)              \
    X(SDL_GetRenderWindow)                \
    X(SDL_GetRendererName)                \
    X(SDL_GetWindowPixelDensity)          \
    X(SDL_GetRenderOutputSize)            \
    X(SDL_GetRenderTarget)                \
    X(SDL_SetRenderTarget)                \
    X(SDL_GetRenderLogicalPresentation)   \
    X(SDL_SetRenderLogicalPresentation)   \
    X(SDL_RenderViewportSet)              \
    X(SDL_GetRenderViewport)              \
    X(SDL_SetRenderViewport)              \
    X(SDL_RenderClipEnabled)              \
    X(SDL_GetRenderClipRect)              \
    X(SDL_SetRenderClipRect)              \
    X(SDL_GetRenderScale)                 \
    X(SDL_SetRenderScale)                 \
    X(SDL_GetRenderDrawColor)             \
    X(SDL_SetRenderDrawColor)             \
    X(SDL_GetRenderDrawBlendMode)         \
    X(SDL_SetRenderDrawBlendMode)         \
    X(SDL_RenderFillRect)                 \
    X(SDL_RenderRect)                     \
    X(SDL_RenderDebugText)                \
    X(SDL_CreateTexture)                  \
    X(SDL_UpdateTexture)                  \
    X(SDL_SetTextureBlendMode)            \
    X(SDL_SetTextureScaleMode)            \
    X(SDL_SetTextureColorMod)             \
    X(SDL_RenderTexture9Grid)             \
    X(SDL_RenderGeometry)                 \
    X(SDL_GetTextureSize)                 \
    X(SDL_LoadPNG)                        \
    X(SDL_CreateTextureFromSurface)       \
    X(SDL_DestroySurface)                 \
    X(SDL_RenderTexture)                  \
    X(SDL_SetTextureAlphaMod)             \
    X(SDL_StartTextInput)                 \
    X(SDL_StopTextInput)

struct SdlApi {
#define YW3_SDL_FIELD(name) decltype(&::name) name = nullptr;
    YW3_SDL_FUNCTIONS(YW3_SDL_FIELD)
#undef YW3_SDL_FIELD
};

extern SdlApi sdl;

// Remplit `sdl` (une seule fois). false si SDL3.dll ou une fonction est introuvable : dans ce cas,
// ne rien dessiner.
bool sdl_load();

#endif // YW3MODLOADER_SDL_API_H
