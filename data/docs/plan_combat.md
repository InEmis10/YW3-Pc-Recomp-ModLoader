# Plan : le combat

But : qu'un mod puisse **lire** un combat, le **modifier**, et **réagir** à ce qui s'y passe.
On avance par essais en jeu : chaque essai fait passer des lignes de « lu » à « vérifié ».

| État | Sens |
|---|---|
| vérifié | constaté en jeu |
| **API** | trouvé dans le code du jeu et disponible dans l'API (version 11), **à essayer en jeu** |
| lu | trouvé dans le code du jeu, pas encore dans l'API |
| à chercher | pas encore trouvé |

## 1. Comment le jeu range un combat

```
[[0x009061f8]] + 0x178            le combat
   + n * 0x630                    combattant n : 0 à 5 = joueur, 6 à 11 = adversaires, 12 et 13 = en plus
   + 0x75e0                       règles communes (multiplicateurs des adversaires, cibles choisies)
```

Une attaque passe toujours par les mêmes étapes :

```
f_0068977c  l'action commence (qui, quelle attaque, sur qui)
  f_006967c4  calcul : une fiche « coup » par cible (dégâts, soin, effets)
f_006a75ac  l'action s'exécute
  f_006a6728  un coup touche une cible
    f_006ad768  dégâts        f_006ac710  soin
      f_006aaabc  K.-O.
```

Changer un résultat **juste après le calcul** (f_006967c4) est le bon endroit : la fiche sert ensuite aux
dégâts, à l'affichage et aux animations. Le nombre affiché suit donc la valeur modifiée (à confirmer en jeu).

## 2. Lire

| Quoi | Où | État |
|---|---|---|
| Combattant présent, camp, place | +0x468 bit 0, +0x47e, numéro | **API** `fighter_get` |
| Yo-kai (ParamID) | +0x478 | **API** `yokai` |
| Poignée (différente pour deux Yo-kai identiques) | +0x470 | **API** `handle` |
| Niveau, PV, PV max, plancher de PV | +0x00, +0x04, +0x02, +0x06 | **API** |
| Attaque, défense, esprit, vitesse | +0x08, +0x0a, +0x0c, +0x0e | **API** |
| Mêmes stats avec les bonus du moment | f_007daeec | **API** `fighter_stat` |
| Jauge d'âme et son maximum | +0x5a2, +0xdc | **API** `soul`, `soul_max` |
| Les 8 actions (attaque, technique, animation, âmultime...) | +0x30, 0x28 octets chacune | **API** `commands` |
| K.-O., en réserve, case du plateau | +0x4b8, +0x458 | **API** |
| Effets en cours, un bit par effet | +0x4b8, 64 bits | **API** `effects`, `YW3_EFFECT_...` |
| Force, durée, source d'un effet | liste d'événements du monde | **API** `fighter_effect_get` |
| Puissance, élément, coups, coût d'une attaque | +0x30 + k * 0x28 | **API** `fighter_attack_get` |
| Parties d'un boss | +0x4a0, +0x4a4 | **API** `parts`, `YW3_FIGHTER_PART` |
| Phase d'un boss, nombre de phases | +0x5cc, +0x5c8 et f_007c066c | **API** `phase`, `phases` |
| Chance de garde | +0x3e8 | **API** `guard` |
| Multiplicateurs des adversaires | règles +0x54 à +0x64 | lu |
| Cible choisie par le joueur | règles +0x10 | à chercher |
| Élément résisté, élément faible, tribu | +0x24, +0x25, +0x26 | **API** `resist`, `weak`, `tribe` |

## 3. Modifier

