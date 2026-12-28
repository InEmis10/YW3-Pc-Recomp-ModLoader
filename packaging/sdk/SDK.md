# Kit de développement des mods de Yo-kai Watch 3 PC

Pour écrire des mods pour **YW3ModLoader**, le chargeur de mods de la version PC recompilée de
Yo-kai Watch 3. Le chargeur est fourni dans `chargeur\` ; les joueurs, eux, l'installent à part
(zip `YW3ModLoader-<version>.zip`, le même contenu).

```
chargeur/           le chargeur compilé (même version que l'API) : lance chargeur\installer.ps1
include/            l'API : #include "yw3mod.h"
mods/exemple/       mod de démonstration : réglages, événements, fenêtre (F9)
mods/test_argent/   détour d'une fonction du jeu (l'argent affiché devient 999 999)
CMakeLists.txt      compile chaque dossier de mods/ en mod.dll, et « deploy » les copie dans le jeu
SDK.md              ce fichier
```

Ce kit ne contient aucun fichier du jeu. Les images de l'interface sont lues dans la ROM du
joueur pendant le jeu : **ne mets jamais d'image ou de fichier extrait du jeu dans un mod.**


## 1. Préparer

0. Installe le chargeur : clic droit sur `chargeur\installer.ps1` > « Exécuter avec PowerShell ».
1. Un compilateur C **64 bits** : MinGW-w64 (par ex. MSYS2, paquet `mingw-w64-ucrt-x86_64-gcc`) et CMake.
   CLion les gère directement.
2. Ouvre ce dossier comme projet CMake.
3. Indique le dossier du jeu (celui qui contient `Engine.exe`) :
   `-DYW3_GAME_DIR="D:/Jeux/YKW3-PC"` dans les options CMake.
4. Cible **`deploy`** : compile tous les mods et les copie dans `Data\mods\yw3\`.
   Lance ensuite le jeu avec `YW3Mods.exe` (le lanceur du chargeur), pas `Engine.exe`.

Nouveau mod : copie `mods/exemple` sous un autre nom, puis recharge le projet CMake.
Le nom du dossier est l'identifiant du mod.


## 2. Un mod

```
Data\mods\yw3\<nom>\
    mod.dll        le code (facultatif)
    info.json      { "Author", "Version", "Description", "Dependencies": [...], "LoadAfter": [...] }
    gui\           tes images PNG (api->gui->from_mod("gui/fond.png"))
    romfs\         fichiers entiers du RomFS, même chemin que dans la ROM
    include\       fichiers à l'intérieur des archives .fa, ex. include\data\res\item\item_config_0.03.46.cfg.bin
    loose\         fichier sans chemin : associé au seul chemin d'archive qui finit pareil
    textures\      textures HD (<hash>.png)
    settings.json  réglages du mod (créé par le chargeur)
    disabled       fichier vide : mod désactivé (code et données)
```

- **Les données** (`romfs`, `include`, `loose`, `textures`) sont appliquées par le jeu lui-même au
  lancement. Un mod peut n'être fait que de données, sans `mod.dll`. Si deux mods remplacent le même
  fichier, le dernier dans l'ordre alphabétique gagne.
- **`Dependencies`** : mods à charger avant celui-ci ; s'il en manque un, ce mod n'est pas chargé.
  **`LoadAfter`** : chargés avant s'ils sont là.


## 3. Le code

```c
#include "yw3mod.h"

