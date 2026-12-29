#ifndef YW3MODLOADER_TOASTS_H
#define YW3MODLOADER_TOASTS_H

// Notifications : petits messages en bas à droite de l'écran, qui disparaissent seuls
// (api->notify). Visibles en jeu comme sur l'écran titre, au-dessus de tout le reste.
#include <cstdint>

// Dessine les notifications en cours. Dans la superposition, après la fenêtre « Mods ».
void toasts_draw();

// --- fonction de Yw3Api : ms = durée d'affichage (0 = 3 secondes) ---
void api_notify(const char *text, uint32_t ms);

#endif // YW3MODLOADER_TOASTS_H
