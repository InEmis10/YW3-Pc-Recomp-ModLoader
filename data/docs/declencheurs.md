# Les déclencheurs du jeu

Relevé dans les tables `*_trigger*.cfg.bin` (lignes `DATA_ITEM`), les scripts des cartes et le code du jeu.

## Comment ça marche

Une ligne `DATA_ITEM` = **type**, **identifiant**, **second identifiant**, **condition** (CExpression), deux colonnes
rarement utilisées, et **numéro** de la fonction du script à lancer (`RunCmd_...<numéro>`).
Le jeu lance tout déclencheur par une seule fonction, `0x0040a154` : r1 = type, r2 = identifiant, r3 = second identifiant.
`RunTrigger(id)`, l'action d'un dialogue, n'est que le type 12.

## Types compris

| Type | Quand | L'identifiant désigne |
|---|---|---|
| 11 | on parle à un personnage | le personnage |
| 12 | un dialogue ou un script appelle `RunTrigger` | un nom libre |
| 17 / 18 | on entre dans une zone / on en sort | la zone (`OP_FUNC_POINT`) |
| 19 | on appuie sur A dans une zone | la zone |
| 38 | on examine un point | le point (`OP_SEARCH_POINT`) |
| 71 | réponse à un choix (`SelectTalk`) | le choix ; second identifiant : `CRC32("0")` ou `CRC32("1")` |
| 72 | une quête change d'étape | pas encore retrouvé |
| 76 | on arrive sur une carte | la carte |
| 79 | un combat se termine, quel que soit le résultat | le combat |
| 80 / 81 | combat gagné / perdu | le combat |
| 111 | déclencheur lié à une quête (moment exact à confirmer) | la quête |
| 55 | un minuteur (moment exact à confirmer) | le minuteur |
| 13, 15, 16 | liés à un personnage (moment exact à confirmer) | le personnage |

Il existe d'autres types (Busters, trains, courses, montre...), non étudiés.

## Conditions vues dans les dialogues du jeu (`TALK_CONFIG`, 9e colonne)

51 fonctions, dont : étape de quête (`GetQuestPhase`), chapitre (`GetPhase`, `GetPhaseMain`, `GetPhaseSub`), drapeaux
(`GetGlobalBitFlag`, `GetTempBitFlag`, `GetOneDayBitFlag`...), héros joué (`GetPlayerVarID`), heure (`GetTimeHour`, `GetTimeNow`),
météo (`GetWeatherNow`), objets et argent (`IsHaveItem`, `GetItemNum`, `GetMoney`), équipe (`InPartyMember`), hasard (`Random`),
version du jeu (`GetGameVersion`).

## Actions vues dans les dialogues du jeu (`TALK_CONFIG`, 10e colonne)

`RunTrigger` (la grande majorité), `YS_SetCurrentInfo`, `YS_SetBtlEventNum`, `SetGlobalBitFlag`, `SetTempBitFlag`,
`SetTempMapBitFlag`, `SetTempByteFlag`. Tout le reste passe par `RunTrigger`, donc par un script.

## Événements lancés par les scripts

`RunEvent` (scène), `LOAD_BATTLE_EV` (combat), `SetQuestPhase` et `QuestComplete` (quête), `RESERVE_JUMP_MAP` (changement de carte),
`SelectTalk` (choix), `CreateSpeech` (bulle), `AddItem` / `DeleteItem`, `AddParty` (Yo-kai), `RunNpcEvent` (boutique),
`SET_GLOBAL_BIT_FLAG` (drapeau), `PartyRecovery` (soin), `HelpTalkRun` (aide).

## Répliques et choix (`_npc_talk`)

- `TALK_INFO {personnage, première configuration, nombre}` ; `TALK_CONFIG` : pages, réponses, condition, action. Le jeu prend la
  **première** configuration dont la condition est vraie.
- `TALK_SELECT` : une ligne par réponse. Avec un choix, c'est l'action de la réponse qui part, pas celle de la configuration.
- Le choix s'écrit à la fin de la dernière bulle : `<SEL{numéro}/1/{réponse de la touche B}>`. Ses textes sont dans
  `data/res/text/system_text_<langue>.cfg.bin`, `TEXT_INFO {CRC32("sysmes-sel-%04d"), rang, texte}`. 1 = Oui / Non ; le jeu s'arrête à 1013.
- Une liste vide du jeu (`TALK_SELECT`, souvent) existe sans que le nom de ses lignes soit dans le fichier : il faut l'ajouter.

## Faire parler quelqu'un depuis le code

`display_special_scene(0, personnage)` et `display_special_scene(1, 1)` (commande 13010 ; 1 = il peut être absent de la carte), puis
`reserve_event("ev98_0010", 0, "NPC")` (commande 13608). La fenêtre montre sa réplique du moment, choix compris. Il lui faut une ligne
`NPC_BASE` et un `TALK_INFO`, pas de position. Une scène se lance pareil : `reserve_event("ev10_2200", 0)`.
Scène en cours : `[[0x00906210] + 44]` vaut 1 ou 2.

## Exemple d'enchaînement du jeu

Carte t001d57 : type 11 (on parle) → `RunEvent("ev10_2200")` puis `LOAD_BATTLE_EV("boss_x651010_01")` → type 80 ou 81 avec
l'identifiant `CRC32("boss_x651010_01")` → la suite.
