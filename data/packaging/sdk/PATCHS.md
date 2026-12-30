# Modifier les données du jeu sans code

Un mod peut changer les Yo-kai, les attaques, les objets, les boutiques, les combats, les textes et les
images du jeu avec de simples fichiers `.json` et `.png`. Le lanceur (`YW3Mods.exe`) les applique avant
chaque lancement, en partant de la ROM du joueur : le mod ne contient aucun fichier du jeu, et deux mods
peuvent modifier la même table.

```
Data\mods\yw3\mon_mod\
    info.json            auteur, version, description, options réglables
    patches\*.json       les modifications (lues dans l'ordre alphabétique)
    images\*.png         tes images
```


## Le plus simple : l'éditeur

`YokaiWatch3Editor.exe` (zip à part) montre les tables du jeu avec leurs noms et écrit le patch à ta place :

0. En bas à gauche, « Mod : ... » choisit ou crée le mod où tout s'enregistre.
1. Choisis une table à gauche (cherche `yokai`, `boutiques`, le nom d'une carte...), puis une ligne.
2. Change ses champs à droite. Un identifiant se tape en clair (`yokai:Jibanyan#1`, `item:Riz à la prune`) ou se choisit avec « ... ».
   Ctrl+D copie la ligne, Suppr la retire, Ctrl+Z annule.
3. Ctrl+S enregistre dans le mod (un fichier par table dans `patches\`). La table se rouvre avec tes changements, et porte un point ●.
4. F12 sur un identifiant ouvre sa ligne, Maj+F12 montre où il est utilisé, Alt+Gauche revient. La page « Fiche Yo-kai » réunit
   tout ce qui concerne un Yo-kai ; Ctrl+S y enregistre aussi.
5. « Vérifier le mod » montre les erreurs et les conflits, jeu fermé.
6. « Tester en jeu » enregistre et lance le jeu. S'il tourne déjà : F10, puis « Redémarrer ».

Le lanceur fabrique lui-même les `.cfg.bin` et `.pck` modifiés, dans `Data\mods\yw3\~patches\include\`. L'éditeur ne relit que les
patchs qu'il a écrits (`"outil": "atelier"`) : pour en retoucher un à la main, retire cette ligne et change le nom du fichier.

Il demande « .NET 10 Desktop Runtime » (Windows propose de l'installer au premier lancement). La suite explique le
format, pour écrire ou retoucher un patch à la main.


## Changer des valeurs

```json
{
  "table": "yokai",
  "edits": [
    { "row": "CHARA_PARAM_INFO",
      "where": { "id": "yokai:Jibanyan#1" },
      "set": { "force_max": "x1.5 max 999", "attaque": "skill:Poing un-deux" } }
  ]
}
```

- **`table`** : une table du jeu par son nom (`objets`, `yokai`, `yokai_base`, `yokai_combat`, `attaques`,
  `capacites`, `fusions`, `boutiques`, `capsules`, `lots_capsules`, `quetes`...). Sinon **`file`** : un
  chemin dans les archives, avec `"inner"` pour un fichier rangé dans un `.pck`.
  `*` remplace n'importe quels caractères : `"file": "data/res/map/t101*/*.pck", "inner": "*_enc_0*.cfg.bin"`.
- **`row`** : le nom de la ligne. **`where`** : les valeurs que la ligne doit avoir. **`nth`** : la n-ième
  trouvée (0 = la première). Sans `nth`, toutes les lignes trouvées changent.
- **`set`** : colonne → nouvelle valeur. Une colonne se donne par son nom ou par son numéro.

Un fichier peut contenir un seul de ces objets, ou une liste `[ {...}, {...} ]`.

### Valeurs

| Écriture | Sens |
|---|---|
| `500`, `1.5`, `true` | un nombre (`true` = 1) |
| `"item:Riz à la prune"`, `"yokai:..."`, `"base:..."`, `"skill:..."`, `"ability:..."` | l'identifiant de ce qui porte ce nom ; majuscules, accents et ponctuation ne comptent pas ; `#2` prend la deuxième fiche du même nom |
| `"feu"`, `"S"`, `"charmant"` | une valeur nommée, dans les colonnes qui en ont |
| `"+10"`, `"-5"`, `"x1.5"`, `"/2"`, `"x150%"`, `"+20%"` | un calcul sur la valeur du jeu ; ajoute `min 1` et / ou `max 999` pour la borner |
| `"crc:mon_mod_epee"` | un identifiant à toi, calculé à partir du texte |
| `"0x6b85c07a"` | 32 bits tels quels |
| un texte ou `null` | dans une colonne de texte |

`-5` (sans guillemets) écrit moins cinq ; `"-5"` retire cinq.

### Comparaisons (`where`)

`"prix": ">=500"`, `"<10"`, `">0"`, `"!=item:Carotte"`, `"rang": ">=A"`, ou une liste pour « l'un d'eux » :
`"id": ["yokai:Jibanyan#1", "yokai:Komasan#1"]`.

### Ajouter, retirer

- `"copy": true` copie la première ligne trouvée à la fin de sa liste, puis applique `set`. `set` peut
  être une liste : une copie pour chacun. Donne un nouvel identifiant (`"id": "crc:mon_mod_..."`).
  Avec `*` dans `file`, `{file}` est remplacé par le nom du fichier : `"id": "crc:mon_mod_{file}"`.
- `"delete": true` retire les lignes trouvées (`where` ou `nth` obligatoire).


### Ajouter une quête

Une quête secondaire s'ajoute en copiant une quête du jeu :

```json
[
  { "table": "quetes",
    "edits": [ { "row": "QUEST_CONFIG", "where": { "id": "crc:qsa0001" }, "copy": true,
                 "set": { "id": "crc:mon_mod_quete", "titre": "crc:mon_mod_quete_titre" } } ] },
  { "text": "quest_title", "edits": [ { "id": "crc:mon_mod_quete_titre", "text": "Ma première quête" } ] }
]
```

- `type` : 6 pour Nathan, 10 pour Hailey. Une quête d'histoire est refusée.
- `place`, `numero` et le compteur sont donnés tout seuls : inutile de les changer.
- **Nombre de quêtes** : pas de limite pratique au total. Tous mods réunis, 134 au plus peuvent être disponibles ou en cours en même temps
  pour Nathan, et 154 pour Hailey ; les suivantes attendent qu'une place se libère.
- **Journal** : pour l'instant, il a 120 lignes pour Nathan (83 prises par le jeu) et 100 pour Hailey (44 prises). Au-delà, une quête de
  mod marche mais n'y est pas montrée. Une quête pas encore disponible ne prend pas de ligne.
- Elle devient disponible quand sa `condition` est vraie (celle de la quête copiée si tu ne la changes pas). Ensuite, elle n'avance que
  par un script du jeu, par une étape `quete` d'un enchaînement, ou par `api->quest_set`.
- Son avancement va dans l'extension de sauvegarde du mod, jamais dans la partie du jeu.
- **Ses textes** : une quête copiée garde ceux de son modèle tant que tu ne les changes pas tous les trois.
  - Titre : `titre` dans `QUEST_CONFIG`, textes `quest_title`.
  - Objectif : `objectif` dans `QUEST_CONFIG`, textes `quest_navi` (une ligne par étape, colonne 1).
  - Récit de la fiche : `premier_recit` et `recits` de chaque étape (`QUEST_PHASE`) désignent des lignes `QUEST_PURPOSE_DETAIL`, dont
    `texte` va dans les textes `quest`. Le jeu y met 7 lignes au plus, de 35 lettres au plus.
- **Son image** (vignette du journal et photo de la fiche) : pose `images\quetes\mon_mod_quete.png`, au nom de la quête sans `crc:`.
  Format conseillé : 288 x 356, en hauteur. Le cadre blanc est ajouté tout seul. Sans image, c'est un drapeau bleu.
  Tous mods réunis, le journal a la place pour 64 images de plus pour Nathan et 28 pour Hailey ; au-delà, le drapeau sert.

### Ajouter des drapeaux

Un drapeau retient quelque chose dans la partie : une porte ouverte, un nombre de visites. Le jeu ignore ceux qu'il ne connaît pas ;
déclare donc les tiens dans un fichier de `patches\` :

```json
{ "flags": { "bits": ["mon_mod_porte"], "bytes": ["mon_mod_visites"] } }
```

`bits` : 0 ou 1. `bytes` : 0 à 255. Leur identifiant est `"crc:mon_mod_porte"`. Ils marchent ensuite partout où le jeu lit ou change un
drapeau : conditions, scripts, enchaînements et API. Ils vont eux aussi dans l'extension de sauvegarde.

Commence leur nom par celui du mod. Si deux mods déclarent le même drapeau, ou si deux quêtes ajoutées ont le même compteur, l'onglet
« Patchs » des deux mods le dit : ils partageraient la même valeur.

### Remplacer un Yo-kai sur une carte

Il faut changer **deux tables** du `.pck` de la carte, sinon la montre montre encore l'ancien Yo-kai dans
les arbres et les autres cachettes :

```json
[
  { "file": "data/res/map/t101g00/t101g00.pck", "inner": "t101g00_enc_*.cfg.bin",
    "edits": [ { "row": "ENCOUNT_CHARA", "where": { "yokai": "yokai:Cigalopin" }, "set": { "yokai": "yokai:Jibanyan#1" } } ] },
  { "file": "data/res/map/t101g00/t101g00.pck", "inner": "t101g00_watchmap_*.cfg.bin",
    "edits": [ { "row": "WM_YOKAI_APPEAR", "where": { "yokai_base": "base:Cigalopin" }, "set": { "yokai_base": "base:Jibanyan" } } ] }
]
```

**Attention au rang** : le jeu tire d'abord un Yo-kai de la cachette, puis compare son rang à celui de la
montre du joueur. S'il est plus haut, l'aiguille bouge mais la fouille finit sur « Il n'y a rien ici... ».
Mets donc un Yo-kai du même rang que celui qu'il remplace, ou change son `rang` (table `yokai_base`).

La première est le combat (fiche `yokai:`), la deuxième ce que la cachette montre (fiche `base:`). Le même
fichier `watchmap` donne les objets (`WM_ITEM_APPEAR`), les insectes (`WM_INSECT_APPEAR`) et les poissons
(`WM_FISH_APPEAR`) des cachettes, dans la colonne `objet`.


## Textes

```json
[
  { "edits": [ { "of": "item:Sandwich", "name": "Sandwich moddé", "text": "Première ligne\nDeuxième ligne" } ] },
  { "text": "item", "lang": "fr",
    "edits": [
      { "id": "crc:mon_mod_nom", "name": "Riz doré" },
      { "find": "Un texte exact du jeu", "text": "Un autre texte" }
    ] }
]
```

`of` change le nom et la description de ce qu'il désigne. `id` change un texte, ou l'ajoute. `find`
remplace partout dans le fichier. `text` (en haut) : `item`, `chara`, `chara_desc`, `skill`, `skill_desc`,
`chara_ability`, `system`, `quest`..., ou un chemin avec `{lang}` comme
`"data/txt/ev/{lang}/ev25_1220_{lang}.cfg.bin"`. Sans `lang`, toutes les langues de la ROM changent.


## Images

- **L'icône d'un objet** : `{ "icon": "item:Bracelet usé", "png": "images/bracelet.png" }` change la petite
  (32x32) et la grande (64x64). `"icon": [3, 6]` vise une case de la planche, par exemple une case libre
  pour un nouvel objet (`tables.py icones`) ; donne alors `icone_x` et `icone_y` à l'objet.
- **Une partie d'une image** : `{ "image": "data/menu/....xi", "png": "images/x.png", "x": 32, "y": 0, "w": 64, "h": 64 }`,
  avec `"inner": "000.xi"` si elle est dans une archive `.xa`. Le reste de l'image ne change pas.
- **Une image entière** : range le PNG au même chemin que dans le jeu, sans JSON.
  `images\data\menu\item_icon\item_0030.png` remplace `data/menu/item_icon/item_0030.xi` ;
  `images\data\menu\title_d00_a.xa\000.png` remplace `000.xi` dans cette archive.

Un PNG d'une autre taille est redimensionné. L'image du jeu garde sa taille et son format. **Dessine tes
propres images** : ne mets jamais dans un mod une image extraite du jeu, même retouchée.


## Ajouter un Yo-kai

Dans l'éditeur : page « Fiche Yo-kai », **Créer un Yo-kai**. Il part d'un Yo-kai du médallium et en reprend les données (stats,
attaques, butin) : tu changes ensuite ce que tu veux. Pour le modèle, les animations et les images, ce que tu ne choisis pas
prend un **gabarit** (`data\template\yokai`), ou reste celui du Yo-kai de départ si tu préfères. L'éditeur ajoute ses lignes à la fin des tables qui en
ont une par Yo-kai, et calcule ses identifiants comme le jeu, avec le CRC32 de son nom de fichiers :

| Identifiant | Texte, pour le n° 813 |
|---|---|
| apparence (`chara_base`) | `y813000` |
| fiche (`chara_param`) : celui à utiliser dans les combats, cadeaux, scripts | `para_y813000` |
| nom, description | `name_y813000`, `desc_y813000` |
| phrase d'amitié | `join_813000` |

**Ses fichiers** sont rangés dans le mod aux mêmes endroits que ceux du jeu :

| Fichier | Au format du jeu, dans `include\` | En PNG, dans `images\` |
|---|---|---|
| Modèle | `data\character\y813000\y813000_p00.xc` | sa texture : `...\y813000_p00.xc\000.png` |
| Animations, caméras | `data\character\y813000\y813000_p10.xc`, `_p20.xc`, `_p20_29000s_spi.xv`... | |
| Visage | `data\menu\face_icon\y813000.xi` | `data\menu\face_icon\y813000.png` |
| Médaille | `data\menu\medal_icon\y813000.xi` et `medal_icon\fr\` | `data\menu\medal_icon\y813000.png` et `medal_icon\fr\` |
| Portrait | `data\menu\bustup\y813000.xa` | `...\y813000.xa\000.png` |
| Grande médaille | `data\menu\dx_medal\y813000.xr` | `...\y813000.xr\000.png` |

- **Rien n'est obligatoire.** `apparences.txt`, à la racine du mod, dit de qui reprendre ce qui manque : `y813000 = y152000`.
  Rien n'est copié du jeu dans ton mod.
- Les **animations désignent les os du modèle** : celles des gabarits ne vont qu'avec le modèle gabarit. Avec ton propre modèle,
  fournis les siennes, ou donne-lui les os du Yo-kai de départ. Pour repeindre le modèle gabarit, pars de `texture.png`.
- Le modèle et les animations doivent être **au format du jeu** (`.xc`). Un `.fbx` ou un `.obj` est à convertir avant.
- Le portrait et la grande médaille sont des planches découpées : ton PNG doit suivre le découpage du Yo-kai de départ, dont il
  remplace l'image.
- Le **numéro** (813 à 899, 907 à 996) doit être différent de celui des autres mods.
- Il n'apparaît nulle part tout seul : mets-le dans une rencontre ou un combat, ou donne-le avec le menu de débogage (F6).
- Une partie sauvegardée qui contient un Yo-kai ajouté a besoin du mod. S'il disparaît, le lanceur copie d'abord les
  sauvegardes dans `Data\mods\yw3_sauvegardes\`.


## Poser des choses sur une carte

Dans l'éditeur : page « Cartes ». Tout va dans un seul fichier, `placements.json`, à la racine du mod :

```json
{
  "placements": [
    { "type": "personnage", "id": "garde", "carte": "t101g00", "x": 120, "y": 0, "z": -340, "angle": 90,
      "qui": "0x...", "nom": "Le gardien", "dialogue": ["Tu veux passer ?", "Alors bats-moi !"],
      "action": { "genre": "combat", "id": "0x..." }, "une_fois": true, "disparait": true },
    { "type": "zone", "id": "piege", "carte": "t101g00", "x": 200, "y": 0, "z": -300, "rayon": 30, "touche": false,
      "action": { "genre": "message", "texte": "Un frisson te parcourt..." } },
    { "type": "coffre", "id": "tresor", "carte": "t101g00", "x": 90, "y": 0, "z": -310, "objet": "0x...", "nombre": 3 },
    { "type": "deplace", "id": "voisin", "carte": "t101g00", "x": 50, "y": 0, "z": -200, "cible": "npc_101_01" }
  ]
}
```

- `id` : unique dans le mod. Ne le change plus ensuite : c'est lui qui retient ce qui a déjà été fait dans une partie.
- `x`, `y`, `z` : position dans le jeu, `y` est la hauteur. `angle` en degrés : 0 regarde vers le bas de la carte, 90 vers la droite.
- `qui` : identifiant dans `chara_base`. `dialogue` : un texte par bulle, 2 lignes de 45 caractères comme ceux du jeu.
- `action`, `genre` : `rien`, `combat`, `yokai` (`id`, `nombre` = niveau), `objet` (`id`, `nombre`), `argent` (`nombre`),
  `teleportation` (`carte`, et `x` `y` `z` si besoin) ou `message` (`texte`). Celle d'un personnage se fait à la fin de son dialogue.
  Un `texte` s'ajoute à toutes : il s'affiche avec l'action, ou après la victoire pour un `combat`.
- `une_fois` : une seule fois par partie ; un combat ne compte que s'il est gagné. `disparait` : le personnage s'en va ensuite.
- `etapes` remplace `dialogue`, `action` et `une_fois` : voir « Enchaînements ».
- `cible` : le fichier du personnage dans `npc.pck`, ou l'identifiant de position (`"0x..."`) d'un coffre.

Un personnage demande une carte où le jeu en a déjà, et un coffre une carte qui a déjà des coffres : l'onglet « Patchs » le
dit sinon. Une carte retient 39 coffres au plus, ceux du jeu compris. Les zones marchent partout.

**Le repère d'une quête sur la carte** vient de l'étape en cours. Dans `quest_config`, `QUEST_PHASE` donne la première ligne
`QUEST_PURPOSE_POS` et leur nombre (colonnes 1 et 2). Chaque ligne contient la carte, puis le personnage : `"crc:t101g00"`, et pour un
personnage de mod `"crc:<mod>/<id du placement>/personnage"`. Sans ligne, la quête marche mais rien ne la signale. La petite carte montre
20 repères au plus à la fois, et seulement sur un personnage dont le dialogue a une icône de quête.

**L'icône au-dessus d'un personnage** vient du dialogue qui l'attend : 2 pour une quête à prendre, 3 pour une quête en cours. Un
enchaînement la choisit d'après la première étape `proposer`, `terminer` ou `quete` qui suit ce dialogue. `"icone"` dans l'étape
`dialogue` la fixe à la main (0 : aucune). Pendant l'enchaînement, le personnage montre celle de sa prochaine réplique. Dans les tables du jeu, c'est la colonne 1 de `TALK_CONFIG`.

**Beaucoup de personnages ?** Le jeu en traite 272 par carte, 136 présents en même temps, et affiche les 32 plus proches. Une carte de
ville en a déjà 100 à 130 présents : au-delà d'une dizaine de plus, certains risquent de manquer. Fais alors de la place en retirant des
passants, avec leur identifiant : `{ "file": "data/res/map/t101g00/t101g00_npc_set_0*.cfg.bin", "edits": [ { "row": "NPC_PRESET",
"where": { "0": ["0x..."] }, "set": { "2": 0 } } ] }`.


### Enchaînements

Un personnage ou une zone peut avoir une suite d'étapes. Dans l'éditeur : page « Enchaînements ».

```json
{ "type": "personnage", "id": "gardien", "carte": "t101g00", "x": 120, "y": 0, "z": -340, "qui": "0x...",
  "apres": ["Merci encore !"], "disparait": false,
  "etapes": [
    { "nom": "e1", "genre": "dialogue", "pages": ["On se bat ?"],
      "choix": [ { "texte": "Oui", "suite": "e2" }, { "texte": "Non" } ] },
    { "nom": "e2", "genre": "combat", "id": "0x...", "gagne": "e3" },
    { "nom": "e3", "genre": "objet", "id": "0x...", "nombre": 2, "suite": "e4" },
    { "nom": "e4", "genre": "fin" }
  ] }
```

La première étape est le départ. Une sortie donne le `nom` de l'étape suivante ; absente ou vide, l'enchaînement s'arrête.

| `genre` | Champs | Sorties |
|---|---|---|
| `dialogue` | `pages`, et `choix` (2 à 5 réponses, chacune avec `texte` et `suite`) | `suite` sans choix |
| `combat` | `id` | `gagne`, `perdu` (défaite ou fuite) |
| `scene` | `scene` : une scène du jeu, comme `"ev10_2200"` | `suite` |
| `si` | `test` : `objet`, `argent`, `drapeau`, `yokai` ou `quete` ; `id` ; `nombre` au moins (quête : son étape) | `oui`, `non` |
| `objet`, `argent` | `id` (objet), `nombre` : négatif pour en reprendre | `suite` |
| `yokai` | `id`, `nombre` = niveau | `suite` |
| `teleportation` | `carte`, et `x` `y` `z` `angle` si besoin | `suite` |
| `message` | `texte` | `suite` |
| `drapeau` | `id`, `nombre` : 1 allumé, 0 éteint | `suite` |
| `proposer` | `id` : le menu du jeu, Accepter ou Refuser, puis l'annonce ; la quête passe à 2 | `accepte`, `refuse` |
| `terminer` | `id` : l'annonce de fin, l'expérience et la récompense ; la quête passe à 255 | `suite` |
| `quete` | `id`, `nombre` : l'étape où elle passe, sans rien montrer. 1 disponible, 2 acceptée, puis celles de la quête, 255 finie | `suite` |
| `fin` | rien : terminé pour cette partie | `suite` |

- `apres` : ce que dit le personnage une fois arrivé à `fin`. Sans lui, il redit son premier dialogue. `disparait` attend aussi `fin`.
- Une zone qui a un dialogue doit avoir `qui` : celui qui parle, même absent de la carte.
- Un personnage commence par un `dialogue`, ou par des `si` qui y mènent. Un dialogue ne marche que sur la carte de départ.
- Ne change plus le `nom` d'une étape à choix sans raison : le numéro de ses réponses en vient.


## Conditions (CExpression)

Beaucoup de colonnes `Cond` contiennent un texte comme `AAAAAAwFMgAAAAUyAAAABXg=` : une petite formule que le jeu
calcule (quête, heure, objet possédé...). Dans l'éditeur, page « CExpression » ou menu Outils > CExpression de l'éditeur :

```
GetWatchRank() >= 3 && IsHaveItem("item:Riz à la prune") == 1
```

- `==` `!=` `<` `<=` `>` `>=` `&&` `||` `+` `-` `*` `/` `%`, parenthèses, `a ? b : c`. `!x` est écrit `x == 0`.
- `5` est un entier, `1.5` un nombre à virgule, `0x1234ABCD` un identifiant, comme `"item:..."` ou `"crc:mon_texte"`.


## Options réglables

Dans `info.json` :

```json
"Options": [
  { "Key": "bonus", "Label": "Stats (%)", "Type": "int", "Min": 50, "Max": 300, "Step": 10, "Default": 150 },
  { "Key": "attaques", "Label": "Changer ses attaques", "Type": "bool", "Default": true },
  { "Key": "prix", "Label": "Prix", "Type": "choice", "Choices": ["Normal", "Moitié prix"], "Default": "Normal" }
]
```

Le joueur les règle dans la fenêtre « Mods » (F10), onglet « Réglages », puis clique sur « Redémarrer ».

- `$bonus` dans une valeur est remplacé par l'option : `"x$bonus%"`, `"+$bonus max 99"`, ou `"$bonus"` seul.
- `"if"` sur un patch ou une modif : `"attaques"`, `"!attaques"`, `"bonus>=200"`, `"prix=Moitié prix"`, ou une
  liste de conditions qui doivent toutes être vraies.


## Trouver les noms : `outils/tables.py`

Avec Python 3, sur ta ROM (celle que le jeu utilise, ou `--rom`) :

```
python outils/tables.py tables                                   les noms de tables
python outils/tables.py colonnes ITEM_CONSUME                    les colonnes d'une ligne
python outils/tables.py chercher jibanyan                        tout ce qui porte ce nom
python outils/tables.py fiche "yokai:Jibanyan#1"                 toutes ses valeurs
python outils/tables.py lignes boutiques SHOP_CONFIG_INFO --ou objet=item:Carotte
python outils/tables.py utilise "yokai:Jibanyan#1"               où il apparaît
python outils/tables.py icones                                   cases d'icônes libres
```

`outils/colonnes.txt` donne toutes les colonnes nommées. Un `?` après un nom : rôle probable, déduit des
valeurs du jeu, pas encore vérifié en jouant.


## Plusieurs mods à la fois

Les mods s'appliquent dans l'ordre alphabétique, puis leurs fichiers aussi. Ils se fusionnent : deux mods peuvent
changer la même table, le même `.pck` ou le même objet. Les deux comptent si :

- ils changent des lignes ou des colonnes différentes, ou donnent la même valeur ;
- le second fait un calcul (`"x2"`, `"+10"`) : il part de la valeur laissée par le premier.

C'est un **conflit** si le second pose une valeur fixe sur celle du premier, retire une ligne qu'il a changée,
dessine sur la même zone d'une image, ou remplace le même fichier entier (`include\`, `romfs\`...). Le dernier
gagne, et l'onglet « Patchs » des deux mods dit ce qui a été effacé. Préfère donc un calcul à une valeur fixe
quand c'est possible.


## Tester

- `YW3Mods.exe --patchs` applique les patchs et montre le résultat, sans lancer le jeu.
- Fenêtre « Mods », onglet « Patchs » : ce qui a été changé, et chaque erreur avec le fichier et le
  numéro de la modif. Un mod dont un patch a échoué est marqué (!).

Bon à savoir :

- Une quête ou un drapeau ajouté ne touche pas à la partie : si le mod est retiré, elle se charge normalement, et
  l'avancement revient avec le mod.
- Un objet ou un Yo-kai ajouté disparaît du jeu si le mod est retiré ou désactivé, et une partie qui
  en contient peut mal se charger. Le lanceur s'en aperçoit : il copie les sauvegardes dans
  `Data\mods\yw3_sauvegardes\<date>\` avant de lancer le jeu, et prévient le joueur sur l'écran titre.
- Les stats changées d'un Yo-kai valent pour toutes les parties, celles des adversaires aussi.
- Les patchs partent de la version Infinite Inferno d'un fichier quand elle est installée, ou du fichier
  `include\` d'un mod qui le remplace déjà.
