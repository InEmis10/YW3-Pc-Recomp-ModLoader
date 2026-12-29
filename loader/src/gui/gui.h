#ifndef YW3MODLOADER_GUI_H
#define YW3MODLOADER_GUI_H

// Bibliothèque d'interface de la superposition : un seul en-tête à inclure.
//
// Mode « immédiat » : à chaque image, on décrit l'interface de haut en bas, et chaque élément
// répond tout de suite (un bouton renvoie true l'image où il est cliqué). Rien à créer ni à détruire.
//
//   gui::begin_frame(renderer, densite);           // fait par la superposition
//   if (gui::hotkey(SDLK_F10)) ouvert = !ouvert;
//   if (gui::button("ouvrir", gui::top_right(w, h), "Mods")) ouvert = !ouvert;
//   if (ouvert) {
//       SDL_FRect corps = gui::panel(gui::centered(600, 400), "Titre", gui::shop_background());
//       gui::text(corps.x, corps.y, "Bonjour");
//   }
//   gui::end_frame();
//
// Coordonnées : pixels de la fenêtre. Tailles : gui::metrics() donne les valeurs adaptées à la
// résolution (taille du texte, marges, hauteur des boutons).
//
// Images : depuis la ROM (macros de yw3_gui_paths.h) ou depuis le dossier d'un mod (PNG) :
//   gui::from_rom(YW3_BG_SHOP_GRADIENT)
//   gui::from_mod("mon_mod", "gui/fond.png")              // Data\mods\yw3\mon_mod\gui\fond.png
//   gui::from_mod_or_rom("mon_mod", "gui/fond.png", YW3_BG_SHOP_GRADIENT)
#include <SDL3/SDL.h>

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "yw3_gui_paths.h"

