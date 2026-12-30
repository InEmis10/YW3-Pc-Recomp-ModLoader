/* yw3_addrs_user.h : tes propres noms d'adresses ARM, pour les fonctions que tu identifies.
 * Contrairement à yw3_addrs.h, ce fichier n'est jamais régénéré : écris ici.
 *
 * Convention : YW3_<DOMAINE>_<NOM>, adresse en hexadécimal suffixée par u.
 *   #define YW3_BATTLE_DEAL_DAMAGE  0x00123456u  // f_00123456 : vu dans ... (comment tu l'as trouvée)
 *
 * Fonctions du jeu (édition européenne française), identifiées par analyse statique du code
 * (désassemblage) en partant des conditions de script nommées de yw3_addrs.h. Les arguments vont
 * dans ctx->r[0], r[1], r[2]..., le résultat revient dans ctx->r[0].
 *
 * api->call demande un contexte avec une pile ARM valide (r13) et doit tourner dans le thread du
 * jeu : appelle ces fonctions DEPUIS UN DÉTOUR d'une fonction du jeu, en copiant son contexte.
 * Pas depuis le rappel YW3_EVENT_FRAME (thread de rendu, aucun contexte) :
 *
 *   static void my_get_money(Ctx *ctx) {   // détour de YW3_PLAYER_GET_MONEY
 *       if (donner) {
 *           Ctx c = *ctx;                  // même pile : la fonction appelée écrit en dessous
 *           c.r[0] = id; c.r[1] = 1; c.r[2] = 0;
 *           api->call(&c, YW3_ITEM_ADD);   // ajoute un objet
 *           donner = 0;
 *       }
 *       original_get_money(ctx);
 *   }
 *
 * Statut : [vérifié] = confirmé en jeu ; [lu] = déduit du code, pas encore essayé en jeu.
 */
#ifndef YW3_ADDRS_USER_H
#define YW3_ADDRS_USER_H

/* --- Argent ------------------------------------------------------------------------------------
 * Deux bourses : une par personnage jouable (obj+4, ou obj+744 quand on joue l'autre).
 * Plafond : 300 000, ou 999 999 si le drapeau global 0x07596c9e est levé. */
/* [vérifié] () -> argent. Appelée par GetMoney (YW3_EVT_GET_MONEY). */
#define YW3_PLAYER_GET_MONEY    0x00380b40u
/* [lu] (r0 ignoré, r1 = nouvelle somme). Plafonnée. Appelle f_003dc10c. */
#define YW3_PLAYER_SET_MONEY    0x00380b5cu
/* [lu] (r0 ignoré, r1 = somme à ajouter, négative pour retirer ; jamais sous 0). Plafonnée.
 * Appelle f_003dc048. Utilisée par les achats et les récompenses. */
#define YW3_PLAYER_ADD_MONEY    0x0038087cu
/* [lu] () -> objet « données du joueur » (argent, ...), selon le mode de jeu. 102 appelants. */
#define YW3_PLAYER_DATA         0x0013cf38u
/* [lu] () -> personnage joué (le jeu en a deux). Appelée par GetPlayerVarID. */
#define YW3_PLAYER_CHARA        0x003f23c4u
/* [lu] (ignoré, 0) -> poignée du personnage du joueur sur la carte : bits 0-15 = case (< 96),
 * bits 16-23 = 1 si valable. Lue dans les données du joueur (+272). Utilisée par YW3_PLAYER_REFRESH.
 * Fiche du personnage = gestionnaire de cartes + YW3_MAP_CHARA_BASE + case * YW3_MAP_CHARA_SIZE ;
 * position = 3 flottants x, y, z à fiche + YW3_MAP_CHARA_POS (suivis de 5 autres flottants,
 * recopiés ensemble quand le jeu recrée le joueur). */