| Quoi | Comment | État |
|---|---|---|
| PV | f_006ad0b8 (gère les boss en plusieurs parties) | **API** `fighter_set` |
| Mettre K.-O., ranimer | f_006aaabc, commande 15723 | **API** `fighter_ko`, `fighter_revive` |
| Stats d'un combattant | écriture directe | **API** `fighter_set` |
| Jauge d'âme | +0x5a2, entre 0 et le maximum | **API** `fighter_set` |
| Plancher de PV | +0x06 | **API** `YW3_FIGHTER_HP_MIN` |
| Ne peut pas tomber sous 1 PV | +0x468 bit 10 (drapeau du jeu) | **API** `YW3_FIGHTER_UNDYING` |
| Force de tous les adversaires | règles +0x54 à +0x64, avant leur création | lu |
| Donner un effet (force, durée) | f_006af6a4 | **API** `fighter_effect` |
| Retirer un effet | f_006b2c24 | **API** `fighter_effect_remove` |
| Puissance, élément, coups, coût d'une attaque | écriture directe, pour ce combat | **API** `fighter_attack_set` |
| Faiblesse, résistance, garde | écriture directe | **API** `fighter_set` |
| Changer la phase d'un boss | f_006af0a4 | **API** `YW3_FIGHTER_PHASE` |
| Lancer une attaque choisie | commande 15423 | **API** `fighter_command` |
| Remplacer un combattant | f_006aa754 (réserve), f_006abba8 (transformation), commande 15713 (stats seules) | lu, modèle 3D à vérifier |
| Changer les choix de l'IA | commandes 15574, 15777 | à chercher |

## 4. Réagir

| Événement | Détour | Modifiable | État |
|---|---|---|---|
| Début et fin du combat | déjà dans l'API | non | vérifié |
| Un combattant arrive (début, renfort) | comparaison à chaque tick | ses PV, ses stats | **API** `YW3_EVENT_FIGHTER_JOIN` |
| Une action commence | f_0068977c | la bloquer, changer sa cible | **API** `on_action` |
| Un coup est calculé (critique, garde, faiblesse...) | f_006967c4 | dégâts, soin, retirer ses effets | **API** `on_hit` |
| Des dégâts sont appliqués | f_006ad768 | non | lu |
| Un soin est appliqué | f_006ac710 | non | lu |
| K.-O. | comparaison à chaque tick | non | **API** `YW3_EVENT_FIGHTER_KO` |
| Un boss change de phase | comparaison à chaque tick | non | **API** `YW3_EVENT_BOSS_PHASE` |
| Changement de Yo-kai sur le plateau | | | à chercher |

## 5. Les effets en détail

- **Les durées ne sont pas des secondes.** Le jeu enlève 1 à la fin de chaque action du combat (f_006c4698), quel
  que soit celui qui agit. Certaines attaques comptent seulement les actions du porteur (paramètre 3003).
- **Force** : pour une stat, 1 = 2 %, limité à 50 (100 %). Poison et régénération : % des PV max, toutes les 6 actions.
- Poser un effet passe par deux tables du jeu : 0x008aad08 (ce qui le refuse) et 0x008aaf08 (ce qu'il enlève).
- Bits non identifiés : 1, 6 à 15, 29, 30, 44, 45 (certains servent aux objets et aux parties détruites).
- Coup critique et faiblesse : x1,5 ; résistance : x0,5 (table `battle_variable_config`).

## 6. Fonctions utiles

- Le jeu a **191 commandes de script de combat** (15401 à 15831), appelables avec `api->script_call`.
  Aucune n'a de nom connu, sauf quelques-unes. On les lit une par une et on nomme les utiles.
- Trouver un combattant : f_006683d4. Lister des cibles : f_007d3f98.
- Savoir si un combattant a une capacité : f_007dc738, et sa valeur : f_007dd164.

## 7. Ordre des essais

1. **Lire** : l'onglet « Combat » du menu de test montre les combattants et leurs PV, comparés à l'écran.
2. **Modifier** : PV, stats, jauge d'âme, K.-O., ranimer.
3. **Réagir** : journal des attaques, dégâts multipliés, soin multiplié, invincibilité.
4. **Effets** : en poser un avec sa force et sa durée, le voir baisser à chaque action, le retirer.
5. **Attaques** : cible imposée, puissance x2, critiques et faiblesses dans le journal.
6. **Boss** : parties et phases.
7. Plus tard : IA, caméra, affichage, remplacement d'un combattant, combats spéciaux (robots, Blasters).
