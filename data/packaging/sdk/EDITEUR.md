# YokaiWatch3Editor

`YokaiWatch3Editor.exe` sert à faire un mod sans écrire de code : tables du jeu, Yo-kai, personnages, coffres, combats et petites
histoires. Il lit ta ROM, montre tout avec les vrais noms, et enregistre dans ton mod **seulement ce que tu as changé**.
Aucun fichier du jeu n'y est copié, sauf les scripts que tu modifies : un script se remplace en entier.

- [Démarrer](#démarrer)
- [Ton premier mod en cinq minutes](#ton-premier-mod-en-cinq-minutes)
- [La fenêtre](#la-fenêtre)
- [Tables (cfg.bin)](#tables-cfgbin)
- [Fiche Yo-kai](#fiche-yo-kai)
- [Cartes](#cartes)
- [Enchaînements](#enchaînements)
- [CExpression](#cexpression)
- [Scripts du jeu (.xq)](#scripts-du-jeu-xq)
- [Scripts du SDK](#scripts-du-sdk)
- [Où va mon travail](#où-va-mon-travail)
- [Quand ça ne marche pas](#quand-ça-ne-marche-pas)

## Démarrer

Il faut :

- le « .NET 10 Desktop Runtime » (Windows propose de l'installer au premier lancement) ;
- le jeu, lancé au moins une fois pour qu'il connaisse ta ROM ;
- le chargeur installé dans le dossier du jeu, pour « Vérifier le mod » et « Tester en jeu ».

Décompresse `YokaiWatch3Editor-<version>.zip` et lance `YokaiWatch3Editor.exe`, ou la cible CMake `editeur_lancer` depuis le projet. S'il ne trouve pas le jeu, clique
en bas à gauche sur « Dossier du jeu... » et choisis celui qui contient `Engine.exe`.

La lecture des noms prend quelques secondes ; les recherches par nom marchent ensuite.

## Ton premier mod en cinq minutes

Un personnage qui propose un combat, et donne un objet si tu gagnes :

1. En bas à gauche, **« Mod : aucun »** : écris un nom, puis « Créer ».
2. Page **Cartes** : cherche une carte, clique sur « + Personnage », puis à l'endroit voulu, et choisis qui apparaît.
3. À droite, écris ce qu'il dit, puis clique sur **« Passer en enchaînement »**.
4. Dans le schéma, clique sur le dialogue, puis « + Ajouter une réponse » : « Oui » et « Non » apparaissent.
5. Sous « Oui », clique sur **« + »** > Combat, et choisis-le. Sous « Gagné », « + » > Objet.
6. Sous l'objet, « + » > « Terminé pour de bon » : il ne donnera l'objet qu'une fois.
7. **« Vérifier le mod »**, puis **« Tester en jeu »**.

## La fenêtre

À gauche, les outils. La flèche en haut replie ce menu sur ses icônes. En bas :

| Bouton | Ce qu'il fait |
|---|---|
| Mod | choisit ou crée le mod où tout s'enregistre |
| Vérifier le mod | applique les mods **sans lancer le jeu**, puis montre les erreurs et les conflits entre mods |
| Tester en jeu | enregistre, puis lance le jeu avec tes mods |
| Dossier du jeu | où est `Engine.exe` |

**Ctrl+S** enregistre tout, dans tous les outils à la fois. En changeant de mod ou en quittant, l'éditeur demande quoi faire du
travail non enregistré.

Si le jeu tourne déjà : enregistre, puis dans le jeu **F10** > « Redémarrer ».

## Tables (cfg.bin)

Presque toutes les données du jeu sont dans des tables : Yo-kai, attaques, objets, boutiques, quêtes, rencontres...

1. À gauche, cherche une table : `yokai`, `boutiques`, le nom d'une carte. Un point ● marque celles que ton mod change.
2. Au milieu, choisis une ligne. Le champ du haut filtre par nom, nombre ou identifiant.
3. À droite, change ses champs.

**Les identifiants.** Le jeu désigne tout par un nombre de 32 bits ; l'éditeur affiche le nom à la place. Pour en changer, tape
`yokai:Jibanyan#1` ou `item:Riz à la prune`, ou choisis dans la liste. `#2` prend la deuxième fiche du même nom.

| Raccourci | Action |
|---|---|
| F12 | ouvrir la ligne que désigne ce champ (l'attaque d'un Yo-kai, l'objet d'une boutique...) |
| Maj+F12 | toutes les lignes du jeu qui utilisent cet identifiant, conditions comprises |
| Alt+Gauche, Alt+Droite | ligne précédente, suivante |
| Ctrl+D | dupliquer la ligne |
| Suppr | retirer la ligne, ou la rétablir |
| Ctrl+Z | annuler |

La première recherche « Où est-ce utilisé ? » lit toute la ROM : elle prend un moment, les suivantes sont immédiates.

Le menu Fichier peut aussi exporter le patch ailleurs, ou ouvrir un `.cfg.bin` du disque. « Enregistrer une copie .cfg.bin » donne
la table entière : garde-la pour toi, elle vient du jeu.

Certaines colonnes n'ont pas encore de nom, ou un nom avec « ? » : leur rôle est inconnu, ou supposé.

## Fiche Yo-kai

Tout ce qui concerne un Yo-kai, pris dans plusieurs tables et réuni sur une page : stats, attaques, évolution, rang, tribu, butin, nom
et description. « Où apparaît-il ? » liste les combats, boutiques, quêtes et fusions qui l'utilisent.

**Créer un Yo-kai** en ajoute un vrai, qui ne remplace personne :

1. Choisis un Yo-kai de départ : le nouveau reprend ses données.
2. Donne-lui un nom, une description et un numéro (813 à 899, ou 907 à 996), différent de ceux des autres mods.
3. Choisis son modèle, ses animations et ses images. Ce que tu laisses vide prend un **gabarit** d'exemple, ou reste celui du Yo-kai
   de départ.
4. « Créer le Yo-kai ». Il se modifie ensuite comme les autres, et « Supprimer » le retire du mod.

Bon à savoir :

- Il n'apparaît nulle part tout seul : pose-le sur une carte, mets-le dans une rencontre, ou donne-le par un enchaînement.
- Le modèle et les animations doivent être au format du jeu (`.xc`). L'éditeur ne convertit pas encore les `.fbx` et `.obj`.
- Les animations désignent les os de leur modèle : celles d'un Yo-kai ne vont pas à un autre.

## Cartes

Une carte vue de dessus, avec ses personnages, ses coffres et ses passages. Molette : zoomer. Glisser le fond : se déplacer.
Double-clic sur un passage : ouvrir la carte où il mène.

| Bouton | Ce qu'il pose |
|---|---|
| + Personnage | un Yo-kai ou un humain, avec un dialogue |
| + Zone | invisible ; agit quand le joueur y entre, ou y appuie sur A |
| + Coffre | un coffre avec l'objet de ton choix |

Clique sur la carte pour poser, glisse un repère pour le déplacer. À droite :

- **Ce qu'il dit** : une case par bulle. « + » (ou Ctrl+Entrée) ajoute la suivante. L'éditeur prévient quand une bulle est trop grande.
- **Après le dialogue**, ou **Ce que fait la zone** : une seule action (combat, Yo-kai, objet, argent, téléportation, message).
  Pour davantage : « Passer en enchaînement ».
- **Une seule fois par partie** et **Il disparaît ensuite**.
- **Position** : la hauteur du sol se calcule seule ; « Autre étage » change de niveau quand il y en a plusieurs.

Un personnage ou un coffre **du jeu** se déplace aussi : choisis-le, puis « Déplacer cet élément ».

Limites du jeu :

- un personnage demande une carte où le jeu en a déjà, un coffre une carte qui a déjà des coffres ;
- certaines cartes n'ont pas de dialogues : un personnage y reste muet, et l'éditeur le dit ;
- 39 coffres au plus par carte, ceux du jeu compris.

## Enchaînements

Ce qui se passe après un dialogue ou l'entrée dans une zone, étape par étape. À gauche, les personnages et les zones du mod. Au milieu,
le schéma, qui se range tout seul. À droite, les réglages du bloc choisi.

- **« + »** ajoute une étape à cet endroit. Entre deux blocs, il en insère une.
- **« + » > « Aller à une étape existante »** : plusieurs réponses peuvent mener au même endroit, ou revenir en arrière.
- **Suppr** retire le bloc choisi ; sa première suite prend sa place. **Ctrl + molette** : zoom.
- Un bloc avec un texte rouge est incomplet. « Jamais atteint » : plus rien ne mène à ces étapes.

### Les étapes

| Étape | Ce qu'elle fait | Sorties |
|---|---|---|
| Dialogue | une ou plusieurs bulles | une, ou une par réponse (2 à 5) |
| Combat | lance un combat du jeu | Gagné ; Perdu ou fuite |
| Scène du jeu | joue une cinématique existante ; se cherche par numéro ou par le début de son texte | une |
| Condition | a l'objet, l'argent, le Yo-kai dans l'équipe, un drapeau d'histoire, ou une quête arrivée à une étape | Oui ; Non |
| Objet, Argent | en donne, ou en reprend avec un nombre négatif | une |
| Yo-kai | rejoint l'équipe, ou la boîte si elle est pleine | une |
| Téléportation | vers une autre carte, ou ailleurs sur la même | une |
| Petit message | en bas à droite de l'écran | une |
| Drapeau d'histoire | allume ou éteint un drapeau du jeu | une |
| Proposer une quête | le menu du jeu, puis l'annonce « quête acceptée » | Acceptée ; Refusée |
| Terminer une quête | l'annonce de fin, l'expérience et la récompense | une |
| Étape de quête | met une quête du journal à une étape, sans rien montrer | une |
| Terminé pour de bon | l'enchaînement ne se refera plus dans cette partie | une |

Une sortie sans suite arrête l'enchaînement. Sans « Terminé pour de bon », il recommence du début la fois suivante.

### Un dialogue

À droite, dans l'ordre :

1. **Ce qui est dit** : une case par bulle, « + » pour la suivante.
2. **Réponses au choix**, si tu en veux : « + Ajouter une réponse ». Sous chaque réponse, **Ensuite** choisit ce qui vient après :
   un nouveau dialogue, une étape qui existe déjà, ou rien. « Ouvrir » va à cette étape pour la régler.
3. Sans réponses, un seul **Ensuite** pour tout le dialogue.

« Nouveau dialogue » s'insère avant ce qui suivait déjà : rien n'est perdu. Combat, objet et les autres s'ajoutent avec « + » dans le schéma.

### Le bloc de départ

- **Personnage** : ce qu'il dit une fois l'enchaînement terminé, et s'il disparaît alors.
- **Zone** : qui parle dans ses dialogues. Il n'a pas besoin d'être sur la carte.

### Ce qu'il faut savoir

- Un personnage commence par un dialogue, ou par des conditions qui mènent à un dialogue.
- Un dialogue ne marche que sur la carte de départ : pas après une téléportation ailleurs.
- La touche B choisit la dernière réponse : mets-y « Non ».
- Pour **reprendre un objet**, mets d'abord une condition : l'étape ne vérifie pas que le joueur l'a.
- Un seul enchaînement tourne à la fois. Il s'arrête si le joueur revient à l'écran titre.
- « Terminé pour de bon » suit la partie : c'est gardé quand le joueur sauvegarde.
- Un drapeau d'histoire du jeu peut débloquer ou bloquer l'aventure. Sauvegarde avant d'essayer.

### Exemple : une petite quête

```
Dialogue « Tu as vu mon riz ? »
   └ Condition : a Riz à la prune x1
        ├ Oui ─ Dialogue « Tu me le donnes ? »
        │         ├ Oui ─ Objet : riz, nombre -1 ─ Argent 1000 ─ Terminé pour de bon
        │         └ Non
        └ Non ─ Petit message « Il cherche du riz... »
```

Ce qu'un enchaînement ne sait pas faire : bouger la caméra, faire marcher un personnage, jouer une animation, créer une quête du journal.
Cela passe par les [scripts du jeu](#scripts-du-jeu-xq).

## CExpression

Beaucoup de colonnes contiennent une condition codée, comme `AAAAAAwFMgAAAAUyAAAABXg=`. Cette page l'écrit et la relit en clair :

```
GetWatchRank() >= 3 && IsHaveItem("item:Riz à la prune") == 1
```

À droite, les fonctions du jeu, les plus utilisées d'abord ; double-clic pour en insérer une. « Modèles » propose des conditions toutes
faites, « Insérer un nom... » cherche un objet, une carte, un drapeau. Copie ensuite le texte obtenu dans la table. Depuis une table, le
menu Outils modifie directement la condition de la ligne choisie.

## Scripts du jeu (.xq)

Les 4 679 scripts du jeu : événements, mises en scène, menus, déclencheurs des cartes. Cherche-en un par son nom, sa carte ou le début
du texte de sa scène ; il s'ouvre en clair. Le tout premier demande quelques secondes, le temps de lire toutes les fonctions du jeu.

```
Main()
{
	$local1 = WaitFrame(30);          // appelle une fonction ; le résultat va dans $local1
	$local2 = $local1 == 1;
	if not $local2 goto "fin";        // les étiquettes sont entre guillemets
	$local1 = unk13014(5, 2.5f);      // commande du moteur au nom inconnu ; un nombre à virgule finit par f
"fin":
	yield;
}
```

| Touche | Ce qu'elle fait |
|---|---|
| deux lettres, ou **Ctrl+Espace** | propose les fonctions, les commandes, les variables ; après `goto`, les étiquettes |
| **Entrée** ou **Tab** | prend la proposition (Haut et Bas pour choisir, Échap pour fermer) |
| **F12** | ouvre la fonction sous le curseur, même dans un autre script |
| **Ctrl+F**, puis **F3** ou **Maj+F3** | cherche dans le script |
| **Ctrl+S** | enregistre dans le mod |

La ligne bleue sous le texte rappelle les arguments de la fonction où tu écris. En bas, ce qui ne va pas, vérifié pendant la frappe :

- en rouge, une **erreur** : le script ne compile pas ;
- en orange, un **avertissement** : fonction inconnue, ou nombre d'arguments que le jeu n'utilise jamais. Le script compile quand même.

Un script qui ne compile pas s'enregistre aussi, pour ne rien perdre, mais le jeu garde sa version d'avant. « Tester en jeu » le rappelle.
« Remettre comme dans le jeu », puis Ctrl+S, retire le script du mod.

À savoir :

- Le mod contient alors le script entier, pas seulement tes changements : si deux mods changent le même script, le dernier dans l'ordre
  alphabétique gagne.
- `#locales`, `#objets` et `#globales` réservent la place des variables, comme dans le jeu. Laisse-les.
- Une fonction peut exister dans le jeu sans être chargée au moment où ton script l'appelle : la vérification ne le voit pas.

## Scripts du SDK

Lance les scripts Python du kit sans ligne de commande : chercher un nom, voir une fiche, trouver des cases d'icônes libres, lire une table.
Choisis-en un, change ses arguments si besoin, « Lancer ». Il faut Python 3.

## Où va mon travail

Dans `Data\mods\yw3\<ton mod>\` :

| Fichier | Écrit par |
|---|---|
| `patches\*.json` | Tables, Fiche Yo-kai : un fichier par table |
| `placements.json` | Cartes, Enchaînements |
| `include\`, `images\`, `apparences.txt` | Créer un Yo-kai : ses fichiers, et de qui il reprend le reste |
| `scripts\` et `include\seq\` | Scripts du jeu : le texte que tu modifies, et sa version pour le jeu |
| `info.json` | création du mod |

Pour partager ton mod, donne ce dossier dans un zip. Le format des fichiers est dans `PATCHS.md`.

L'éditeur ne relit que les patchs qu'il a écrits (ils contiennent `"outil": "atelier"`). Pour en retoucher un à la main, retire cette ligne
et change le nom du fichier. (« atelier » est l'ancien nom de l'éditeur.)

## Quand ça ne marche pas

| Problème | Que faire |
|---|---|
| Rien ne change en jeu | « Vérifier le mod » : l'erreur y est écrite. Regarde aussi si le mod est activé (F10) |
| Mon personnage n'apparaît pas | texte orange dans « Cartes » ? carte sans personnages du jeu ? enchaînement déjà terminé dans cette partie ? |
| On ne peut pas lui parler | le chargeur installé est peut-être plus ancien que l'éditeur : « Tester en jeu » le dit. Réinstalle-le |
| Il ne dit jamais son texte de fin | il manque l'étape « Terminé pour de bon » |
| Il flotte, ou est dans le sol | « Poser au sol » ou « Autre étage » |
| Un enchaînement s'arrête | cherche `enchainement :` dans `Data\mods\yw3_modloader.log` : chaque étape y laisse une ligne, avec la raison d'un arrêt |
| Mon script ne change rien | il ne compile peut-être pas : ouvre-le, les erreurs sont en bas. Le jeu ne le relit qu'au lancement |
| « ROM introuvable » | lance une fois le jeu normalement, puis rouvre l'éditeur |
| Deux mods se contredisent | « Vérifier le mod » montre qui efface quoi ; un calcul (`x1.5`) s'entend mieux qu'une valeur fixe |