#define YW3_PLAYER_HANDLE       0x003803a0u
#define YW3_MAP_CHARA_BASE      0x00004ba8u
#define YW3_MAP_CHARA_SIZE      0x00000710u
#define YW3_MAP_CHARA_POS       0x0000001cu

/* --- Modèles 3D des personnages -----------------------------------------------------------------
 * Un modèle = un dossier data/character/<nom>/ de la ROM (« c001000 » humain, « y152000 » Yo-kai...),
 * désigné par le CRC32 de son nom. Un modèle complet a un fichier <nom>_p00.xc. */
/* [lu] (personnage, variante) -> modèle à afficher. Applique les remplacements de
 * data/res/sys/change_chara_model.cfg.bin (déguisements, transformations) ; personnage =
 * YW3_MODEL_PLAYER : le joueur. Appelée par le code qui crée les personnages d'une carte. */
#define YW3_CHARA_MODEL         0x003f7044u
/* [lu] (personnage) -> si personnage = YW3_MODEL_PLAYER, le modèle du personnage joué ;
 * sinon rend r0 tel quel. */
#define YW3_PLAYER_MODEL        0x003ef930u
/* [lu] (gestionnaire de cartes, 0, 1) -> 1 si le joueur a été recréé. Recalcule le modèle du
 * joueur (YW3_CHARA_MODEL) ; s'il a changé, supprime le joueur et le recrée à la même position.
 * Le jeu ne l'appelle que dans certains événements (pas à chaque carte). */
#define YW3_PLAYER_REFRESH      0x00722778u
#define YW3_MODEL_PLAYER        0xafb62d43u /* crc32("c000000") : « le joueur » */
#define YW3_MODEL_PLAYER_1      0x170a4a26u /* crc32("c001000") : premier personnage jouable */
#define YW3_MODEL_PLAYER_2      0xbd0382adu /* crc32("c003000") : second (YW3_PLAYER_CHARA = 2) */

/* --- Objets ------------------------------------------------------------------------------------
 * id = identifiant de la fiche objet (celui des fichiers item_config). « Poignée » = référence d'un
 * objet dans l'inventaire (catégorie dans les bits 12-15, place dans les bits 0-11).
 * who = 0 : inventaire normal du joueur. */
/* [lu] (id, quantité, who) -> poignée, 0 si refusé. Appelée après YW3_ITEM_CAN_ADD par le jeu. */
#define YW3_ITEM_ADD            0x0074d9ccu
/* [lu] (id, quantité, who) -> 1 si l'ajout tient (quantité max non dépassée). */
#define YW3_ITEM_CAN_ADD        0x0074d044u
/* [lu] (id, sans_equipes, who) -> nombre possédé. sans_equipes = 1 : ne compte pas les objets
 * équipés. Appelée par GetItemNum / IsHaveItem. */
#define YW3_ITEM_COUNT          0x0074c990u
/* [lu] (id, quantité) : retire ; à 0, l'objet disparaît de l'inventaire. */
#define YW3_ITEM_REMOVE         0x0074c9f8u
/* [lu] (poignée, quantité) : retire, à partir d'une poignée. */
#define YW3_ITEM_REMOVE_HANDLE  0x0074c9c4u
/* [lu] (id) -> fiche de l'objet (définition dans la configuration), ou 0. */
#define YW3_ITEM_CONFIG         0x0074cbacu
/* [lu] (fiche) -> quantité maximale de cet objet. */
#define YW3_ITEM_MAX_STACK      0x0074cf8cu
/* [lu] (0) -> inventaire du joueur (objet interne). */
#define YW3_ITEM_INVENTORY      0x0012d3f4u

/* --- Drapeaux d'histoire -------------------------------------------------------------------------
 * Identifiants : valeurs de 32 bits (empreintes des noms de drapeaux), comme dans les scripts. */
