# Distance d'affichage et décors cachés (recherche en pause)

Problème : avec la caméra libre (rotation 360), sur les grandes cartes « g », des décors
disparaissent quand on tourne la caméra et reviennent quand on revient en arrière.
Le jeu les cache donc volontairement.

## Essai 1 : distance lointaine (abandonné)

- Chaque carte a dans `data/map/<carte>/mapenv.pck` (`<carte>_0.01t.cfg.bin`, ligne `0xb5d2a753`)
  deux flottants côte à côte : distance proche (10, parfois 5 ou 0) et lointaine (300 à 12 000 ;
  3500 ou 5000 sur les cartes « g »).
- En mémoire, la copie de la carte est dans le tas (0x08000000 et plus) ; ex. `t101g00` :
  `0x09135e74` = 3500. Les paires (10, 800) du tas servent à autre chose.
- Les paires sous 0x01000000 (`0x00228134`, `0x0066f7e4`, `0x0066fc90`, `0x00933970`) sont des
  constantes du code : ne pas y écrire.
- Résultat : passer la lointaine à 20 000 ne change rien aux décors cachés.

## Essai 2 : boîte englobante des maillages (abandonné)

- Lecteur des maillages `.prm` (en-tête `XMPR`) : `f_002133e8`, appelé par `f_0023d9ac`
  (morceaux `%03u.prm` d'un `.xc`).
- Il recopie la boîte de l'en-tête (76 octets à l'offset `[+12]` du fichier) dans l'objet :
  centre à +200/+204/+208, demi-tailles à +212/+216/+220, et 1/max(échelle) à +580.
- Code : un détour qui met les demi-tailles à 100 000 (retiré du projet ; il est dans la version V0.0.3, `data/research/renderdistance`).
- Résultat : aucun effet visible. Non vérifié : combien de maillages de la carte passaient
  réellement par ce lecteur.

## Pistes restantes

- `data/res/map/<carte>/<carte>.pck` → `<carte>_map_block.cfg.bin`, lignes `MAP_BLOCK_INFO`
  (`0xb4edfccc`) comme `[75, 63, 71, 73, 0...]` : un bloc et les blocs liés. Lu par `f_0054d3d4`
  (évalue aussi des conditions de drapeaux par bloc). Peut-être un choix de blocs visibles fait
  pour l'angle normal de la caméra.
- Autres lecteurs des champs +200..+220 : `f_0035e964`, `f_001f3960`, `f_0020d3f8`, `f_00217304`.
- Chercher le test du cône de vision (6 plans) côté caméra.
