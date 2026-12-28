/* yw3_addrs_user.h : tes propres noms d'adresses ARM, pour les fonctions que tu identifies.
 * Contrairement à yw3_addrs.h, ce fichier n'est jamais régénéré : écris ici.
 *
 * Convention : YW3_<DOMAINE>_<NOM>, adresse en hexadécimal suffixée par u.
 *   #define YW3_BATTLE_DEAL_DAMAGE  0x00123456u  // f_00123456 : vu dans ... (comment tu l'as trouvée)
 */
#ifndef YW3_ADDRS_USER_H
#define YW3_ADDRS_USER_H

/* --- Argent --- */
/* f_00380b40 : rend l'argent du joueur dans r0. Appelée par GetMoney (YW3_EVT_GET_MONEY) et par
 * 8 autres fonctions. Lit le singleton via f_0013cf38, puis f_007ae5b0 lit [obj+4] (ou [obj+744]
 * selon le personnage joué : deux bourses). Identifiée en lisant recomp_0052.c / recomp_0038.c. */
#define YW3_PLAYER_GET_MONEY    0x00380b40u

#endif /* YW3_ADDRS_USER_H */