/* [lu] (id) -> 0 / 1. Appelée par GetGlobalBitFlag, et 244 fois dans le jeu. */
#define YW3_FLAG_GET            0x0013cdacu
/* [lu] (id, 1, valeur 0 / 1). Appelée par SetGlobalBitFlag (r1 = 1 : drapeau binaire global). */
#define YW3_FLAG_SET            0x0037a420u
/* [lu] (id) -> valeur 0 à 255. Appelée par GetGlobalByteFlag. */
#define YW3_FLAG_BYTE_GET       0x0013ce40u
/* [lu] (id, 1, valeur 0 à 255). Appelée par SetGlobalByteFlag. */
#define YW3_FLAG_BYTE_SET       0x0037a8d4u

/* --- Quêtes ------------------------------------------------------------------------------------- */
/* [lu] (id) -> étape, 0 à 255. Appelée par GetQuestPhase. */
#define YW3_QUEST_PHASE_GET     0x003f13e0u
/* [lu] (id, étape, 1, 1). Appelée par la commande 13903 (set_quest_phase). */
#define YW3_QUEST_PHASE_SET     0x003f1c28u

/* --- Équipe ------------------------------------------------------------------------------------ */
/* [lu] (type) -> nombre de Yo-kai dans l'équipe. type = 2 par défaut (GetPartyNum). */
#define YW3_PARTY_COUNT         0x003ef6a4u
/* [lu] (id du personnage, option 0 / 1, type = 2) -> 1 s'il est dans l'équipe (InPartyMember). */
#define YW3_PARTY_HAS           0x00403654u

/* --- Histoire ------------------------------------------------------------------------------------ */
/* [lu] () -> chapitre en cours (GetChapter). */
#define YW3_STORY_CHAPTER       0x00380b80u
/* [lu] () -> phase de l'histoire (GetPhase). */
#define YW3_STORY_PHASE         0x00380ba0u
/* [lu] () -> rang de la montre Yo-kai (GetWatchRank). */
#define YW3_WATCH_RANK          0x003f0438u

/* --- Monde ------------------------------------------------------------------------------------- */
/* [lu] (0) -> heure du jeu, 0 à 23 (GetTimeHour). */
#define YW3_TIME_HOUR           0x003f43d8u
/* [lu] (heure) -> moment de la journée (matin, jour, soir, nuit...) (GetTimeNow). */
#define YW3_TIME_PERIOD         0x0074bb00u
/* [lu] () -> météo actuelle (GetWeatherNow). */
#define YW3_WEATHER             0x003ef180u
/* --- Cartes -------------------------------------------------------------------------------------
 * Identifiant de carte = CRC32 de son nom (« t101g00 », « t102d02 »...), comme dans les données
 * (warp_config, map_config). Le gestionnaire de cartes est *(u32 *)(mem + YW3_MAP_MANAGER_PTR),
 * nul tant qu'aucune carte n'est chargée. Il tient jusqu'à 4 cartes ; la carte en cours est une
 * poignée à gestionnaire + YW3_MAP_CURRENT_HANDLE : bits 0-15 = case, bits 16-23 = 2 si valide.
 * Objet carte = gestionnaire + 8 + case * YW3_MAP_SLOT_SIZE ; son premier mot est l'identifiant.
 * Lecture seule possible sans api->call, par exemple pour détecter un changement de carte :
 *   u32 mgr = rd32(0x00906220), h = mgr ? rd32(mgr + 0x3adf4) : 0;
 *   u32 id  = (h && ((h >> 16) & 0xff) == 2) ? rd32(mgr + 8 + (h & 0xffff) * 0x12e8) : 0;     */
#define YW3_MAP_MANAGER_PTR     0x00906220u
#define YW3_MAP_CURRENT_HANDLE  0x0003adf4u
#define YW3_MAP_SLOT_SIZE       0x000012e8u
/* [lu] (gestionnaire) -> identifiant de la carte en cours, 0 si aucune. 61 appelants, dont
 * IsMapAttr. */
