# YW3ModLoader : documentation complète

Comment le chargeur marche, tout ce que son API permet, et ce qu'on a appris du jeu en le faisant. API version 11.

| Tu veux... | Lis |
|---|---|
| faire un mod sans code, à la souris | `EDITEUR.md` |
| écrire un patch de données à la main | `PATCHS.md` |
| écrire ton premier mod de code, pas à pas | `SDK.md` |
| comprendre le chargeur, chercher une fonction, comprendre le jeu | ce fichier |

**Première partie, le chargeur** : [1. Vue d'ensemble](#1-vue-densemble) ; [2. Le lancement](#2-le-lancement) ; [3. Le chargement des mods](#3-le-chargement-des-mods) ;
[4. Les mods de données](#4-les-mods-de-données) ; [5. Personnages et enchaînements](#5-personnages-zones-et-enchaînements) ; [6. Quand ça casse](#6-ce-qui-protège-le-jeu-et-le-joueur)

**Deuxième partie, l'API** : [7. Les règles](#7-les-règles-à-connaître) ; [8. Toutes les fonctions](#8-toutes-les-fonctions) ; [9. Événements](#9-les-événements) ;
[10. Constantes](#10-les-constantes-générées)

**Troisième partie, le jeu** : [11. Ce qu'on a découvert](#11-ce-quon-a-découvert) ; [12. Ce qui manque](#12-ce-qui-manque-encore) ; [13. Les fichiers](#13-tous-les-fichiers)


# Première partie : le chargeur

## 1. Vue d'ensemble

Yo-kai Watch 3 PC est le jeu 3DS **recompilé** : chaque fonction de l'original, écrite pour le processeur ARM de la console, est devenue
une fonction x64 dans `Data\modules\yw3_eur_fr.dll`. `Engine.exe` fait tourner le tout et joue le rôle de la console.

Deux conséquences, à la base de tout le reste :

- chaque fonction garde son **adresse ARM** d'origine : on peut la retrouver, l'appeler ou la détourner par ce numéro ;
- la mémoire de la 3DS est un simple bloc de mémoire du PC, où les données sont aux mêmes adresses que sur la console.

| Morceau | Rôle |
|---|---|
| `YW3Mods.exe`, le **lanceur** | prépare les données des mods, démarre le jeu et y place le chargeur |
| `yw3_modloader.dll`, le **chargeur** | dans le jeu : charge les mods de code, leur donne l'API, affiche la fenêtre « Mods » |
| `YokaiWatch3Editor.exe`, l'**éditeur** | à part : fabrique des mods sans code |

La ROM du joueur n'est jamais modifiée, et rien du jeu n'est copié dans un mod.

## 2. Le lancement

1. Le lanceur vide le journal et cherche la ROM (`Data\LastGame.txt`, ou celle donnée en argument).
2. Il choisit les graphismes, comme le lanceur d'origine : packs HD si `Assets` en contient, sinon ceux d'origine.
3. Il **applique les patchs** de tous les mods activés et écrit le résultat dans `Data\mods\yw3\~patches\`.
4. Il crée `Engine.exe --play <rom>` **en pause**, y fait charger `yw3_modloader.dll`, puis le laisse partir.
5. Le chargeur remplace une fonction dans la table d'imports d'`Engine.exe` : quand le moteur demande au module du jeu son point d'entrée, il
   passe par nous. On obtient la mémoire 3DS et la table de toutes les fonctions du jeu.
6. Le chargeur prépare l'API, charge les mods, puis rend la main. Le jeu démarre alors seulement.

« Redémarrer », dans la fenêtre « Mods », ferme le jeu avec un code spécial. Le lanceur le reconnaît et recommence à l'étape 3 : un mod
activé, désactivé ou réglé est donc pris en compte.

`YW3Mods.exe --patchs` s'arrête après l'étape 3 et montre le compte rendu, sans lancer le jeu.

## 3. Le chargement des mods

Un mod est un dossier dans `Data\mods\yw3\`. Son nom est son identifiant. Tout y est facultatif (liste complète : partie 13).

**L'état d'un mod**, visible dans la fenêtre « Mods » (F10, ou R3 à la manette) :

| État | Sens |
|---|---|
| chargé | son `mod.dll` tourne |
| données | pas de code : le jeu et le lanceur s'en occupent |
| désactivé | un fichier vide `disabled` est dans son dossier |
| en erreur | dépendance absente, API trop récente, refus, ou plantage : la raison est affichée |

**L'ordre des mods de code** suit `info.json` :

- un mod passe après ses `Dependencies`. S'il en manque une, il n'est pas chargé, et ceux qui dépendent de lui non plus ;
- il passe après les mods de `LoadAfter` qui sont présents ;
- à égalité, ordre alphabétique. Des dépendances qui tournent en rond mettent ces mods en erreur.

**L'ordre des données** est toujours l'ordre alphabétique : le dernier gagne.

**Pour chaque `mod.dll`**, le chargeur vérifie la version d'API demandée, puis appelle `Yw3ModInit`. Si le mod refuse (0) ou plante, tout ce
qu'il avait posé est retiré : détours, rappels, minuteurs, déclencheurs.

**Qui appelle ?** Les fonctions de l'API sont les mêmes pour tous. Le chargeur reconnaît le mod à l'adresse du code qui appelle : le journal,
les réglages et les minuteurs de chacun restent séparés sans rien à préciser.

**Plusieurs mods sur la même fonction.** Les détours s'enchaînent : le dernier chargé passe en premier, et chacun appelle l'original pour laisser
passer les autres.

```
jeu -> fonction -> mod B -> mod A -> fonction d'origine
```

## 4. Les mods de données

| Dossier | Ce qu'il fait |
|---|---|
| `patches\*.json` | change des cases précises des tables et des textes |
| `images\` | remplace une image, ou une partie |
| `placements.json` | pose des personnages, zones, coffres et enchaînements |
| `include\` | remplace ou ajoute un fichier des archives du jeu |
| `romfs\`, `loose\`, `textures\` | fichier entier ; fichier sans chemin ; textures HD |
| `apparences.txt` | un Yo-kai ajouté reprend les fichiers d'un autre |

**La fusion.** Les patchs s'appliquent l'un après l'autre à la même table. Deux mods qui touchent des lignes ou des colonnes différentes comptent
tous les deux. Une valeur fixe posée sur celle d'un autre mod est un **conflit** : le dernier gagne, et les deux sont prévenus.

**Les fichiers `include\`.** Le jeu sait les remplacer lui-même, avec deux manques que le chargeur comble :

- *Infinite Inferno* s'installe comme des copies entières des archives, appliquées après les mods, ce qui effaçait leurs fichiers. Le chargeur surveille
  les lectures du jeu et rend les octets du mod au bon endroit. Si la taille change, il corrige aussi la table des fichiers en mémoire.
- *Un fichier absent du jeu* : le jeu ne sait pas en ajouter. Le chargeur détourne sa recherche de fichier et lui donne une entrée inventée,
  dont il fournit le contenu à la lecture.

**BaseMods et les extensions de sauvegarde.** « BaseMods » est la base commune à tous les mods : elle fait partie du chargeur, se voit dans la
fenêtre « Mods » et ne se désactive pas. Les quêtes et les drapeaux ajoutés par un mod ne vont pas dans la partie du jeu, mais dans un fichier à
côté : un par mod et par partie, `Data\mods\yw3_extensions\<mod>\game<N>.txt`. Il ne contient que les ajouts du mod.

- *Écrit* quand le joueur sauvegarde, *lu* quand il charge sa partie, *vide* dans une nouvelle partie.
- *Mod retiré* : la partie du jeu se charge sans rien d'inconnu. L'avancement attend le retour du mod.
- *Ancienne sauvegarde remise* : le fichier garde 5 versions, chacune avec l'empreinte du `game<N>.yw` écrit en même temps. Le chargeur
  prend celle qui correspond.
- *Partie remplacée par une nouvelle* : chaque partie a un numéro au hasard, l'avancement de l'ancienne n'est pas repris.
- *Rangement* : par identifiant, donc l'ordre ou le nombre des mods peut changer.
- *Comment* : le jeu garde l'étape d'une quête dans une case, désignée par un octet, et ignore les numéros trop grands. Le chargeur répond à
  sa place pour ces numéros-là. Il en prête un à chaque quête disponible ou en cours, et le reprend quand elle est finie : le nombre total
  de quêtes n'est donc pas limité.
- *Journal* : le jeu le remplit sans regarder la place qui reste. Le chargeur y laisse entrer les quêtes de mods tant qu'il y a une ligne libre.
- Une quête de mod ne compte pas dans le total des quêtes finies, ni pour les trophées.

**Les objets et les Yo-kai ajoutés** vont encore dans la partie. Une partie peut contenir un objet ou un Yo-kai ajouté par un mod. Le lanceur retient ce que chaque mod ajoute ; quand quelque
chose disparaît, il copie d'abord les sauvegardes dans `Data\mods\yw3_sauvegardes\<date>\` et prévient le joueur.

## 5. Personnages, zones et enchaînements

`placements.json` se partage entre deux programmes :

- **le lanceur** en tire les tables du jeu : qui est là, où, ce qu'il dit, ses réponses, le contenu des coffres. Le jeu fait le reste ;
- **le chargeur** suit les étapes pendant la partie, et surveille les zones.

Ils se parlent par `RunTrigger`, une fonction que les tables du jeu savent appeler. Le lanceur y met des identifiants que le jeu ne connaît pas ;
le chargeur y répond et laisse passer les autres :

| Identifiant | Question ou annonce |
|---|---|
| `visible` | ce personnage doit-il apparaître ? |
| `dit/<étape>` | est-ce à cette réplique de se dire ? |
| `fin/<étape>/<n>` | cette réplique est finie, avec la réponse n |

Entre deux étapes, le chargeur attend que le jeu soit libre : ni scène, ni dialogue, ni combat, ni changement de carte. Il laisse alors un court
répit, plus long après un combat. Un dialogue ou un combat qui n'apparaît pas arrête l'enchaînement, avec la raison dans le journal.

Ce qui est « terminé pour de bon » suit la partie : lu avec elle, écrit quand le joueur sauvegarde.

Le format et les genres d'étapes sont dans `PATCHS.md`.

## 6. Ce qui protège le jeu et le joueur

- **Plantages** : l'initialisation, les rappels et les détours sont surveillés. Un accès mémoire invalide coupe le mod fautif, le signale « planté »,
  et le jeu continue. `api->mem_read` et `mem_write` vérifient l'adresse d'abord.
- **Versions** : un mod compilé pour une API plus récente est refusé proprement. L'inverse marche toujours, car l'API ne fait que grandir.
- **Entrées** : dans une fenêtre, le jeu ne reçoit ni clavier, ni souris, ni manette. Une touche tenue à la fermeture reste cachée jusqu'à ce qu'on la
  relâche.
- **Journal** : `Data\mods\yw3_modloader.log`, vidé à chaque lancement. Le lanceur, le chargeur et les mods y écrivent ; toute écriture dans la partie
  (argent, objets, drapeaux...) y laisse une ligne.

Limite : un mod de code a tous les droits sur le programme, comme n'importe quelle DLL. N'installe que ceux en qui tu as confiance.


# Deuxième partie : l'API

## 7. Les règles à connaître

**Un mod minimal**

```c
#include "yw3mod.h"
YW3MOD_DECLARE_API_VERSION();
static const Yw3Api *api;

YW3MOD_EXPORT int Yw3ModInit(const Yw3Api *a) {
    api = a;
    api->log("bonjour");
    return 1; /* 0 : refuse de se charger */
}
```

**Les deux threads.** C'est la première cause d'erreur :

| Thread | On y est dans | On y fait |
|---|---|---|
| du **jeu** | `GAME_TICK`, sauvegardes, combats, minuteurs, `run_on_game`, détours, déclencheurs, `on_hit`, `on_action` | appeler le jeu, lire la partie |
| de **rendu** | `FRAME`, `MAP_CHANGED`, écran titre, réglages | dessiner l'interface |

Depuis l'interface, demande au jeu avec `run_on_game`. Dans les tableaux qui suivent, **[J]** : seulement dans le thread du jeu (0 ailleurs) ; **[P]** : de
partout, l'action part au besoin à l'image suivante ; **[F]** : seulement dans `YW3_EVENT_FRAME`.

**La partie doit être chargée** pour lire l'argent, l'équipe ou les objets : teste `api->map_id()`.

**Les identifiants** sont des CRC32 de noms : `api->crc32("t101g00")` est la carte `t101g00`. Des macros existent pour presque tout (partie 10).

**Les adresses** sont celles de l'édition européenne française.

## 8. Toutes les fonctions

### Base

| Fonction | Rôle |
|---|---|
| `version` | version de l'API du chargeur |
| `log(format, ...)` | écrit dans le journal, avec le nom du mod |
| `notify(texte, ms)` | petit message en bas à droite ; 0 = 3 secondes |
| `mod_id()`, `mod_dir()` | nom et dossier du mod |
| `crc32(texte)` | l'identifiant qui correspond à ce nom |

### Agir sur le code du jeu

| Fonction | Rôle |
|---|---|
| `mem` | la mémoire 3DS : `api->mem + adresse` |
| `mem_read(adr, &v, n)`, `mem_write(...)` | pareil, sans risque de plantage ; raccourcis `yw3_read32`, `yw3_write32`, et en 16 et 8 bits |
| `find(adr)` | la fonction à cette adresse, ou NULL |
| `hook(adr, detour, &original)` | détourne une fonction ; 0 si refusé |
| `call(ctx, adr)` | dans un détour : appelle avec les registres `ctx->r[0..3]` |
| `game_call(adr, a0, a1, a2, a3)` [J] | appelle une fonction, renvoie son résultat |
| `game_scratch(taille)` [J] | mémoire temporaire du jeu, pour passer une chaîne ou une structure ; valable jusqu'à la fin du rappel |

```c
static RecompFn original;
static void argent(Ctx *ctx) {
    original(ctx);           /* laisse passer les autres mods */
    ctx->r[0] = 999999;
}
api->hook(YW3_PLAYER_GET_MONEY, argent, &original);
```

### Temps et événements

| Fonction | Rôle |
|---|---|
| `on(événement, fn, user)` | appelle `fn` à chaque événement (partie 9) |
| `event_value()` | la valeur de l'événement en cours |
| `on_game_thread()` | 1 dans le thread du jeu |
| `run_on_game(fn, user)` | exécute `fn` dans le thread du jeu, à l'image suivante |
| `after(ms, fn, user)`, `every(ms, fn, user)` | minuteur unique, ou répété ; renvoie un numéro |
| `cancel(numéro)` | l'arrête |

### Réglages, données et partage

| Fonction | Rôle |
|---|---|
| `setting_bool`, `setting_int`, `setting_choice` | déclare un réglage de la fenêtre « Mods », et renvoie sa valeur |
| `store_set(clé, texte)`, `store_get(clé, tampon, taille)` | garde une donnée d'un lancement à l'autre (`data.json`) |
| `share(nom, pointeur)`, `shared(nom)` | un mod offre des fonctions aux autres |

`store_set` ne dépend pas de la partie chargée. Pour garder quelque chose avec la partie :

| Fonction | Rôle |
|---|---|
| `save_set(clé, texte)`, `save_get(clé, tampon, taille)` | garde une donnée dans la partie en cours ; écrite seulement quand le joueur sauvegarde |

### Quêtes

| Fonction | Rôle |
|---|---|
| `quest_get(quête)` | son étape : 0 inconnue, 1 disponible, 2 acceptée, 255 finie ; dans le thread du jeu |
| `quest_set(quête, étape)` | la change, sans fenêtre ni récompense |

`quête` : `crc32("qsa0001")`, ou l'identifiant d'une quête ajoutée.

### Cartes et position

| Fonction | Rôle |
|---|---|
| `map_id()`, `map_previous()` | carte en cours, et la précédente ; 0 = aucune |
| `map_name(id)` | son nom : `t101g00` |
| `player_pos(xyz)` [J] | position du joueur |
| `warp(carte)` [P] | téléporte au point de voyage rapide, ou à l'entrée |
| `warp_to(carte, x, y, z, angle)` [P] | à un endroit précis |
| `trigger_add(&zone)`, `trigger_remove(id)` | zone ronde invisible : entrée, sortie, touche appuyée |

### La partie

| Fonction | Rôle |
|---|---|
| `money_get()` [J], `money_add(somme)` [P] | argent |
| `item_count(objet)` [J], `item_give(objet, n)` [P], `item_remove(objet, n)` [P] | objets |
| `flag_get(id)` [J], `flag_set(id, v)` [P] | drapeaux d'histoire, 0 ou 1 |
| `flag_byte_get(id)` [J], `flag_byte_set(id, v)` [P] | drapeaux de 0 à 255 |
| `party_count()`, `party_has(yokai)` [J] | équipe |
| `party_get(place, &membre)` [J] | Yo-kai, niveau et expérience d'une place, 0 à 5 |
| `party_set_level(place, n)`, `party_set_exp(place, n)` [J] | les change |
| `yokai_give(yokai, niveau)` [P] | donne un Yo-kai, dans l'équipe ou la boîte |

### Commandes des scripts

Les événements du jeu sont des scripts qui appellent environ 1 600 commandes du moteur. L'API les appelle aussi.

| Fonction | Rôle |
|---|---|
| `script_call(commande, args, ...)` [J] | appelle une commande, renvoie son résultat |
| `script_run(commande, args, ...)` [P] | pareil de partout, avec une ligne au journal |
| `script_handler(commande)` | son adresse ARM |

`args` : une lettre par argument, `i` entier, `u` ou `h` identifiant, `f` nombre à virgule, `s` texte. Les commandes qui attendent ne marchent pas toutes.

```c
api->script_run(YW3_CMD_SET_GLOBAL_BIT_FLAG, "hi", 0x0928eb7au, 1);
```

### Combat : le déroulement

| Fonction | Rôle |
|---|---|
| `battle_start(combat, carte)` [P] | lance un combat du jeu, après téléportation si besoin ; carte 0 = sur place |
| `battle_current(&état)` | 1 pendant un combat ; ensuite `état.result` : gagné, perdu, ou fuite (`YW3_BATTLE_NOT_WON`) |

### Combat : les combattants

Combats normaux seulement. Numéros 0 à 5 : le joueur ; 6 à 11 : les adversaires. `YW3_FIGHTER_PART(n, p)` désigne une partie de boss.

| Fonction | Rôle |
|---|---|
| `fighter_get(n, &f)` | Yo-kai, niveau, PV, stats, jauge d'âme, attaques, effets, phase, faiblesse, tribu... |
| `fighter_stat(n, stat)` [J] | une stat avec ses bonus du moment |
| `fighter_set(n, quoi, valeur)` [P] | PV, PV max ou minimum, stats, jauge, invincible, faiblesse, résistance, garde, phase |
| `fighter_ko(n)`, `fighter_revive(n)` [P] | met K.-O., relève |
| `fighter_command(n, attaque)` [P] | lui fait lancer une attaque |
| `fighter_effect(n, effet, force, durée)` [P] | poison, peur, bonus... ; durée en **actions du combat**, 0 = sans fin |
| `fighter_effect_remove(n, effet)` [P], `fighter_effect_get(n, effet, &e)` | le retire, le lit |
| `fighter_attack_get`, `fighter_attack_set` | puissance, élément, nombre de coups et coût d'une attaque, pour ce combat |
| `on_action(fn, user)` | une attaque commence : la bloquer (`cancel`), changer sa cible (`target`) |
| `on_hit(fn, user)` | un coup est calculé : changer `damage`, `heal`, `effects` |

```c
/* un coup critique de l'équipe empoisonne sa cible */
static void coup(Yw3Hit *h, void *user) {
    if (h->attacker >= 0 && h->attacker < YW3_FIGHTER_ENEMY && h->target >= 0 && (h->result & YW3_RESULT_CRITICAL))
        api->fighter_effect(h->target, YW3_EFFECT_POISON, 5, 20);
}
api->on_hit(coup, NULL);
```

### La ROM

| Fonction | Rôle |
|---|---|
| `rom_list(préfixe, fn, user)` | les fichiers dont le chemin commence ainsi |
| `rom_read(chemin, &taille)` | un fichier en mémoire, **avec les changements des mods** |
| `free_mem(p)` | le libère |

### Entrées

| Macro | Le jeu | L'interface |
|---|---|---|
| `BASE_GAME_INPUT_LOCK()`, `BASE_GAME_INPUT_UNLOCK()` | ne reçoit rien | marche |
| `INPUT_LOCK()`, `INPUT_UNLOCK()` | ne reçoit rien | ne reçoit rien, F10 compris |

Elles appellent `input_lock`. Chaque mod a ses propres verrous.

### Interface : `api->gui` [F]

On décrit tout à chaque image, dans `YW3_EVENT_FRAME`. Coordonnées en pixels.

| Famille | Fonctions |
|---|---|
| Tailles | `metrics` |
| Placer | `centered`, `top_right`, `inset`, `cut_top`, `cut_bottom`, `cut_left`, `cut_right` |
| Images | `from_rom` (ROM du joueur), `from_mod` (PNG du mod), `texture_size`, `image` |
| Dessiner | `fill`, `box`, `text`, `text_scaled`, `text_width`, `text_height`, `paragraph` |
| Éléments | `panel` (fenêtre), `button`, `button_width`, `list`, `field`, `toggle`, `slider`, `tabs`, `text_field`, `tooltip`, `highlight` |
| Souris et touches | `hotkey` (gardée pour le mod), `key_pressed` (laissée au jeu), `hovered`, `clicked_outside`, `block` |

La police et le style viennent de la ROM du joueur. Un exemple complet est dans `SDK.md`, et `mods/debug_menu` se sert de presque tout.

## 9. Les événements

| Événement | Quand | `event_value()` | Thread |
|---|---|---|---|
| `YW3_EVENT_FRAME` | à chaque image | | rendu |
| `YW3_EVENT_TITLE_ENTER`, `TITLE_LEAVE` | écran titre : arrivée, départ | | rendu |
| `YW3_EVENT_SETTINGS_CHANGED` | un réglage du mod a changé | | rendu |
| `YW3_EVENT_MAP_CHANGED` | nouvelle carte, une fois chargée | carte | rendu |
| `YW3_EVENT_GAME_TICK` | à chaque image du jeu | | jeu |
| `YW3_EVENT_SAVE_LOADED`, `SAVE_WRITTEN` | partie lue, partie écrite | numéro de la partie | jeu |
| `YW3_EVENT_BATTLE_START`, `BATTLE_END` | début du combat, retour sur la carte | combat | jeu |
| `YW3_EVENT_FIGHTER_JOIN`, `FIGHTER_KO` | un combattant arrive, tombe | son numéro | jeu |
| `YW3_EVENT_BOSS_PHASE` | un boss change de phase | son numéro | jeu |

## 10. Les constantes générées

Tirées de la ROM et du code par `data/scripts/gen_*.py` :

| Fichier | Contenu |
|---|---|
| `yw3_items.h`, `yw3_yokai.h` | `YW3_ITEM_FR_RIZ_A_LA_PRUNE`, `YW3_YOKAI_FR_JIBANYAN` |
| `yw3_maps.h` | `YW3_MAP_T101G00`, `YW3_MAP_FR_LES_HAUTS_DE_GRANVAL` |
| `yw3_battles.h` | les 3 721 combats, avec leur carte et leurs ennemis |
| `yw3_script.h` | commandes des scripts : `YW3_CMD_...` |
| `yw3_flags.h` | drapeaux d'histoire, avec un nom quand on le connaît |
| `yw3_spawns.h` | points d'arrivée des événements, pour `warp_to` |
| `yw3_gui_paths.h` | images d'interface, pour `gui->from_rom` |
| `yw3_addrs.h`, `yw3_addrs_user.h` | adresses de fonctions du jeu ; le second est écrit et commenté à la main |


# Troisième partie : le jeu

## 11. Ce qu'on a découvert

### Les fichiers

- La ROM contient des archives (`yw_a.fa`, `yw_lg_fr.fa`...). Le jeu les lit par position, sans jamais ouvrir un fichier par son nom.
- Les données sont des tables `.cfg.bin` : des lignes, dont le nom est un CRC32, avec des valeurs entières, à virgule ou texte.
- Il garde en mémoire ce qui suit le fichier qu'il vient de lire. Un fichier remplacé juste après un autre gardait donc son ancien contenu : c'était le
  cas des dialogues, et un personnage ajouté restait muet. Corrigé dans le chargeur.
- Une liste vide existe parfois sans que le nom de ses lignes soit dans le fichier. Y ajouter une ligne demande d'ajouter ce nom.

### Les déclencheurs

Presque tout ce qui arrive sur une carte passe par **une seule fonction**, `0x0040a154` : type, identifiant, second identifiant.

| Type | Quand |
|---|---|
| 11 | on parle à un personnage |
| 12 | `RunTrigger` : un dialogue ou un script en lance un |
| 17, 18 | entrée dans une zone, sortie |
| 19 | A dans une zone |
| 38 | on examine un point |
| 71 | réponse à un choix de script |
| 76 | arrivée sur une carte |
| 79, 80, 81 | combat fini, gagné, perdu |

Le chargeur écoute les trois derniers : c'est le résultat du combat annoncé par le jeu lui-même.

### Les dialogues

- Un personnage a une liste de répliques, chacune avec une condition et une action. Le jeu dit la **première** dont la condition est vraie.
- Un choix est écrit à la fin de la dernière bulle : `<SEL{numéro}/1/{réponse de la touche B}>`. Le texte des réponses est ailleurs, dans `system_text`, rangé
  sous `CRC32("sysmes-sel-0001")`. Le numéro 1 est Oui / Non.
- Une réponse a sa propre action, qui remplace celle de la réplique.
- Quelqu'un peut parler **sans être sur la carte** : une ligne `NPC_BASE` et des répliques suffisent. Le jeu le fait avec 22 personnages.
- La scène `ev98_0010` fait parler n'importe quel personnage : commande 13010 pour le choisir, 13608 pour la lancer.

### Les cartes

- La carte en cours se lit en mémoire, à partir de `0x00906220`.
- Un personnage est dans trois endroits : qui il est (`_npc_set`), où il est (un petit fichier dans `npc.pck`), ce qu'il dit (`_npc_talk`, `_npc_text`).
- Un Yo-kai caché est dans deux tables : le combat (`_enc`) et ce que montre la montre (`_watchmap`). Il faut changer les deux.
- Le jeu tire d'abord un Yo-kai, puis compare son rang à celui de la montre : trop haut, la fouille ne donne rien.
- Une scène est en cours quand `[[0x00906210] + 44]` vaut 1 ou 2.

### Le combat

```
[[0x009061f8]] + 0x178      le combat
   + n * 0x630              combattant n : 0 à 5 le joueur, 6 à 11 les adversaires

0x0068977c  une attaque commence            <- on_action
0x006967c4  calcul : un « coup » par cible  <- on_hit
0x006a6728  le coup touche : dégâts, soin, K.-O.
```

- Changer les dégâts juste après le calcul change aussi ce qui en dépend ensuite. Le chargeur s'arrête à cet endroit.
- Les durées des effets sont en actions du combat, pas en secondes : le jeu enlève 1 après chaque attaque.
- Tous les combats se ressemblent, du Yo-kai sauvage au boss ; un boss ajoute des parties et des phases.

### Les scripts

- 4 679 scripts `.xq` contiennent presque toute la logique : événements, mises en scène, menus, déclencheurs des cartes.
- Ils appellent les commandes du moteur par numéro : 1 620, dans une table à `0x00933ddc`. Environ 75 % des appels visent une commande au nom connu.
- La page « Scripts du jeu » de l'éditeur les ouvre, les vérifie et les recompile. `xq_mod.py` fait l'aller-retour avec XtractQuery.

### Les sauvegardes

- Une partie est lue par `0x007614dc`. Le chargeur s'y branche pour savoir laquelle.
- L'écriture passe par `0x007618ac`, et se voit dans le dossier des sauvegardes (`game<N>.yw`).
- Étape d'une quête : lue par `0x007aecdc`, écrite par `0x003dd150`, avec (objet, famille, numéro). Familles : 1 histoire (32 cases),
  2 Nathan (120), 3 Hailey (100). Marque « nouveau » : `0x007aed30` et `0x003dd1a4`.
- Fiche d'une quête : 40 octets, dans la table `[[0x00906520] + 16]` (+12 première fiche, +26 nombre). +0 identifiant, +8 place, +9 numéro, +11 type.
- Personnages d'une carte : créés par `0x00532d38`, 136 présents au plus (`0x003cfd80` refuse les suivants), choisis par `0x003a30b4` parmi
  272, et `0x003d2414` affiche les 32 plus proches.
- Nom d'une scène : le jeu garde 8 caractères et ajoute un chiffre. Une scène ajoutée porte 9 caractères, le dernier 0 (`ev98_9990`) ;
  avec un autre nom, le jeu ne la trouve pas et la termine aussitôt, sans erreur.
- Scène de BaseMods : `seq/event/ev98_9990.xq`, notre script (`data/basemods/ev_basemods.txt`, compilé par `gen_base_scene.py`), donné au
  jeu par le chargeur. Elle appelle `QuestAccept`, `QuestComplete` et le menu 2460 du jeu, lancée par la commande 13608 sans type, comme
  les quêtes du jeu. Avec « MAP », l'interface d'exploration reste et la recompilation décale les fenêtres posées dessus.
- Deux étapes d'un enchaînement se suivent sans attente, comme `RunEvent` dans les scripts du jeu. Entre les deux, et pendant que le menu
  d'une quête s'ouvre, les commandes sont coupées (3 s au plus) : une direction y choisirait « Non ».
- Images des quêtes : le jeu les nomme `qsa%04d` (Nathan) ou `qsb%04d` (Hailey). Photo : `data/menu/quest_img/<nom>.xi`, numéro lu dans la
  ligne du journal (+15). Vignette : planche `mm_quest_d02` / `d03`, cherchée par l'identifiant de la quête (`f_002154b4`). Celles des mods
  commencent à 100, faites par le lanceur (`launcher/src/quest_photos.cpp`) ; 100 est celle de BaseMods (`data/basemods/quete.png`).
- Vignette d'une planche : `RES.bin` (60 octets : CRC32 du nom, place du nom), `<rang>.pbi` (6 indices), 4 sommets dans `000.pvb`.
- Icône d'un personnage : octet 13 de sa réplique, choisie par `0x003a346c`. La commande 14125 (2, 8, 9) refait icônes et repères.
- Repères de quête : `0x00410530` parcourt `QUEST_PURPOSE_POS` de l'étape en cours. Personnage présent : marqué par `0x003a2d48`, sans
  limite de nombre. Sinon position ajoutée à une liste de 32. La petite carte en dessine 20 (`0x0036fdec`).
- Journal : script `seq/menu/QuestMenu_0.15.01.xq`, écran `0x004adaf8`, rempli par `0x004af4e4`. Listes de 120 (Nathan), 100 (Hailey) et 33
  (histoire) lignes.
- Quête suivie : son identifiant est à `[[0x009062b0] + 16] + 292` pour Nathan, `+ 296` pour Hailey.

## 12. Ce qui manque encore

| Sujet | État |
|---|---|
| Combats | confirmés en jeu : lancement et début. Le reste de l'API des combattants est écrit, à essayer |
| Combats spéciaux (Busters...), intelligence des adversaires, caméra | mis de côté |
| Scripts `.xq` | se modifient dans l'éditeur ; beaucoup de commandes n'ont pas encore de nom (`unk<numéro>`) |
| Quêtes du journal | étapes et quêtes ajoutées écrites, à essayer ; pas encore d'éditeur, ni de fonction pour les récompenses |
| Extensions de sauvegarde | quêtes, drapeaux et données des mods ; pas encore les objets ni les Yo-kai |
| Personnages en direct : les faire marcher, jouer une animation | par les commandes de scripts seulement |
| Heure et météo | lisibles par leur adresse (`YW3_TIME_HOUR`, `YW3_WEATHER`), pas de fonction dédiée |
| Modèles 3D | au format du jeu seulement |

## 13. Tous les fichiers

**Dans le dossier d'un mod**, `Data\mods\yw3\<mod>\` :

| Fichier | Rôle |
|---|---|
| `mod.dll` | le code |
| `info.json` | auteur, version, description, `Dependencies`, `LoadAfter`, `Options` |
| `patches\`, `images\`, `placements.json` | données, sans remplacer de fichier entier |
| `include\`, `romfs\`, `loose\`, `textures\`, `apparences.txt` | fichiers entiers |
| `gui\` | images du mod, pour `gui->from_mod` |
| `settings.json`, `data.json` | réglages, et données de `store_set` ; écrits par le chargeur |
| `disabled` | fichier vide : mod désactivé |

**Dans `Data\mods\`** :

| Fichier | Rôle |
|---|---|
| `yw3_modloader.log` | journal du dernier lancement |
| `yw3_modloader.ini` | touche de la fenêtre « Mods » |
| `yw3_modloader_patchs.txt` | compte rendu des patchs |
| `yw3_modloader_placements.txt` | enchaînements terminés, par partie |
| `yw3_modloader_contenu.txt` | contenu ajouté par les mods |
| `yw3_extensions\<mod>\game<N>.txt` | extension de sauvegarde d'un mod, pour la partie N |
| `yw3_modloader_extensions.txt` | quêtes et drapeaux des mods, pour le chargeur ; refait à chaque lancement |
| `yw3_sauvegardes\` | copies de sécurité des sauvegardes |
| `yw3\~patches\` | données fabriquées par le lanceur ; refait à chaque fois, ne pas y toucher |