YW3MOD_DECLARE_API_VERSION();   /* obligatoire : la version de l'API attendue */
static const Yw3Api *api;       /* ce nom est utilisé par les macros BASE_GAME_INPUT_LOCK()... */

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;
    api->log("bonjour");
    return 1;                   /* 0 = le mod refuse de se charger */
}
```

En C (recommandé) ou en C++ (`extern "C"` est déjà dans les en-têtes). Ne fais passer aucun objet
C++ par l'API. Un plantage dans `Yw3ModInit` est rattrapé (le mod passe en erreur, le jeu continue) ;
un plantage plus tard, dans un rappel ou un détour, fait planter le jeu.

### Le jeu

Le jeu est un programme 3DS (ARM) recompilé : chaque fonction est connue par son **adresse ARM**.

| Champ | Rôle |
|---|---|
| `api->mem` | mémoire de la 3DS : `api->mem + adresse_arm` |
| `api->find(addr)` | la fonction recompilée à cette adresse, ou NULL |
| `api->call(ctx, addr)` | appelle une fonction : arguments dans `ctx->r[0..3]`, résultat dans `ctx->r[0]` |
| `api->hook(addr, detour, &original)` | détourne une fonction ; 0 si refusé |

```c
static RecompFn original_get_money;
static void my_get_money(Ctx *ctx) {
    original_get_money(ctx);   /* toujours appeler l'original : d'autres mods sont peut-être derrière */
    ctx->r[0] = 999999;
}
api->hook(YW3_PLAYER_GET_MONEY, my_get_money, &original_get_money);
```

- Plusieurs mods peuvent détourner la même fonction : le dernier chargé passe en premier.
- Adresses nommées : `yw3_addrs.h` (noms du jeu) ; ajoute les tiennes dans `yw3_addrs_user.h`.
- Les adresses valent pour **l'édition européenne française** du jeu.
- Utilise `api->mem`, pas `rd32` / `recomp_mem` de `recomp.h` (réservés au code du jeu).

### Événements

`api->on(événement, rappel, user)` ; rappel : `void f(void *user)`.

| Événement | Quand |
|---|---|
| `YW3_EVENT_FRAME` | à chaque image, dans le thread de rendu : le seul moment où l'interface dessine |
| `YW3_EVENT_TITLE_ENTER` / `YW3_EVENT_TITLE_LEAVE` | arrivée sur l'écran titre / départ |
| `YW3_EVENT_SETTINGS_CHANGED` | le joueur a changé un réglage de ce mod |

### Réglages

```c
int taille = api->setting_int("taille", "Taille (%)", 50, 30, 90, 10); /* clé, libellé, défaut, min, max, pas */
int actif  = api->setting_bool("actif", "Activé", 1);
int theme  = api->setting_choice("theme", "Thème", "Clair|Sombre", 0); /* renvoie l'indice */
```

Le premier appel déclare le réglage, les suivants renvoient sa valeur (appel rapide). Le joueur les
change dans l'onglet « Réglages » de la fenêtre « Mods » ; ils sont gardés dans `settings.json`.

### Interface (`api->gui`)

Mode immédiat : on décrit l'interface à chaque image, dans le rappel `YW3_EVENT_FRAME`. Les noms des
éléments (`"fermer"`) sont propres à chaque mod.

```c
static int ouvert;
static void frame(void *user) {
    const Yw3Gui *g = api->gui;
    if (g->hotkey(YW3_KEY_F(9))) ouvert = !ouvert;
    if (!ouvert) return;
    Yw3Rect corps = g->panel(g->centered(500, 300), "Mon mod");   /* fenêtre modale */
    if (g->button("fermer", g->cut_bottom(&corps, 40, 6), "Fermer", 0)) ouvert = 0;
    g->paragraph(corps, "Bonjour !", YW3_WHITE);
}
/* dans Yw3ModInit : api->on(YW3_EVENT_FRAME, frame, NULL); */
```

| Famille | Fonctions |
|---|---|
| Tailles | `metrics` (taille de la fenêtre, échelle, marge, hauteur de ligne et de bouton) |
| Disposition | `centered`, `top_right`, `inset`, `cut_top`, `cut_bottom`, `cut_left`, `cut_right` |
| Images | `from_rom` (ROM du joueur, macros de `yw3_gui_paths.h`), `from_mod` (PNG du mod), `texture_size`, `image` |
| Dessin | `fill`, `box`, `text` (police du jeu, UTF-8), `text_width`, `text_height`, `paragraph` |
| Éléments | `panel`, `button`, `list`, `field`, `toggle`, `slider`, `tabs`, `text_field`, `tooltip`, `highlight` |
| Entrées | `hotkey` (touche gardée pour le mod), `key_pressed` (laissée au jeu), `hovered`, `clicked_outside`, `block` |

- Une fenêtre `panel` est modale : le jeu ne reçoit plus ni clavier, ni souris, ni manette.
- À la manette, dans une fenêtre : croix = flèches, A = Entrée, B = Échap, L / R = `YW3_KEY_PAGEUP` / `PAGEDOWN`.
- Couleurs : `yw3_rgba(r, g, b, a)`, `YW3_WHITE`, `YW3_ACCENT`, `YW3_TEXT_DIM`, `YW3_GOOD`, `YW3_ERROR`, `YW3_SHADE`.
- Texte : options `YW3_TEXT_OUTLINE`, `YW3_TEXT_BIG`, `YW3_TEXT_CENTER`, `YW3_TEXT_RIGHT` (à combiner avec `|`).
- **F10** et **R3** sont pris par la fenêtre « Mods » du chargeur.

### Entrées du jeu

| Macro | Le jeu | L'interface |
|---|---|---|
| `BASE_GAME_INPUT_LOCK()` / `BASE_GAME_INPUT_UNLOCK()` | ne reçoit plus rien | continue |
| `INPUT_LOCK()` / `INPUT_UNLOCK()` | ne reçoit plus rien | ne reçoit plus rien, F10 compris |

Chaque mod a ses propres verrous. Avec `INPUT_LOCK()`, le joueur ne peut plus rien faire : lève-le
toi-même (minuteur, événement). Variable de l'API sous un autre nom que `api` :
`#define YW3MOD_API_VAR mon_api` avant `#include "yw3mod.h"`.

### Divers

- `api->log(fmt, ...)` : `Data\mods\yw3_modloader.log`, préfixé du nom du mod ; aussi dans l'onglet « Journal ».
- `api->mod_id()` : le nom du mod.
- `api->version` : version de l'API du chargeur. Inutile de la tester : un chargeur trop ancien
  refuse lui-même le mod (grâce à `YW3MOD_DECLARE_API_VERSION()`).


## 4. Tester

- Journal : `Data\mods\yw3_modloader.log` (le chargeur et tous les mods).
- Fenêtre « Mods » (F10) : état du mod, son erreur s'il n'a pas pu se charger, ses réglages, son journal.
- Activer / Désactiver puis « Redémarrer » relance le jeu avec les mods choisis.


## 5. Publier

Un zip du dossier du mod (`<nom>\mod.dll`, `info.json`, et ses dossiers), à décompresser par le
joueur dans `Data\mods\yw3\`. Compile en Release. Rien du jeu dedans.

Historique de l'API : 1 = `log`, `find`, `hook`, `call` ; 2 = événements, interface, réglages ;
3 = verrous des entrées.