#define YW3_MAP_CURRENT_ID      0x007ea3a0u
/* [lu] (gestionnaire) -> objet ressource de la carte en cours. 42 appelants. */
#define YW3_MAP_CURRENT_RES     0x007ea300u
/* [lu] (fiche de map_config, identifiant, 0) -> fiche de la carte ; [fiche + 16] = attributs
 * testés par IsMapAttr. La fiche de map_config est [*(u32 *)(mem + 0x00906488) + 16]. */
#define YW3_MAP_CONFIG_FIND     0x007aaf40u
/* [lu] Déchargement de la carte en cours (relâche la poignée, vide les PNJ, effets, sons...),
 * appelée par la machine à états du terrain. Bon point de détour pour « avant changement de carte ». */
#define YW3_MAP_UNLOAD          0x0036d8a0u

/* --- Changement de carte (téléportation) -------------------------------------------------------
 * Un changement de carte passe par une « requête » : une table de
 * paramètres globale (objet *YW3_WARP_REQUEST_PTR, paramètres à +4, rangés par clé CRC32). Le jeu
 * y écrit la carte d'arrivée sous la clé YW3_WARP_KEY_MAP, puis l'étape de changement de carte
 * (YW3_MAP_CHANGE_STEP) la relit et charge la carte. */
#define YW3_WARP_REQUEST_PTR    0x00906210u /* -> objet requête (r0 de YW3_WARP_REQUEST) */
#define YW3_WARP_KEY_MAP        0xe120e216u /* clé : carte d'arrivée */
#define YW3_WARP_KEY_SPAWN      0x7ec619efu /* clé : point d'apparition (si descripteur +25 = 1) */
/* [lu] (requête, descripteur *, 0, 0) -> 0 si refusée. 38 appelants (portes, scripts, menus...).
 * Descripteur (76 octets) : +0 carte = pointeur vers son NOM (chaîne, voir YW3_MAP_NAME_PTR), +4 point d'apparition, +8/+12/+16/+20 x, y, z, roty,
 * +24 / +25 / +26 drapeaux (+25 = utiliser le point d'apparition), +28 type (-1 = ordinaire),
 * +60 paramètre, +68 drapeau. Avec +24 = +25 = 0, le joueur arrive en x, y, z (angle en degrés) :
 * les positions des points du voyage rapide sont dans la ROM, data/res/map/warp_config_0.01b.cfg.bin
 * (WARP_INFO = nom, carte, ?, x, y, z, angle). Exemple : mods/test_warp. Refusée si une requête est déjà en cours (état *requête = 1 ou 3...). */
#define YW3_WARP_REQUEST        0x00414a50u
/* [vérifié] (CRC32 d'une carte) -> pointeur ARM vers son nom (config de carte +24), 0 si inconnue. */
#define YW3_MAP_NAME_PTR        0x003ef134u
/* [vérifié] (requête, nom de la carte (pointeur ARM), paramètre) -> 1 si acceptée : descripteur
 * ordinaire en position 0, 0, 0 ; la carte change mais le joueur arrive n'importe où. */
#define YW3_WARP_SIMPLE         0x004151dcu
/* [vérifié] Étape « changement de carte » (table virtuelle, aucun appelant direct) : lit la carte
 * d'arrivée dans la requête, environ 15 images avant que YW3_EVENT_MAP_CHANGED ne parte. */
#define YW3_MAP_CHANGE_STEP     0x006fc7f8u

/* --- Boucle du jeu et sauvegardes ---------------------------------------------------------------
 * Utilisées par le chargeur lui-même (YW3_EVENT_GAME_TICK, YW3_EVENT_SAVE_LOADED). */
/* [lu] Boucle principale du jeu (boucle infinie 0x00104310 -> 0x00104404). */
#define YW3_MAIN_LOOP           0x001042e4u
/* [lu] (objet 0x0092b028, &valeur) : appelée une fois par tour de la boucle principale. Intégrée par
 * le compilateur dans la boucle (même fichier C) : un détour ne se déclenche jamais. */
