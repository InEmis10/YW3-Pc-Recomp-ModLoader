# Kit de développement des mods de Yo-kai Watch 3 PC

Pour écrire des mods pour **YW3ModLoader**, le chargeur de mods de la version PC recompilée de
Yo-kai Watch 3. Le chargeur est fourni dans `chargeur\` ; les joueurs, eux, l'installent à part
(zip `YW3ModLoader-<version>.zip`, le même contenu).

```
chargeur/           le chargeur compilé (même version que l'API) : lance chargeur\installer.ps1
include/            l'API : #include "yw3mod.h"
mods/debug_menu/    le menu de débogage livré avec le chargeur (F6), avec son code : il se sert de presque toute l'API
outils/             tables.py : cherche dans les données du jeu ; colonnes.txt : noms des colonnes
CMakeLists.txt      compile chaque dossier de mods/ en mod.dll, et « deploy » les copie dans le jeu
SDK.md              ce fichier (mods de code)
PATCHS.md           mods sans code : données, textes et images du jeu
EDITEUR.md          YokaiWatch3Editor, page par page (l'éditeur se télécharge à part : zip YokaiWatch3Editor-<version>.zip)
CHARGEUR.md         comment le chargeur marche, toute l'API par thème, ce qu'on sait du jeu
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

Nouveau mod : crée `mods/mon_mod/mod.c` (pars du code de la partie 3) et `mods/mon_mod/info.json`, puis
recharge le projet CMake. `mods/debug_menu` montre l'usage de chaque partie de l'API.
Le nom du dossier est l'identifiant du mod.


## 2. Un mod

```
Data\mods\yw3\<nom>\
    mod.dll        le code (facultatif)
    info.json      { "Author", "Version", "Description", "Dependencies": [...], "LoadAfter": [...], "Options": [...] }
    gui\           tes images PNG (api->gui->from_mod("gui/fond.png"))
    romfs\         fichiers entiers du RomFS, même chemin que dans la ROM
    include\       fichiers à l'intérieur des archives .fa, ex. include\data\res\item\item_config_0.03.46.cfg.bin
                   Un fichier absent du jeu est ajouté (nouveau modèle, nouvelle icône...)
    apparences.txt Yo-kai ajoutés et ceux dont ils reprennent les fichiers : PATCHS.md
    loose\         fichier sans chemin : associé au seul chemin d'archive qui finit pareil
    textures\      textures HD (<hash>.png)
    patches\       modifs ciblées des tables et des textes (*.json), appliquées par le lanceur : PATCHS.md
    images\        PNG qui remplacent des images du jeu : PATCHS.md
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
- Adresses nommées : `yw3_addrs.h` (conditions de script, noms du jeu) et `yw3_addrs_user.h`
  (fonctions identifiées : argent, objets, drapeaux d'histoire, équipe, chapitre, heure, météo,
  carte en cours ; arguments et statut décrits pour chacune). Ajoute les tiennes dans ce dernier.
- `api->call` demande une pile ARM valide et le thread du jeu : appelle les fonctions du jeu depuis
  un **détour** (en copiant son `ctx`), jamais depuis le rappel `YW3_EVENT_FRAME`. Plus simple
  depuis la version 5 : `api->game_call` (voir « Thread du jeu »).
- Un détour qui plante est coupé (la fonction d'origine reprend la main) et le mod est signalé
  « planté » dans la fenêtre « Mods » ; le jeu continue. Idem pour un rappel d'événement.
- Les adresses valent pour **l'édition européenne française** du jeu.
- Utilise `api->mem`, pas `rd32` / `recomp_mem` de `recomp.h` (réservés au code du jeu).

### Événements

`api->on(événement, rappel, user)` ; rappel : `void f(void *user)`.

| Événement | Quand |
|---|---|
| `YW3_EVENT_FRAME` | à chaque image, dans le thread de rendu : le seul moment où l'interface dessine |
| `YW3_EVENT_TITLE_ENTER` / `YW3_EVENT_TITLE_LEAVE` | arrivée sur l'écran titre / départ |
| `YW3_EVENT_SETTINGS_CHANGED` | le joueur a changé un réglage de ce mod |
| `YW3_EVENT_MAP_CHANGED` | le joueur arrive sur une autre carte (une fois la carte chargée) ; `event_value` = la carte |
| `YW3_EVENT_GAME_TICK` | une fois par image du jeu, **dans le thread du jeu** (version 5) |
| `YW3_EVENT_SAVE_LOADED` | une partie vient d'être lue (choix de la sauvegarde) ; `event_value` = son numéro (version 5) |
| `YW3_EVENT_SAVE_WRITTEN` | le jeu a fini d'écrire une partie ; `event_value` = son numéro (version 5) |
| `YW3_EVENT_FIGHTER_JOIN` | un combattant arrive dans le combat ; `event_value` = son numéro (version 11) |
| `YW3_EVENT_FIGHTER_KO` | un combattant tombe K.-O. ; `event_value` = son numéro (version 11) |

`api->event_value()` : la valeur attachée à l'événement en cours (0 s'il n'y en a pas).

Cartes (version 4) : `api->map_id()` donne la carte en cours, `api->map_previous()` la précédente,
`api->map_name(id)` son nom (« t101g00 »). Un identifiant de carte est le CRC32 de ce nom, comme dans
les données du jeu (`warp_config`, `map_config`) ; 0 = aucune carte.
Pour chercher une fonction du jeu par l'observation : détourne une liste de fonctions candidates, garde leurs
arguments, et retrouve celles qui ont reçu la valeur attendue. Le changement de carte a été trouvé ainsi (adresses
`YW3_WARP_*` dans `yw3_addrs_user.h` ; le mod d'enquête est dans la version V0.0.3 du projet, `data/research/cherche_warp`).
`mods/debug_menu` (F6) s'en sert dans son onglet « Téléportation » : un point du voyage rapide ou n'importe quelle carte.

Cartes par nom : `yw3_maps.h` (inclus par `yw3mod.h`, généré par `data/scripts/gen_maps.py` depuis la ROM)
donne `YW3_MAP_T101G00` (CRC32 de l'identifiant) et `YW3_MAP_FR_LES_HAUTS_DE_GRANVAL` (même valeur),
à comparer avec `api->map_id()`. Les noms anglais n'apparaissent que si on génère avec une ROM qui
contient `yw_lg_en.fa` : `python data/scripts/gen_maps.py rom_fr.3ds rom_en.3ds`.

Version 10 : combats, équipe, déclencheurs.

- **Combats** : `YW3_EVENT_BATTLE_START` et `YW3_EVENT_BATTLE_END` (thread du jeu). `api->event_value()`
  donne l'empreinte du combat demandé par le jeu (scripts, `battle_start`, Yo-kai visibles sur la
  carte...). La fin part au retour sur la carte. `api->battle_current(&etat)` marche partout ; après la
  fin, `etat.result` vaut `YW3_BATTLE_WON` (victoire annoncée par le jeu), `YW3_BATTLE_LOST`
  (défaite annoncée) ou `YW3_BATTLE_NOT_WON` (ni l'une ni l'autre : fuite).
- **Équipe** : `api->party_get(place, &membre)` (places 0 à 5) donne le Yo-kai (`YW3_YOKAI_FR_...`),
  son niveau et son expérience ; `party_set_level` (comme les scripts, stats mises à jour) et
  `party_set_exp`. Thread du jeu seulement, partie chargée.
- **Déclencheurs** : zone ronde invisible sur une carte, avec un rappel à l'entrée, à la sortie, et
  quand le joueur appuie sur une touche dans la zone (Entrée, ou A / Sud à la manette).

```c
static void zone(int id, int kind, void *user) {
    if (kind == YW3_TRIGGER_TALK) api->yokai_give(YW3_YOKAI_FR_JIBANYAN, 5);
}
Yw3Trigger t = {0};
t.map = api->crc32("t101g00");
t.x = -120; t.y = 0; t.z = 340; t.radius = 30;
t.key = YW3_KEY_RETURN;
t.fn = zone;
api->trigger_add(&t);   /* copié : t peut être local */
```

Version 11 : combattants. Numéros 0 à 5 = côté du joueur, 6 à 11 = adversaires (`YW3_FIGHTER_ENEMY` = 6).
Combats normaux seulement.

- **Lire** : `api->fighter_get(numero, &f)` donne le Yo-kai, son niveau, ses PV, ses stats, sa jauge d'âme, ses
  attaques et ses effets. Renvoie 0 hors combat ou si la place est vide. Marche partout.
  `api->fighter_stat` donne une stat avec les bonus du moment (thread du jeu).
- **Modifier** : `fighter_set` (`YW3_FIGHTER_HP`, `YW3_FIGHTER_ATTACK`, `YW3_FIGHTER_SOUL`...), `fighter_ko`,
  `fighter_revive`, `fighter_command` (lui fait lancer une attaque).
- **Effets** : `fighter_effect(numero, YW3_EFFECT_POISON, force, duree)`, `fighter_effect_remove`,
  `fighter_effect_get`. La durée se compte en actions du combat, pas en secondes ; 0 = sans fin.
- **Attaques** : `fighter_attack_get` / `fighter_attack_set` changent la puissance, l'élément, le nombre de coups et
  le coût d'une attaque, pour ce combattant et ce combat.
- **Boss** : `f.parts` parties, à désigner par `YW3_FIGHTER_PART(numero, partie)` dans toutes les fonctions ;
  `f.phase` sur `f.phases`, `fighter_set(numero, YW3_FIGHTER_PHASE, 2)`, événement `YW3_EVENT_BOSS_PHASE`.
- **Réagir** : `api->on_action` à chaque attaque (`a->cancel = 1` la bloque, `a->target` change la cible), `api->on_hit` à chaque cible touchée,
  avant que les dégâts s'appliquent (`h->damage` et `h->heal` modifiables ; `h->effects = 0` enlève
  les effets ; `h->result` : critique, garde, raté, faiblesse...).

```c
/* les adversaires ont deux fois plus de PV */
static void arrivee(void *user) {
    Yw3Fighter f;
    const int n = (int)api->event_value();
    if (n >= YW3_FIGHTER_ENEMY && api->fighter_get(n, &f)) {
        api->fighter_set(n, YW3_FIGHTER_HP_MAX, f.hp_max * 2);
        api->fighter_set(n, YW3_FIGHTER_HP, f.hp_max * 2);
    }
}
/* les coups de l'équipe font 50 % de dégâts en plus */
static void coup(Yw3Hit *h, void *user) {
    if (h->attacker >= 0 && h->attacker < YW3_FIGHTER_ENEMY) h->damage = h->damage * 3 / 2;
}
api->on(YW3_EVENT_FIGHTER_JOIN, arrivee, NULL);
api->on_hit(coup, NULL);
```

- **Modifs ciblées de données** : les fichiers `patches\*.json` et `images\` d'un mod changent les tables, les
  textes et les images du jeu sans remplacer de fichier entier et sans code. Tout est dans `PATCHS.md`.
  Deux mods peuvent changer la même table : le lanceur fusionne, et signale les conflits dans l'onglet « Patchs ».
  Le résultat est écrit dans `Data\mods\yw3\~patches\` (dossier refait à chaque lancement, à ne pas modifier).

  **Infinite Inferno** : le lanceur Clockwork l'installe en copiant `yw_a.fa` et `yw_lg_<langue>.fa`
  entiers dans `Data\mods\<programme>\romfs\`, et le jeu applique ces copies **après** les mods, ce
  qui efface les fichiers `include\`. Le chargeur les remet au moment où le jeu les lit. Pour un fichier
  de taille différente (script `.xq` modifié, patch qui ajoute un texte), il corrige aussi sa taille
  dans la table des fichiers que le jeu garde en mémoire. Les lignes `donnees :` du journal disent ce
  qui a été remis. Les patchs partent de la version Infinite Inferno du fichier.

- **Scripts d'événements (`.xq`)** : un mod peut remplacer un script du jeu par sa version modifiée,
  dans `include\seq\...\<nom>.xq`. Le plus simple est la page « Scripts du jeu » de l'éditeur (`EDITEUR.md`), qui utilise les mêmes
  dossiers. L'outil `data\scripts\xq_mod.py` (avec XtractQuery) fait l'aller-retour :

```
python data\scripts\xq_mod.py chercher ev77_19                       chemins des scripts
python data\scripts\xq_mod.py extraire MON_MOD seq/event/ev77_1920.xq  -> mods\MON_MOD\scripts\...\*.txt
(modifier le .txt)
python data\scripts\xq_mod.py compiler MON_MOD                        -> mods\MON_MOD\include\seq\...\*.xq
```

  Les noms des commandes du texte (`yw3.seq...`) sont celles de la version 9 (`yw3_script.h`). Le
  script remplacé est celui de la ROM entière : deux mods qui changent le même script, c'est le
  dernier (ordre alphabétique) qui gagne.

Version 9 : commandes des scripts du jeu. Les événements du jeu (scripts `.xq`) appellent environ
1600 commandes natives : `api->script_call(YW3_CMD_GET_PARTY_NUM, "")` (thread du jeu, renvoie le
résultat) et `api->script_run(YW3_CMD_SET_GLOBAL_BIT_FLAG, "hi", 0x0928eb7au, 1)` (de partout,
journalisé) les appellent avec leurs arguments décrits par une lettre chacun : `i` entier, `u`/`h`
entier non signé ou empreinte, `f` flottant, `s` chaîne. Numéros et noms dans `yw3_script.h`
(`data/scripts/gen_script.py`, noms de l'outil XtractQuery). Pour lire ce que font les scripts du jeu :
`python data/scripts/dump_scripts.py` extrait et décompile les ~4700 scripts de ta ROM dans
`data/scripts/xq_cache` (jamais dans un mod). Raccourcis : `api->yokai_give(YW3_YOKAI_FR_JIBANYAN, 10)`
donne un Yo-kai au niveau voulu ; `api->battle_start(combat, carte)` lance un combat de la ROM
(`yw3_battles.h` : `YW3_BATTLE_...`, et avec `#define YW3_BATTLES_TABLE` la table
`yw3_battle_table[]` des 3721 combats avec leur carte et leurs ennemis), en téléportant d'abord sur
sa carte si besoin. `yw3_spawns.h` (`data/scripts/gen_spawns.py`, depuis les scripts décompilés) donne
avec `#define YW3_SPAWNS_TABLE` les points d'arrivée des événements, pour `api->warp_to`.
`data/scripts/gen_flags.py --scripts data/scripts/xq_cache` ajoute aux drapeaux ceux des scripts, avec leur nom
quand il est retrouvé (`YW3_FLAG_EV50_4820`, `YW3_FLAG_WARP_T103G00`).

Version 8 : données de la partie. `api->player_pos(xyz)` (position du joueur), `api->flag_get` /
`flag_set` / `flag_byte_get` / `flag_byte_set` (drapeaux d'histoire globaux), `api->money_get` /
`money_add`, `api->item_count` / `item_give` / `item_remove`, `api->party_count` / `party_has`.
Les lectures ne marchent que dans le thread du jeu (minuteur, tick, `run_on_game`) ; les écritures
marchent de partout et laissent une ligne dans le journal. Objets et Yo-kai par nom : `yw3_items.h`
(`YW3_ITEM_FR_RIZ_A_LA_PRUNE`) et `yw3_yokai.h` (`YW3_YOKAI_FR_JIBANYAN`), inclus par `yw3mod.h`,
générés par `data/scripts/gen_ids.py` depuis la ROM. Drapeaux : `yw3_flags.h` (`data/scripts/gen_flags.py`, depuis le
code du jeu) donne `YW3_FLAG_ID_<HEX>` pour chaque drapeau que le code utilise, et un nom
(`YW3_FLAG_ARGENT_MAX_999999`) pour ceux dont on connaît le rôle ; `#define YW3_FLAGS_TABLE` avant
`#include "yw3mod.h"` ajoute la table `yw3_flag_table[]`. Interface : `gui->button_width(texte)` donne
la largeur d'un bouton qui affiche tout son texte, `gui->text_scaled` dessine un texte réduit ou agrandi. Exemple complet : `mods/debug_menu` (F6), qui copie
les valeurs du jeu quatre fois par seconde avec `api->every` pour les afficher.

Version 7 : `api->warp(YW3_MAP_FR_CENTRE_VILLE_DE_GRANVAL)` téléporte au point du voyage rapide de
la carte (ou à son entrée s'il n'y en a pas) ; `api->warp_to(carte, x, y, z, angle)` à une position
précise. Utilisables de partout (la demande part au prochain tick du jeu si besoin). L'arrivée se
voit avec `YW3_EVENT_MAP_CHANGED`. Quelques cartes de la ROM n'existent pas pour le jeu (ex.
`t109d01`) : la demande est alors refusée.

Version 6 : `api->game_scratch(taille)` réserve une zone mise à zéro dans la mémoire du jeu (sous sa
pile), pour passer une structure ou une chaîne à `game_call`. Seulement dans le thread du jeu, et
valable jusqu'à la fin du rappel en cours.

ROM (version 4) : `api->rom_list("data/character/", fn, user)` appelle `fn(chemin, user)` pour chaque
fichier de la ROM du joueur dont le chemin commence ainsi. Utile pour connaître le contenu du jeu
(modèles, cartes) ; ne copie jamais ces fichiers dans un mod.

### Thread du jeu (version 5)

Les fonctions du jeu ne s'appellent que dans le thread du jeu. On y est dans : les rappels
`GAME_TICK`, `SAVE_LOADED`, `SAVE_WRITTEN`, les détours, `run_on_game` et les minuteurs.

```c
/* minuteur : toutes les 2 s, dans le thread du jeu */
static void lire(void *user) { argent = api->game_call(YW3_PLAYER_GET_MONEY, 0, 0, 0, 0); }
api->every(2000, lire, NULL);

/* depuis l'interface (thread de rendu) : on demande, ça s'exécute au tick suivant */
static void donner(void *user) { api->game_call(YW3_PLAYER_ADD_MONEY, 0, 100, 0, 0); }
if (g->button("plus", r, "+100", 0)) api->run_on_game(donner, NULL);
```

| Fonction | Rôle |
|---|---|
| `game_call(addr, a0, a1, a2, a3)` | appelle une fonction du jeu (r0..r3), renvoie r0 ; 0 hors du thread du jeu |
| `on_game_thread()` | 1 si `game_call` marche ici |
| `run_on_game(fn, user)` | `fn(user)` au prochain tick, dans le thread du jeu ; appelable de partout |
| `after(ms, fn, user)` / `every(ms, fn, user)` | minuteur unique / répété ; renvoie un numéro |
| `cancel(numéro)` | arrête un minuteur du mod |

Hors partie (écran titre), les données du joueur n'existent pas : teste `api->map_id()` avant
d'appeler une fonction qui en dépend.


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
- **F10** (réglable : `touche_mods` dans `Data\mods\yw3_modloader.ini`) et **R3** sont pris par la
  fenêtre « Mods » du chargeur ; cette touche est aussi cachée au jeu.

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
- `api->notify(texte, ms)` : petit message en bas à droite de l'écran, avec le nom du mod (ms = 0 : 3 s).
- `api->mod_id()` : le nom du mod ; `api->mod_dir()` : son dossier (chemin complet, UTF-8).
- Mémoire sans risque : `api->mem_read(addr, &v, taille)` / `api->mem_write(...)` vérifient
  l'adresse (0 si elle n'est pas valable, au lieu d'un plantage) ; raccourcis `yw3_read32(api, addr)`,
  `yw3_write32(api, addr, v)`, et leurs versions 16 et 8 bits.
- Données gardées d'un lancement à l'autre : `api->store_set("cle", "valeur")`,
  `api->store_get("cle", tampon, taille)` (renvoie la longueur, -1 si absente), dans `data.json`.
- Données de la partie en cours : `api->save_set("cle", "valeur")` et `api->save_get(...)`, pareil, mais propres à chaque partie.
  Prêtes à `YW3_EVENT_SAVE_LOADED`, écrites quand le joueur sauvegarde, vides dans une nouvelle partie.
- Quêtes : `api->quest_get(api->crc32("qsa0001"))` donne l'étape (0 inconnue, 1 disponible, 2 acceptée, 255 finie ; thread du jeu),
  `api->quest_set(quete, etape)` la change, sans fenêtre ni récompense.
- Entre mods : `api->share("nom", pointeur)` publie, `api->shared("nom")` récupère. Mets le mod qui
  publie dans `Dependencies` des autres.
- ROM : `api->rom_read("data/...", &taille)` lit un fichier de la ROM du joueur en mémoire
  (à libérer avec `api->free_mem`) ; pour lire le contenu du jeu, jamais pour le copier dans un mod.
- `api->crc32("t101g00")` : identifiant d'une carte ou d'un modèle, comme dans les données du jeu.
- `api->version` : version de l'API du chargeur. Inutile de la tester : un chargeur trop ancien
  refuse lui-même le mod (grâce à `YW3MOD_DECLARE_API_VERSION()`).


## 4. Tester

- Journal : `Data\mods\yw3_modloader.log` (le chargeur et tous les mods).
- Fenêtre « Mods » (F10) : état du mod, son erreur s'il n'a pas pu se charger, ses réglages, ses patchs, son journal.
- `YW3Mods.exe --patchs` : applique les patchs des mods et montre le résultat, sans lancer le jeu.
- Activer / Désactiver puis « Redémarrer » relance le jeu avec les mods choisis.


## 5. Publier

Un zip du dossier du mod (`<nom>\mod.dll`, `info.json`, et ses dossiers), à décompresser par le
joueur dans `Data\mods\yw3\`. Compile en Release. Rien du jeu dedans.

Historique de l'API : 1 = `log`, `find`, `hook`, `call` ; 2 = événements, interface, réglages ;
3 = verrous des entrées.