namespace gui {

// --- couleurs ----------------------------------------------------------------------------------
struct Color {
    Uint8 r = 255, g = 255, b = 255, a = 255;
};

namespace color {
constexpr Color white{255, 255, 255, 255};
constexpr Color black{0, 0, 0, 255};
constexpr Color text{255, 255, 255, 255};
constexpr Color text_dim{160, 165, 180, 255};
constexpr Color accent{240, 190, 70, 255};  // or : titres, étiquettes
constexpr Color error{255, 120, 100, 255};  // erreurs
constexpr Color good{140, 230, 120, 255};   // état correct
constexpr Color outline{40, 30, 20, 255};   // contour des textes
constexpr Color shade{0, 0, 0, 110};        // fond sombre transparent des cadres intérieurs
constexpr Color panel{16, 18, 26, 225};     // fond d'une fenêtre sans image
} // namespace color

// --- images ------------------------------------------------------------------------------------
// Toutes les images sont gardées en cache : les appeler à chaque image ne coûte rien.
// nullptr si introuvable (les éléments dessinent alors une forme simple à la place).
SDL_Texture *from_rom(const char *archive, const char *image);
SDL_Texture *from_mod(const char *mod, const char *path);
SDL_Texture *from_mod_or_rom(const char *mod, const char *path, const char *archive, const char *image);
SDL_FPoint texture_size(SDL_Texture *tex);

// --- tailles adaptées à la résolution -----------------------------------------------------------
struct Metrics {
    float w = 0, h = 0;   // taille de la fenêtre
    float scale = 1;      // agrandissement du texte (1 en 400p, 2 en 720p, 3 en 1080p...)
    float pad = 6;        // marge standard
    float line = 12;      // hauteur d'une ligne de texte
    float char_w = 8;     // largeur d'un caractère
    float button_h = 27;  // hauteur d'un bouton
    float outline = 2;    // épaisseur du contour noir des fenêtres
};
const Metrics &metrics();

// --- disposition -------------------------------------------------------------------------------
SDL_FRect centered(float w, float h);
SDL_FRect top_right(float w, float h);   // coin haut droit, avec une marge
SDL_FRect inset(const SDL_FRect &r, float d);
SDL_FRect cut_top(SDL_FRect &r, float h, float gap = 0);    // retire une bande en haut et la renvoie
SDL_FRect cut_bottom(SDL_FRect &r, float h, float gap = 0);
SDL_FRect cut_left(SDL_FRect &r, float w, float gap = 0);
SDL_FRect cut_right(SDL_FRect &r, float w, float gap = 0);
bool contains(const SDL_FRect &r, SDL_FPoint p);

// --- dessin ------------------------------------------------------------------------------------
void fill(const SDL_FRect &r, Color c);
void rounded(const SDL_FRect &r, float radius, Color c);
void box(const SDL_FRect &r, Color inside = color::shade, float radius = -1, float outline = -1); // cadre arrondi à contour noir
void image(SDL_Texture *tex, const SDL_FRect &dst, const SDL_FRect *src = nullptr, Color tint = color::white);
void image_9grid(SDL_Texture *tex, const SDL_FRect &src, const SDL_FRect &dst, float left, float right, float top,
                 float bottom, Color tint = color::white);
void highlight(const SDL_FRect &r, Color c = color::accent); // contour de couleur (sélection au clavier / à la manette)
void clip(const SDL_FRect &r);
void unclip();

// --- texte : police du jeu (fnt/ft_nrm.xf, lue dans la ROM : accents et japonais) ----------------
// Si la ROM est illisible, police de débogage SDL (ASCII : les accents sont alors retirés).
enum class Align { left, center, right };
struct TextStyle {
    Color color = color::text;
    bool outline = false;  // contour sombre, comme les libellés du jeu
    int bigger = 0;        // taille : +1 = un cran plus grand que le texte normal
    Align align = Align::left;
    float shrink = 1.0f;   // taille multipliée (ex. 0.8 : texte réduit pour tenir dans un bouton)
};
void text(float x, float y, const std::string &s, const TextStyle &style = {});
float text_width(const std::string &s, int bigger = 0);
float text_height(int bigger = 0);
// Texte coupé en lignes dans `area` ; renvoie la hauteur utilisée.
float paragraph(const SDL_FRect &area, const std::string &s, const TextStyle &style = {});
std::string ascii(const std::string &utf8);
// `s` raccourci avec ".." pour tenir dans `w` pixels.
std::string fit(const std::string &s, float w, int bigger = 0);

// --- fonds -------------------------------------------------------------------------------------
struct Layer {
    enum Mode { stretch, tile, header } mode = stretch;
    SDL_Texture *tex = nullptr;
    float size = 64;       // tile : taille d'un motif (pixels à l'échelle 1) ; header : hauteur en boutons
    Color tint = color::white;
};
struct Background {
    std::vector<Layer> layers;   // dessinés dans l'ordre
    Color fallback = color::panel;
    float header = 0;            // hauteur du bandeau du haut (en hauteurs de bouton), 0 = aucun
};
Background shop_background();   // menus de boutique (vert), lu dans la ROM
// Fond générique : un dégradé, et éventuellement des motifs répétés et un bandeau.
Background make_background(SDL_Texture *gradient, SDL_Texture *pattern = nullptr, SDL_Texture *header = nullptr);
void background(const SDL_FRect &r, const Background &bg, float radius = -1);

// --- entrées -----------------------------------------------------------------------------------
SDL_FPoint mouse();
bool hovered(const SDL_FRect &r);
bool hotkey(SDL_Keycode key);           // touche appuyée cette image ; elle ne va plus au jeu
bool key_pressed(SDL_Keycode key);      // touche appuyée cette image (sans la prendre au jeu)
float wheel(const SDL_FRect &r);        // crans de molette au-dessus de r (positif = vers le haut)
bool clicked_outside(const SDL_FRect &r); // clic qui n'est ni dans r ni sur un élément
void block(const SDL_FRect &r);         // la souris au-dessus de r ne va pas au jeu
void capture_all();                     // fenêtre modale : souris, clavier et manette ne vont plus au jeu
// Infobulle : `text` s'affiche par-dessus tout si la souris reste un instant sur `r`.
void tooltip(const SDL_FRect &r, const std::string &text);
// Manette : le bouton (SDL_GamepadButton) agit comme la touche `key`, si elle est un raccourci (hotkey).
// Dans une fenêtre modale, la manette navigue toute seule : croix = flèches, A = Entrée, B = Échap,
// L / R = Page préc. / Page suiv. (disposition Xbox).
void pad_bind(int button, SDL_Keycode key);
// true si l'interface prend les entrées au jeu : fenêtre modale ouverte, ou champ de saisie actif
// (d'après la dernière image). Lisible depuis n'importe quel thread.
bool input_captured();

// --- éléments ----------------------------------------------------------------------------------
// Un identifiant par élément interactif (texte unique, ou texte + numéro dans une liste).
using Id = uint64_t;
Id id(const char *name, int index = 0);

// Bouton en forme de pilule du jeu (bleue au repos, orange sélectionnée ou survolée).
bool button(Id id, const SDL_FRect &r, const std::string &label, bool selected = false);
inline bool button(const char *name, const SDL_FRect &r, const std::string &label, bool selected = false) {
    return button(id(name), r, label, selected);
}

// Fenêtre modale : fond, contour, bandeau titre. Renvoie la zone intérieure, sous le bandeau.
SDL_FRect panel(const SDL_FRect &r, const std::string &title, const Background &bg);

// Liste défilante de boutons. Molette au-dessus ; flèches haut / bas si `keyboard`.
// Renvoie true si la sélection a changé.
struct ListState {
    float scroll = 0;
    int selected = 0;
};
bool list(const char *name, const SDL_FRect &r, int count, ListState &state,
          const std::function<std::string(int)> &label, bool keyboard = true);

// Interrupteur : libellé à gauche, interrupteur à droite ; un clic sur la ligne inverse la valeur.
// Renvoie true si la valeur a changé.
bool toggle(Id id, const SDL_FRect &r, const std::string &label, bool &value);

// Curseur : glisser, molette au-dessus, ou flèches gauche / droite s'il est survolé.
// step = 0 : continu. Renvoie true si la valeur a changé.
bool slider(Id id, const SDL_FRect &r, float &value, float min, float max, float step = 0);
bool slider(Id id, const SDL_FRect &r, int &value, int min, int max, int step = 1);

// Onglets : une rangée de pilules, celle de `current` en orange. Page préc. / Page suiv. (L / R à
// la manette) changent d'onglet si `keyboard`. Renvoie true si l'onglet a changé.
bool tabs(const char *name, const SDL_FRect &r, const std::vector<std::string> &names, int &current,
          bool keyboard = false);

// Champ de saisie : un clic pour écrire, Entrée / Échap / clic ailleurs pour finir.
// Renvoie true si le texte a changé. `hint` : texte grisé quand il est vide.
bool text_field(Id id, const SDL_FRect &r, std::string &value, size_t max_bytes = 64, const std::string &hint = "");
bool text_field_active(Id id); // ce champ reçoit le clavier

// Étiquette + valeur sur une ligne ("Auteur : ..."). Avance `y` d'une ligne.
void field(float x, float &y, const std::string &name, const std::string &value);

// --- utilisé par la superposition ---------------------------------------------------------------
void begin_frame(SDL_Renderer *r, float density);
void end_frame();
bool feed(const SDL_Event &e);
// Touches appuyées depuis le dernier appel (clavier ; bouton A / Sud de la manette = YW3_KEY_RETURN),
// pour les déclencheurs (thread du jeu). Les touches prises par l'interface n'y sont pas.
std::vector<SDL_Keycode> take_game_keys();  // true : l'événement est pour l'interface, le jeu ne doit pas le voir

} // namespace gui

#endif // YW3MODLOADER_GUI_H