#define YW3_GAME_FRAME          0x0010b654u
/* [lu, à vérifier en jeu] (objet 0x0092b028) -> état. Appelée deux fois par tour de la boucle ; le second
 * appel revient en YW3_MAIN_LOOP_TICK_LR. Détournée par le chargeur pour YW3_EVENT_GAME_TICK. */
#define YW3_LOOP_CHECK          0x001154c0u
#define YW3_MAIN_LOOP_TICK_LR   0x001043a8u
/* [vérifié] (objet, nom du fichier "game1.yw") : lit une partie. Appelée au choix de la sauvegarde
 * (par f_00766a50, table virtuelle). Le chargeur envoie YW3_EVENT_SAVE_LOADED juste après. */
#define YW3_SAVE_LOAD           0x007614dcu
/* [à vérifier] (objet, numéro de partie) : écriture d'une partie, probablement (appelée par
 * f_00766af0). Le chargeur écrit seulement dans le journal quand elle est appelée. */
#define YW3_SAVE_WRITE          0x007618acu
/* [lu] (objet, 1) -> numéro de la partie (0 = partie 1). objet = mot à +16 de *YW3_SAVE_MANAGER_PTR. */
#define YW3_SAVE_SLOT           0x003b3a94u
#define YW3_SAVE_MANAGER_PTR    0x00906290u

/* --- Combat (combats normaux : ywCLoopBattle) ---------------------------------------------------
 * gestionnaire = *(u32 *)YW3_BATTLE_MANAGER_PTR ; monde = *(u32 *)gestionnaire (0 hors combat) ;
 * combattant n = monde + YW3_BATTLE_FIGHTERS + n * YW3_FIGHTER_SIZE, n = 0 à 5 joueur, 6 à 11 adversaires.
 * Champs d'un combattant :
 *   +0x00 niveau (u8)       +0x02 PV max    +0x04 PV    +0x06 plancher de PV (u16)
 *   +0x08 attaque  +0x0a défense  +0x0c esprit  +0x0e vitesse (u16)
 *   +0x24 élément résisté  +0x25 élément faible  +0x26 tribu (u8)  +0x3e8 chance de garde (u16)
 *   +0x30 + k * 0x28 : ses 8 attaques ; +0 identifiant, +8 utilisations, +0xc coût en âme (u16),
 *     +0x10 puissance (flottant), +0x14 élément (u8), +0x15 coups (u8), +0x20 fiche de la capacité
 *   +0x458 case du plateau  +0x468 / +0x46c drapeaux (bit 0 présent, bit 10 ne tombe pas sous 1 PV)
 *   +0x470 poignée  +0x478 ParamID  +0x47e camp (0 / 1)
 *   +0x4a0 / +0x4a4 parties d'un boss (pointeurs, nombre)  +0x4a8 combattant lié (mêmes PV)
 *   +0x4b8 / +0x4bc effets (YW3_EFFECT_...)  +0x5a2 jauge d'âme (s16)
 *   +0x5c8 jeu de phases d'un boss (0 = aucun)  +0x5cc phase en cours (u8)
 * Règles communes = combattant 0 + YW3_BATTLE_RULES : multiplicateurs des adversaires (flottants, lus à
 *   leur création) +0x54 PV, +0x58 attaque, +0x5c esprit, +0x60 défense, +0x64 vitesse. */
