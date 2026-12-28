# Yw3ModLoader

Chargeur de mods de code pour Yo-kai Watch 3 PC (Clockwork). Analyse du jeu : `%USERPROFILE%\Desktop\YW3-Recomp-Modding\analyse\RAPPORT.md`.

## Contenu

| Dossier | Produit | Rôle |
|---|---|---|
| `launcher/` (`src/`, `include/`) | `YW3Mods.exe` | Lance `Engine.exe --play <rom>` et y injecte le chargeur |
| `loader/` (`src/`, `include/`) | `yw3_modloader.dll` | Intercepte le chargement de `yw3_eur_fr.dll`, charge les mods |
| `mods/<nom>/` | `mod.dll` | Un mod par dossier. Exemple : `mods/exemple/`, qui détourne `GetMoney` (`0x0052bb98`) |
| `sdk/include/` | | API des mods (`yw3mod.h`, en C) et contrat Clockwork (`recomp.h`, `recomp_module.h`, licence MIT : `sdk/LICENSE-clockwork.txt`) |
| `third_party/minhook/` | | MinHook v1.3.4 (licence BSD-2, voir son `LICENSE.txt`) : détours x64 pour `api->hook`, lié au chargeur seulement |
| `third_party/SDL3/` | | En-têtes SDL 3.5.2 (licence zlib, voir son `LICENSE.txt`), même version que le `SDL3.dll` du jeu : types pour la surcouche du chargeur, sans liaison |

Dans un module, `#include "fichier.h"` suffit : ses dossiers `include/` et `src/` sont dans le chemin de recherche. Les mods ne voient que `sdk/include/` : ils joignent le chargeur par `Yw3Api` (`api->log`, `api->hook`…), jamais par ses en-têtes.

## Compiler

**x64 obligatoire.** Dans CLion : Settings > Build, Execution, Deployment > Toolchains, mets une toolchain x64 en premier, par exemple `C:\msys64\ucrt64` (pas `C:\msys64\mingw32`, qui est en 32 bits). Ensuite : Tools > CMake > Reset Cache and Reload Project.
Le CMakeLists refuse de configurer avec un compilateur 32 bits.

Tout sort dans `cmake-build-*/bin/`. La cible **`deploy`** copie `YW3Mods.exe` et `yw3_modloader.dll` dans le dossier du jeu, et `mod.dll` dans `Data\mods\yw3\exemple\`. Change le dossier avec la variable CMake `YW3_GAME_DIR`.

## Mods

Un mod de code est un `mod.dll` dans `Data\mods\yw3\<mod>\` (le même dossier que ses fichiers `romfs\` ou `include\`), qui exporte `Yw3ModInit(const Yw3Api *)`. Les adresses sont les adresses ARM de la 3DS : elles ne changent pas avec les mises à jour du port.


