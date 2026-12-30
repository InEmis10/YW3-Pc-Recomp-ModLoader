# Test : fusion et conflits de patchs

Deux mods de patchs qui changent les mêmes données. La cible CMake `test_conflits` les applique aux tables de
ta ROM avec `YW3Mods.exe --patchs`, dans `<build>/test_conflits`, puis `verifier.py` contrôle le résultat.
Le jeu n'est pas lancé et rien n'est écrit dans son dossier.

| Cas | `a_premier` | `b_second` | Attendu |
|---|---|---|---|
| Colonnes différentes | Carotte : prix 500 | Carotte : maximum 50 | les deux, sans conflit |
| Même valeur | Chewing-gum : prix 42 | Chewing-gum : prix 42 | sans conflit |
| Calcul | Riz à la prune : prix 100 | prix `x2` | 200, sans conflit |
| Même colonne | Sandwich : prix 100 | prix 200 | 200, **conflit** |
| Objet ajouté puis changé | ajoute un objet, prix 1 | prix 2 | 2, **conflit** |
| Ligne changée puis retirée | Concombre : prix 777 | retire la ligne | retirée, **conflit** |
| Texte | nom du Sandwich | nom du Sandwich | celui de `b_second`, **conflit** |
| Même archive | combats de `t101g00` | cachettes de `t101g00` | les deux, sans conflit |
| Icône | case [3, 6] | case [3, 6] | celle de `b_second`, **2 conflits** (petite et grande) |

Total : `b_second` efface 6 modifs de `a_premier`, dans 4 fichiers.