#define YW3_BATTLE_MANAGER_PTR  0x009061f8u
#define YW3_BATTLE_FIGHTERS     0x00000178u
#define YW3_FIGHTER_SIZE        0x00000630u
#define YW3_BATTLE_RULES        0x000075e0u
/* [lu] (combattant 0, &poignée, partie) -> combattant, 0 si absent. */
#define YW3_FIGHTER_FIND        0x006683d4u
/* [lu] (combattant, PV) : écrit les PV, dans toutes les parties d'un boss. Ni limite, ni K.-O. */
#define YW3_FIGHTER_SET_HP      0x006ad0b8u
/* [lu] (combattant, attaquant ou 0, action ou 0, coup ou 0) : K.-O. ; les PV doivent être à 0 avant. */
#define YW3_FIGHTER_KNOCK_OUT   0x006aaabcu
/* [lu] (combattant, 4 attaque / 5 esprit / 6 défense / 7 vitesse) -> valeur avec les bonus du moment. */
#define YW3_FIGHTER_STAT        0x007daeecu
/* [lu] (combattant, quantité) : ajoute à la jauge d'âme, sans dépasser le maximum. */
#define YW3_FIGHTER_ADD_SOUL    0x006ae4e4u
/* [lu] (combattant, identifiant de capacité, 0) -> 1 s'il l'a. */
#define YW3_FIGHTER_HAS_ABILITY 0x007dc738u
/* [lu] (file, action) -> 0 lancée, 1 abandonnée. L'action en tête de file commence.
 * Action : +0 numéro, +8 attaque, +0xc capacité, +0x18 poignée de l'attaquant (partie +0x78),
 * +0x1c de la cible (partie +0x79), +0x28 drapeaux, +0x68 masque des cibles, +0x64 fiche de l'attaque (0 = abandon). Détournée par le chargeur (on_action). */
#define YW3_BATTLE_ACTION       0x0068977cu
/* [lu] (calcul, résultat, action) -> 1. Remplit résultat : coups de 0xa8 octets (17 au plus), puis
 * +0xd28 attaque, +0xd30 poignée de l'attaquant, +0xd3a nombre de coups (u16).
 * Coup : +0 effets à poser (u64), +0x24 poignée de la cible, +0x28 sa partie, +0x30 ce que fait l'attaque
 * (bit 0 dégâts, bit 1 soin), +0x38 résultat (YW3_RESULT_..., 6 premiers bits), +0x40 dégâts, +0x44 soin (u16),
 * +0x48 longueur de l'enchaînement, +0x54 + 4k son détail. Détournée par le chargeur (on_hit). */
#define YW3_BATTLE_COMPUTE      0x006967c4u
/* [lu] (?, action, résultat, coup) : un coup touche sa cible ; appelle les deux suivantes. */
#define YW3_BATTLE_APPLY_HIT    0x006a6728u
/* [lu] (cible, attaquant, action, résultat, [pile] coup) */
#define YW3_BATTLE_APPLY_DAMAGE 0x006ad768u
#define YW3_BATTLE_APPLY_HEAL   0x006ac710u
/* [lu] (combattant, 0, masque des effets sur r2:r3, s0 = force, [pile] poignée de la source, sa partie,
 * durée ou -1, 1 (chaque action) / 3 (actions du porteur), intervalle ou -1, puis 7 zéros). */
#define YW3_FIGHTER_ADD_EFFECT    0x006af6a4u
/* [lu] (combattant, 0, masque des effets sur r2:r3) */
#define YW3_FIGHTER_REMOVE_EFFECT 0x006b2c24u
/* [lu] (attaque) -> sa fiche ; +0x12 (u16) : bits 3 à 6 genre, bits 7 à 10 catégorie. */
#define YW3_BATTLE_COMMAND_FIND   0x003f4a08u
/* [lu] (combattant, partie) -> fiche de la partie d'un boss, 0 si absente. */
#define YW3_FIGHTER_GET_PART      0x006b0a08u
/* [lu] (combattant, phase) -> 1 : change la phase d'un boss, et l'IA qui va avec. */
#define YW3_BOSS_SET_PHASE        0x006af0a4u
/* [lu] (*(u32 *)(*(u32 *)YW3_BOSS_PHASES_PTR + 0x10), jeu de phases) -> fiche, +8 nombre de phases (u16). */
#define YW3_BOSS_PHASES_FIND      0x007c066cu
#define YW3_BOSS_PHASES_PTR       0x00906518u

#endif /* YW3_ADDRS_USER_H */
