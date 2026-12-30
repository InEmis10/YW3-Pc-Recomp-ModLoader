# Yw3ModLoader

Mods pour Yo-kai Watch 3 PC (Clockwork) : un chargeur, un éditeur sans code et un SDK.
Aucun fichier du jeu ici : il te faut ta propre ROM.

## Télécharger

Dans les [versions publiées](https://github.com/InEmis10/YW3-Pc-Recomp-ModLoader/releases) :

| Fichier | Pour |
|---|---|
| `YW3ModLoader-<version>.zip` | jouer avec des mods |
| `YokaiWatch3Editor-<version>.zip` | faire un mod sans code |
| `YW3ModSDK-<version>.zip` | programmer un mod en C ou C++ |

## Documentation

| Fichier | Pour |
|---|---|
| [EDITEUR.md](data/packaging/sdk/EDITEUR.md) | faire un mod sans code avec YokaiWatch3Editor |
| [PATCHS.md](data/packaging/sdk/PATCHS.md) | le format des patchs, des placements et des enchaînements |
| [SDK.md](data/packaging/sdk/SDK.md) | écrire un mod de code, pas à pas |
| [CHARGEUR.md](data/packaging/sdk/CHARGEUR.md) | le chargeur en entier : fonctionnement, API par thème, découvertes sur le jeu |
| [declencheurs.md](data/docs/declencheurs.md), [plan_combat.md](data/docs/plan_combat.md), [distance_affichage.md](data/docs/distance_affichage.md) | notes de recherche |

Les quatre premiers sont livrés dans le SDK, et les deux premiers avec l'éditeur.

## Contenu

| Dossier | Produit | Rôle |
|---|---|---|
| `launcher/` (`src/`, `include/`) | `YW3Mods.exe` | Lance `Engine.exe --play <rom>` et y injecte le chargeur |
| `loader/` (`src/`, `include/`) | `yw3_modloader.dll` | Intercepte le chargement de `yw3_eur_fr.dll`, charge les mods |
| `mods/<nom>/` | `mod.dll` | Un mod par dossier. `debug_menu/` : le menu de débogage (F6), livré avec le chargeur et le SDK. `essai_50_quetes/` : 50 quêtes d'essai sans code, un exemple de quêtes ajoutées, pas livré |
| `tools/editeur/` | `YokaiWatch3Editor.exe` | L'éditeur (C#, WPF) : éditeur de tables `cfg.bin`, fiche et création de Yo-kai, placement sur les cartes, enchaînements, générateur de CExpression, scripts du SDK. Cibles CMake `editeur` (compile) et `editeur_lancer`. Demande le SDK .NET 10 ; livré dans son propre zip |
| `tools/rom/` | `yw3_rom.dll` | Lecture de la ROM (`common/`) pour l'éditeur |
| `tools/gabarits/` | `data/template/yokai/` | Fabrique les gabarits de Yo-kai (Python, numpy, Pillow) : `python tools/gabarits/faire_gabarits.py`. `poupee.py` : le personnage et ses mouvements ; `l5.py` : les formats du jeu ; `rendu.py` : le dessin des icônes. Livrés avec l'éditeur |
| `tests/conflits/` | | Deux petits mods de patchs qui se contredisent : cible CMake `test_conflits` (ne lance pas le jeu) |
| `sdk/include/` | | API des mods (`yw3mod.h`, en C) et contrat Clockwork (`recomp.h`, `recomp_module.h`, licence MIT : `sdk/LICENSE-clockwork.txt`) |
| `third_party/minhook/` | | MinHook v1.3.4 (licence BSD-2, voir son `LICENSE.txt`) : détours x64 pour `api->hook`, lié au chargeur seulement |
| `third_party/SDL3/` | | En-têtes SDL 3.5.2 (licence zlib, voir son `LICENSE.txt`), même version que le `SDL3.dll` du jeu : types pour la surcouche du chargeur, sans liaison |

Dans un module, `#include "fichier.h"` suffit : ses dossiers `include/` et `src/` sont dans le chemin de recherche. Les mods ne voient que `sdk/include/` : ils joignent le chargeur par `Yw3Api` (`api->log`, `api->hook`…), jamais par ses en-têtes.

## Compiler

**x64 obligatoire.** Dans CLion : Settings > Build, Execution, Deployment > Toolchains, mets une toolchain x64 en premier, par exemple `C:\msys64\ucrt64` (pas `C:\msys64\mingw32`, qui est en 32 bits). Ensuite : Tools > CMake > Reset Cache and Reload Project.
Le CMakeLists refuse de configurer avec un compilateur 32 bits.

Tout sort dans `cmake-build-*/bin/`. La cible **`deploy`** copie `YW3Mods.exe` et `yw3_modloader.dll` dans le dossier du jeu, et `mod.dll` dans `Data\mods\yw3\debug_menu\`. Change le dossier avec la variable CMake `YW3_GAME_DIR`.

## Publier

La cible **`paquets`** fait les trois zips : `release/`, `sdk/` et `editeur/` dans le dossier de compilation. Pour une vraie version :
`data/scripts/publish.ps1` les compile sans symboles, pousse la branche et l'étiquette, puis crée la version sur GitHub avec les notes de
`data/patchnotes/<version>.md`.

| Dossier | Contenu |
|---|---|
| `data/basemods/` | la scène et l'image par défaut des quêtes ajoutées |
| `data/colonnes.txt` | les noms des colonnes des tables du jeu |
| `data/docs/` | notes de recherche |
| `data/packaging/` | ce qui va dans les zips : installateur, guides |
| `data/patchnotes/` | notes de version |
| `data/scripts/` | scripts Python et PowerShell |
| `data/template/` | gabarits de Yo-kai |

## Ajouter une page à l'éditeur

Une page (`UserControl`) dans `tools/editeur/Outils/`, et une ligne dans `Outils/Registre.cs`. Tout ce qui lit le jeu est dans `Core/` : `Rom` (fichiers), `CfgBin` et `Document` (tables), `Noms` (identifiants), `Champs` (noms des colonnes), `Expr` (CExpression), `Seance` (tables ouvertes, partagées par les outils : ouvre-les toujours par elle), `Mod` (mod en cours), `Creation`, `Apparence` et `Gabarits` (Yo-kai ajoutés : lignes, fichiers, exemples), `Carte` (image, relief et contenu d'une carte du jeu), `Placements` et `Etapes` (ce que le mod y pose, et les enchaînements), `Liens` (qui définit et qui utilise un identifiant).

Les noms des champs sont dans `tools/editeur/donnees/champs.txt`, au format du `MyTags.txt` de CfgBinEditor dont ils viennent ; un script Python s'ajoute à la page « Scripts du SDK » par une ligne dans `donnees/scripts.txt`.

## Mods

Un mod de code est un `mod.dll` dans `Data\mods\yw3\<mod>\` (le même dossier que ses fichiers `romfs\` ou `include\`), qui exporte `Yw3ModInit(const Yw3Api *)`. Les adresses sont les adresses ARM de la 3DS : elles ne changent pas avec les mises à jour du port.


