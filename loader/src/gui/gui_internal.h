#ifndef YW3MODLOADER_GUI_INTERNAL_H
#define YW3MODLOADER_GUI_INTERNAL_H

// État partagé entre les fichiers de la bibliothèque (pas pour les utilisateurs de gui.h).
#include "gui.h"
#include "sdl_api.h"

#include <map>
#include <mutex>
#include <set>

namespace gui::detail {

// Entrées reçues entre deux images (remplies par feed, lues par begin_frame).
struct Input {
    SDL_FPoint mouse{-1, -1};
    bool down = false, up = false;   // bouton gauche appuyé / relâché
    SDL_FPoint down_pos{}, up_pos{};
    float wheel = 0;
    std::vector<SDL_Keycode> keys;   // touches appuyées (et boutons de manette traduits en touches)
    std::string text;                // texte tapé (champ de saisie actif)
};

struct State {
    std::mutex mutex;                // feed (boucle d'événements) / dessin
    SDL_Renderer *renderer = nullptr;
    float density = 1;
    Metrics metrics;

    Input pending;                   // en cours de remplissage par feed
    Input frame;                     // les entrées de l'image en cours de dessin

    Id active = 0;                   // élément sur lequel le clic a commencé
    bool press_ours = false;         // le dernier appui a été pris par l'interface

    // ce que l'image précédente a déclaré (feed s'en sert pour savoir quoi prendre au jeu)
    std::vector<SDL_FRect> blocked, blocked_next;
    bool modal = false, modal_next = false;
    std::set<SDL_Keycode> hotkeys, hotkeys_next;

    // champ de saisie qui reçoit le clavier (0 = aucun)
    Id focus = 0;
    bool focus_drawn = false;        // le champ a été dessiné cette image (sinon il perd la main)
    bool text_input_on = false;      // SDL_StartTextInput en cours
    uint64_t frame_no = 0;           // compteur d'images (clignotement du curseur, infobulles)

    // infobulle demandée cette image, dessinée par-dessus tout dans end_frame
    std::string tip, tip_last;
    SDL_FRect tip_area{};
    int tip_frames = 0;

    // manette : bouton -> touche, toujours (pad_bind) ou seulement en fenêtre modale (navigation)
    std::map<int, SDL_Keycode> pad_always;
};

// Infobulle : dessinée par end_frame (gui_draw.cpp).
void draw_tooltip(const std::string &text, SDL_FPoint at);

State &state();
SDL_Renderer *renderer();

// Police du jeu (gui_font.cpp). nullptr si la ROM est illisible : on garde la police de débogage SDL.
struct Glyph {
    int ox = 0, oy = 0;      // décalage du dessin dans la case du caractère
    int w = 0, h = 0;        // taille dans l'image
    int advance = 0;         // avance du crayon
    int channel = 0;         // texture (0 à 2)
    int x = 0, y = 0;        // position dans l'image
    int atlas_x = 0, atlas_y = 0; // position dans l'atlas espacé (gui_font.cpp)
};
struct Font {
    bool ok = false;
    int line = 18;           // hauteur de ligne (pixels de la 3DS)
    std::map<uint32_t, Glyph> glyphs; // par code Unicode
    SDL_Texture *tex[3] = {};
    const Glyph *find(uint32_t code) const; // '?' si absent
};
const Font *font();

} // namespace gui::detail

#endif // YW3MODLOADER_GUI_INTERNAL_H
