// yw3_items.h : objets du jeu (identifiant de la fiche d'item_config).
//   api->item_give(YW3_ITEM_FR_RIZ_A_LA_PRUNE, 3);   api->item_count(YW3_ITEM_FR_...)
// Ne pas modifier à la main : régénérer avec data/scripts/gen_ids.py (il lit la ROM du joueur).
// Seuls des identifiants sont ici : les noms servent à écrire les macros, aucune donnée du jeu
// n'est copiée. Plusieurs entrées ont le même nom : leur macro finit alors par l'identifiant.

#ifndef YW3_ITEMS_H
#define YW3_ITEMS_H

#define YW3_ITEM_FR_RIZ_A_LA_PRUNE               0x6b85c07au /* consommable : Riz à la prune */
#define YW3_ITEM_FR_RIZ_DANS_UNE_FEUILLE         0xf28c91c0u /* consommable : Riz dans une feuille */
#define YW3_ITEM_FR_RIZ_OEUFS_SAUMON             0x858ba156u /* consommable : Riz œufs saumon */
#define YW3_ITEM_FR_RIZ_A_LA_CREVETTE            0x1bef34f5u /* consommable : Riz à la crevette */
#define YW3_ITEM_FR_SANDWICH                     0x6a47aa4du /* consommable : Sandwich */
#define YW3_ITEM_FR_PATTE_D_OURS                 0xf34efbf7u /* consommable : Patte d'ours */
#define YW3_ITEM_FR_BAGEL_AUX_MYRTILLES          0xf4233feeu /* consommable : Bagel aux myrtilles */
#define YW3_ITEM_FR_BAGUETTE                     0x8449cb61u /* consommable : Baguette */
#define YW3_ITEM_FR_PAIN_AU_CURRY                0x6d2a6e54u /* consommable : Pain au curry */
#define YW3_ITEM_FR_CLUB_SANDWICH                0x83240f78u /* consommable : Club sandwich */
#define YW3_ITEM_FR_BLABLAGEL                    0x1a2d5ec2u /* consommable : Blablagel */
#define YW3_ITEM_FR_CHEWING_GUM                  0x68011414u /* consommable : Chewing-gum */
#define YW3_ITEM_FR_BONBON_POISSEUX              0xf10845aeu /* consommable : Bonbon poisseux */
#define YW3_ITEM_FR_CHIPS_GEANTE                 0x860f7538u /* consommable : Chips géante */
#define YW3_ITEM_FR_BONBONS_AUX_FRUITS           0x186be09bu /* consommable : Bonbons aux fruits */
#define YW3_ITEM_FR_GRANITE                      0x6f6cd00du /* consommable : Granité */
#define YW3_ITEM_FR_DRAGEES_ARC_EN_CIEL          0x8162b121u /* consommable : Dragées arc-en-ciel */
#define YW3_ITEM_FR_POMME_D_AMOUR                0xf66581b7u /* consommable : Pomme d'amour */
#define YW3_ITEM_FR_LAIT                         0x69c37e23u /* consommable : Lait */
#define YW3_ITEM_FR_CAFE_AU_LAIT                 0xf0ca2f99u /* consommable : Café au lait */
#define YW3_ITEM_FR_LAIT_AUX_FRUITS              0x87cd1f0fu /* consommable : Lait aux fruits */
#define YW3_ITEM_FR_LAIT_MERVEILLEUX             0x19a98aacu /* consommable : Lait merveilleux */
#define YW3_ITEM_FR_Y_COLA                       0x6c8c68a6u /* consommable : Y-Cola */
#define YW3_ITEM_FR_THE_DE_L_AME                 0xf585391cu /* consommable : Thé de l'âme */
#define YW3_ITEM_FR_SPIRITIZER_Y                 0x8282098au /* consommable : Spiritizer Y */
#define YW3_ITEM_FR_SODIABOLO                    0x6be1acbfu /* consommable : Sodiabolo */
#define YW3_ITEM_FR_Y_COLA_MAX                   0xf2e8fd05u /* consommable : Y-Cola Max */
#define YW3_ITEM_FR_VOLTXTREME                   0x1ce69c29u /* consommable : VoltXtrême */
#define YW3_ITEM_FR_HAMBURGER                    0x6d4e0291u /* consommable : Hamburger */
#define YW3_ITEM_FR_CHEESEBURGER                 0xf447532bu /* consommable : Cheeseburger */
#define YW3_ITEM_FR_STAR_BURGER                  0x6a23c688u /* consommable : Star burger */
#define YW3_ITEM_FR_DOUBLE_BURGER                0x834063bdu /* consommable : Double burger */
#define YW3_ITEM_FR_STAR_BURGER_DELUXE           0xf32a9732u /* consommable : Star burger deluxe */
#define YW3_ITEM_FR_BURGER_MIAM                  0x1d24f61eu /* consommable : Burger Miam */
#define YW3_ITEM_FR_STAR_BURGER_SUPR             0x842da7a4u /* consommable : Star burger supr. */
#define YW3_ITEM_FR_RAMEN_MINUTE                 0x6ecad6ffu /* consommable : Ramen minute */
#define YW3_ITEM_FR_RAMEN_AU_POULET              0xf7c38745u /* consommable : Ramen au poulet */
#define YW3_ITEM_FR_RAMEN_DELUXE                 0x80c4b7d3u /* consommable : Ramen deluxe */
#define YW3_ITEM_FR_RAMEN_COMPLETS               0x1ea02270u /* consommable : Ramen complets */
#define YW3_ITEM_FR_MAKI_CONCOMBRE               0x659691c2u /* consommable : Maki concombre */
#define YW3_ITEM_FR_SUSHI_CREVETTE               0xfc9fc078u /* consommable : Sushi crevette */
#define YW3_ITEM_FR_CALIFORNIA_ROLLS             0x62fb55dbu /* consommable : California rolls */
#define YW3_ITEM_FR_SUSHI_A_L_OMELETTE           0xfbf20461u /* consommable : Sushi à l'omelette */
#define YW3_ITEM_FR_SUSHI_OEUFS_SAUMON           0x8b98f0eeu /* consommable : Sushi œufs saumon */
#define YW3_ITEM_FR_SUSHI_D_AILERON              0x8cf534f7u /* consommable : Sushi d'aileron */
#define YW3_ITEM_FR_SUSHI_D_OURSIN               0x1c4a2966u /* consommable : Sushi d'oursin */
#define YW3_ITEM_FR_SUSHI_THON_ROUGE             0x15fc654du /* consommable : Sushi thon rouge */
#define YW3_ITEM_FR_PLATEAU_DE_SUSHIS            0x6b4d19f0u /* consommable : Plateau de sushis */
#define YW3_ITEM_FR_RAVIOLIS_CHINOIS             0x6454fbf5u /* consommable : Raviolis chinois */
#define YW3_ITEM_FR_FOIE_A_L_OIGNON              0xfd5daa4fu /* consommable : Foie à l'oignon */
#define YW3_ITEM_FR_OMELETTE_AU_CRABE            0x8a5a9ad9u /* consommable : Omelette au crabe */
#define YW3_ITEM_FR_CREVETTE_AU_PIMENT           0x143e0f7au /* consommable : Crevette au piment */
#define YW3_ITEM_FR_CAROTTE                      0xd2fbcd28u /* consommable : Carotte */
#define YW3_ITEM_FR_CONCOMBRE                    0x4bf29c92u /* consommable : Concombre */
#define YW3_ITEM_FR_POUSSE_DE_BAMBOU             0x3cf5ac04u /* consommable : Pousse de bambou */
#define YW3_ITEM_FR_EPI_DE_MAIS                  0xd5960931u /* consommable : Épi de maïs */
#define YW3_ITEM_FR_AVOCAT                       0x4c9f588bu /* consommable : Avocat */
#define YW3_ITEM_FR_MANGUE_VERTE                 0x3b98681du /* consommable : Mangue verte */
#define YW3_ITEM_FR_MATSUTAKE                    0xa29139a7u /* consommable : Matsutake */
#define YW3_ITEM_FR_CUISSE_DE_POULET             0xd0bd7371u /* consommable : Cuisse de poulet */
#define YW3_ITEM_FR_COTE_DE_PORC                 0xd7d0b768u /* consommable : Côte de porc */
#define YW3_ITEM_FR_MORCEAU_DE_LARD              0x49b422cbu /* consommable : Morceau de lard */
#define YW3_ITEM_FR_LANGUE_DE_BOEUF              0x3eb3125du /* consommable : Langue de bœuf */
#define YW3_ITEM_FR_STEAK                        0x4ed9e6d2u /* consommable : Steak */
#define YW3_ITEM_FR_BOEUF_PERSILLE               0xa0d787feu /* consommable : Bœuf persillé */
#define YW3_ITEM_FR_TOURNEDOS                    0x39ded644u /* consommable : Tournedos */
#define YW3_ITEM_FR_MAQUEREAU_SECHE              0xd17f1946u /* consommable : Maquereau séché */
#define YW3_ITEM_FR_SERIOLE                      0x487648fcu /* consommable : Sériole */
#define YW3_ITEM_FR_MOULES                       0xd612dd5fu /* consommable : Moules */
#define YW3_ITEM_FR_HOMARD                       0x4f1b8ce5u /* consommable : Homard */
#define YW3_ITEM_FR_OURSIN_CRU                   0x3f71786au /* consommable : Oursin cru */
#define YW3_ITEM_FR_SAUMON_FUME                  0x381cbc73u /* consommable : Saumon fumé */
#define YW3_ITEM_FR_THON_PREMIER_CHOIX           0xa115edc9u /* consommable : Thon premier choix */
#define YW3_ITEM_FR_CURRY_DE_POULET              0xd4300fc3u /* consommable : Curry de poulet */
#define YW3_ITEM_FR_CURRY_D_AGNEAU               0x4d395e79u /* consommable : Curry d'agneau */
#define YW3_ITEM_FR_CURRY_DE_LA_MER              0x3a3e6eefu /* consommable : Curry de la mer */
#define YW3_ITEM_FR_CURRY_DU_CHEF                0xa45afb4cu /* consommable : Curry du chef */
#define YW3_ITEM_FR_CHEESECAKE                   0xd5f265f4u /* consommable : Cheesecake */
#define YW3_ITEM_FR_CUPCAKE                      0xac2edd50u /* consommable : Cupcake */
#define YW3_ITEM_FR_FRAISIER                     0x4cfb344eu /* consommable : Fraisier */
#define YW3_ITEM_FR_TARTE_AUX_CERISES            0xdb29edc6u /* consommable : Tarte aux cerises */
#define YW3_ITEM_FR_GALETTE_RIZ_SUCREE           0xd29fa1edu /* consommable : Galette riz sucrée */
#define YW3_ITEM_FR_CREPES_NAPPEES               0x3bfc04d8u /* consommable : Crêpes nappées */
#define YW3_ITEM_FR_GRANDE_COUPE_GLAC            0xa598917bu /* consommable : Grande coupe glac. */
#define YW3_ITEM_FR_BANANE_CHOCOLAT              0xbbee6423u /* consommable : Banane chocolat */
#define YW3_ITEM_FR_BEIGNET_FARCEUR              0x4b96f057u /* consommable : Beignet farceur */
#define YW3_ITEM_FR_BEIGNET_BOUFFI               0x3c91c0c1u /* consommable : Beignet bouffi */
#define YW3_ITEM_FR_BEIGNET_PSYCHIQUE            0xcce954b5u /* consommable : Beignet psychique */
#define YW3_ITEM_FR_DAIKON_A_LA_VAPEUR           0xd7b4dbadu /* consommable : Daikon à la vapeur */
#define YW3_ITEM_FR_OEUF_A_LA_COQUE              0x4ebd8a17u /* consommable : Œuf à la coque */
#define YW3_ITEM_FR_BROCHETTES_BOEUF             0x39baba81u /* consommable : Brochettes bœuf */
#define YW3_ITEM_FR_ODEN_DE_LUXE                 0xa7de2f22u /* consommable : Oden de luxe */
#define YW3_ITEM_FR_BOUILLON_DE_NOUILLES         0x4f7fe020u /* consommable : Bouillon de nouilles */
#define YW3_ITEM_FR_NOUILLES_SOBA                0xd676b19au /* consommable : Nouilles soba */
#define YW3_ITEM_FR_NOUILLES_AU_POISSON          0x3878d0b6u /* consommable : Nouilles au poisson */
#define YW3_ITEM_FR_NOUILLES_AU_CANARD           0xa61c4515u /* consommable : Nouilles au canard */
#define YW3_ITEM_FR_CHIPS                        0xdd2af6a7u /* consommable : Chips */
#define YW3_ITEM_FR_CHOUCHOUS                    0xda4732beu /* consommable : Chouchous */
#define YW3_ITEM_FR_GRIGNOTES                    0x4423a71du /* consommable : Grignotes */
#define YW3_ITEM_FR_NACHOS_AU_FROMAGE            0x3324978bu /* consommable : Nachos au fromage */
#define YW3_ITEM_FR_VITAPOPCORN                  0x434e6304u /* consommable : Vitapopcorn */
#define YW3_ITEM_FR_PETITS_POIS_NEIGE            0xad400228u /* consommable : Petits pois neige */
#define YW3_ITEM_FR_BARRE_DE_CHOCOLAT            0xdce89c90u /* consommable : Barre de chocolat */
#define YW3_ITEM_FR_BARRE_CHOCO_FRAISE           0x45e1cd2au /* consommable : Barre choco-fraise */
#define YW3_ITEM_FR_BARRE_CHOCO_MAXI             0x32e6fdbcu /* consommable : Barre choco-maxi */
#define YW3_ITEM_FR_GLACE                        0xc18c08f1u /* consommable : Glace */
#define YW3_ITEM_FR_GLACE_AUX_BAIES              0x5885594bu /* consommable : Glace aux baies */
#define YW3_ITEM_FR_GLACE_ARC_EN_CIEL            0x2f8269ddu /* consommable : Glace arc-en-ciel */
#define YW3_ITEM_FR_GLACE_SPECIALE               0xb1e6fc7eu /* consommable : Glace spéciale ☆ */
#define YW3_ITEM_FR_BEIGNET                      0xc04e62c6u /* consommable : Beignet */
#define YW3_ITEM_FR_BEIGNET_TRESSE               0x5947337cu /* consommable : Beignet tressé */
#define YW3_ITEM_FR_BEIGNET_CHOCOLAT             0x2e4003eau /* consommable : Beignet chocolat */
#define YW3_ITEM_FR_BEIGNET_COSMIQUE             0xb0249649u /* consommable : Beignet cosmique */
#define YW3_ITEM_FR_PIZZA_AU_FROMAGE             0xc208dc9fu /* consommable : Pizza au fromage */
#define YW3_ITEM_FR_PIZZA_MARGHERITA             0x2c06bdb3u /* consommable : Pizza margherita */
#define YW3_ITEM_FR_PIZZA_AIL_ET_POULET          0x5b018d25u /* consommable : Pizza ail et poulet */
#define YW3_ITEM_FR_PIZZA_AU_BACON               0xc5651886u /* consommable : Pizza au bacon */
#define YW3_ITEM_FR_PIZZA_EN_ETOILE              0xb2622810u /* consommable : Pizza en étoile */
#define YW3_ITEM_FR_HOT_DOG                      0xc3cab6a8u /* consommable : Hot-dog */
#define YW3_ITEM_FR_SANDWICH_AMERIC              0x5ac3e712u /* consommable : Sandwich améric. */
#define YW3_ITEM_FR_HOT_DOG_EPICE                0x2dc4d784u /* consommable : Hot-dog épicé */
#define YW3_ITEM_FR_TIP_TOP_DOG                  0xb3a04227u /* consommable : Tip top dog */
#define YW3_ITEM_FR_PATES_BOLOGNAISE             0xc685a02du /* consommable : Pâtes bolognaise */
#define YW3_ITEM_FR_PATES_CARBONARA              0x5f8cf197u /* consommable : Pâtes carbonara */
#define YW3_ITEM_FR_PATES_AU_PESTO               0x288bc101u /* consommable : Pâtes au pesto */
#define YW3_ITEM_FR_PATES_AUX_PALOURDES          0xb6ef54a2u /* consommable : Pâtes aux palourdes */
#define YW3_ITEM_FR_PATES_FRUITS_DE_MER          0xc1e86434u /* consommable : Pâtes fruits de mer */
#define YW3_ITEM_FR_TEMPURA_AUBERGINE            0xc747ca1au /* consommable : Tempura aubergine */
#define YW3_ITEM_FR_TEMPURA_CITROUILLE           0x5e4e9ba0u /* consommable : Tempura citrouille */
#define YW3_ITEM_FR_TEMPURA_DE_POULET            0x2949ab36u /* consommable : Tempura de poulet */
#define YW3_ITEM_FR_TEMPURA_POISSON              0xb72d3e95u /* consommable : Tempura poisson */
#define YW3_ITEM_FR_TEMPURA_CALAMAR              0xc02a0e03u /* consommable : Tempura calamar */
#define YW3_ITEM_FR_TEMPURA_D_ANGUILLE           0x59235fb9u /* consommable : Tempura d'anguille */
#define YW3_ITEM_FR_TEMPURA_GAMBAS               0x2e246f2fu /* consommable : Tempura gambas */
#define YW3_ITEM_FR_TEMPURA_DELUXE               0xbe9b72beu /* consommable : Tempura deluxe */
#define YW3_ITEM_FR_SUPER_MEGA_BARRE             0xc5017443u /* consommable : Super méga barre */
#define YW3_ITEM_FR_SUSHIS_ET_TEMPURAS           0xc4c31e74u /* consommable : Sushis et tempuras */
#define YW3_ITEM_FR_SUSHIS_ET_SUKIYAKI           0x5dca4fceu /* consommable : Sushis et sukiyaki */
#define YW3_ITEM_FR_TEMPURAS_SUKIYAKI            0x2acd7f58u /* consommable : Tempuras/sukiyaki */
#define YW3_ITEM_FR_BENTO_DE_SUKIYAKI            0xcf9f5949u /* consommable : Bento de sukiyaki */
#define YW3_ITEM_FR_SUKIYAKI_AU_POULET           0x569608f3u /* consommable : Sukiyaki au poulet */
#define YW3_ITEM_FR_SUKIYAKI_AU_BOEUF            0x21913865u /* consommable : Sukiyaki au bœuf */
#define YW3_ITEM_FR_SUKIYAKI_DE_LUXE             0xbff5adc6u /* consommable : Sukiyaki de luxe */
#define YW3_ITEM_FR_SUKIYAKI_ULTIME              0xc8f29d50u /* consommable : Sukiyaki ultime */
#define YW3_ITEM_FR_FRUIT_DEFENDU                0xc6458704u /* consommable : Fruit défendu */
#define YW3_ITEM_FR_REMEDE_INFECT                0x1429421cu /* consommable : Remède infect */
#define YW3_ITEM_FR_REMEDE_AMER                  0x8d2013a6u /* consommable : Remède amer */
#define YW3_ITEM_FR_REMEDE_PUISSANT              0xfa272330u /* consommable : Remède puissant */
#define YW3_ITEM_FR_REMEDE_MIRACLE               0x6443b693u /* consommable : Remède miracle */
#define YW3_ITEM_FR_MINI_EXPORBE                 0x8d447f63u /* consommable : Mini EXPorbe */
#define YW3_ITEM_FR_PETIT_EXPORBE                0x1320eac0u /* consommable : Petit EXPorbe */
#define YW3_ITEM_FR_EXPORBE_MOYEN                0x8a29bb7au /* consommable : EXPorbe moyen */
#define YW3_ITEM_FR_GRAND_EXPORBE                0xfd2e8becu /* consommable : Grand EXPorbe */
#define YW3_ITEM_FR_MEGA_EXPORBE                 0x634a1e4fu /* consommable : Méga EXPorbe */
#define YW3_ITEM_FR_EXPORBE_SACRE                0x144d2ed9u /* consommable : EXPorbe sacré */
#define YW3_ITEM_FR_STAMINUM                     0x17ad9672u /* consommable : Staminum */
#define YW3_ITEM_FR_STAMINUM_ALPHA               0x8ea4c7c8u /* consommable : Staminum alpha */
#define YW3_ITEM_FR_LES_COUPS_SECRETS            0x10a43eaeu /* consommable : Les coups secrets */
#define YW3_ITEM_FR_ATTAQUES_MAGIQUES            0x60ceca21u /* consommable : Attaques magiques */
#define YW3_ITEM_FR_TECHNIQUES_TIP_TOP           0x89ad6f14u /* consommable : Techniques tip-top */
#define YW3_ITEM_FR_ARTS_ANTIQUES                0x17c9fab7u /* consommable : Arts antiques */
#define YW3_ITEM_FR_SECRETS_DE_L_AME             0xfeaa5f82u /* consommable : Secrets de l'âme */
#define YW3_ITEM_FR_MYSTERES_MYSTIQ              0x8ec0ab0du /* consommable : Mystères mystiq. */
#define YW3_ITEM_FR_LA_VIE_EN_TETE               0x1bf87993u /* consommable : La vie en tête */
#define YW3_ITEM_FR_PENSEZ_KARATE                0x82f12829u /* consommable : Pensez Karaté */
#define YW3_ITEM_FR_VIVEZ_KARATE                 0xf5f618bfu /* consommable : Vivez Karaté */
#define YW3_ITEM_FR_DICO_TECH                    0x6b928d1cu /* consommable : Dico-tech */
#define YW3_ITEM_FR_TECHNI_CLOPEDIE              0x1c95bd8au /* consommable : Techni-clopédie */
#define YW3_ITEM_FR_LA_DEF_DE_A_A_Z              0x859cec30u /* consommable : La déf. de A à Z */
#define YW3_ITEM_FR_TOUT_SUR_LA_DEFENSE          0xf29bdca6u /* consommable : Tout sur la défense */
#define YW3_ITEM_FR_DOCTEUR_TIT_ANGE             0x6224c137u /* consommable : Docteur Tit'ange */
#define YW3_ITEM_FR_AU_REVOIR_TIT_ANGE           0x1523f1a1u /* consommable : Au revoir, Tit'ange */
#define YW3_ITEM_FR_PETITE_TEIGNE                0x75e47844u /* consommable : Petite teigne */
#define YW3_ITEM_FR_LA_TEIGNE_PARFAITE           0x02e348d2u /* consommable : La teigne parfaite */
#define YW3_ITEM_FR_SECOURS_MAG_7                0x9bea1968u /* consommable : Secours mag #7 */
#define YW3_ITEM_FR_SECOURS_HORS_SERIE           0xeced29feu /* consommable : Secours hors-série */
#define YW3_ITEM_FR_POUPEE_DE_FUITE              0x166ffc45u /* consommable : Poupée de fuite */
#define YW3_ITEM_FR_POUPEE_DE_FER                0x610ca016u /* consommable : Poupée de fer */
#define YW3_ITEM_FR_POUPEE_DE_BRONZE             0x11665499u /* consommable : Poupée de bronze */
#define YW3_ITEM_FR_POUPEE_D_ARGENT              0x886f0523u /* consommable : Poupée d'argent */
#define YW3_ITEM_FR_POUPEE_D_OR                  0xff6835b5u /* consommable : Poupée d'or */
#define YW3_ITEM_FR_POUPEE_DE_PLATINE            0x160b9080u /* consommable : Poupée de platine */
#define YW3_ITEM_FR_POUPEE_NOIRE                 0x8f02c13au /* consommable : Poupée noire */
#define YW3_ITEM_FR_APPAT_A_POISSONS             0xad574f4eu /* consommable : Appât à poissons */
#define YW3_ITEM_FR_MELASSE                      0x345e1ef4u /* consommable : Mélasse */
#define YW3_ITEM_FR_ESSENCE_ORIGINYAN            0x11354128u /* consommable : Essence Originyan */
#define YW3_ITEM_FR_EPEE_LEGENDAIRE              0x1a3a13a4u /* consommable : Épée légendaire */
#define YW3_ITEM_FR_EPEE_MAUDITE                 0x8333421eu /* consommable : Épée maudite */
#define YW3_ITEM_FR_EPEE_SACREE                  0x845e8607u /* consommable : Épée sacrée */
#define YW3_ITEM_FR_AME_DU_GENERAL               0xf4347288u /* consommable : Âme du général */
#define YW3_ITEM_FR_SIX_COUPS_FOUDRE             0x6a50e72bu /* consommable : Six-coups foudre */
#define YW3_ITEM_FR_ORBE_GHZ                     0x1d57d7bdu /* consommable : Orbe GHz */
#define YW3_ITEM_FR_AME_IMBATTABLE               0x63e6ab00u /* consommable : Âme imbattable */
#define YW3_ITEM_FR_LINGOT_DE_PLATINE            0x9a28735fu /* consommable : Lingot de platine */
#define YW3_ITEM_FR_CAPE_DE_BLIZZARD             0x14e19b96u /* consommable : Cape de blizzard */
#define YW3_ITEM_FR_SCEPTRE_D_AMOUR              0x74261273u /* consommable : Sceptre d'amour */
#define YW3_ITEM_FR_PINCE_DE_GLACE               0xf359b691u /* consommable : Pince de glace */
#define YW3_ITEM_FR_POIDS                        0x032122e5u /* consommable : Poids */
#define YW3_ITEM_FR_ECLAT_DEMONIAQUE             0x734bd66au /* consommable : Éclat démoniaque */
#define YW3_ITEM_FR_POUDRE_JOUVENCE              0xed2f43c9u /* consommable : Poudre jouvence */
#define YW3_ITEM_FR_ORBE_DE_DRAGON               0x9d45b746u /* consommable : Orbe de dragon */
#define YW3_ITEM_FR_SABRE_DECHAINE               0x417db4e8u /* consommable : Sabre déchaîné */
#define YW3_ITEM_FR_COSTUME_SABLE                0x367a847eu /* consommable : Costume sable */
#define YW3_ITEM_FR_EAU_D_OUTRE_MONDE            0xaf73d5c4u /* consommable : Eau d'outre-monde */
#define YW3_ITEM_FR_REVUE_MAUDITE                0xd874e552u /* consommable : Revue maudite */
#define YW3_ITEM_FR_ASSOURDISSEUR                0x48cbf8c3u /* consommable : Assourdisseur */
#define YW3_ITEM_FR_AMNESPIRATEUR                0x3fccc855u /* consommable : Amnéspirateur */
#define YW3_ITEM_FR_PERLE_DE_SIRENE              0x0951e636u /* consommable : Perle de sirène */
#define YW3_ITEM_FR_RIZ_PLEIN_D_AMOUR            0x7e56d6a0u /* consommable : Riz plein d'amour */
#define YW3_ITEM_FR_SCULPTURE_D_OURS             0x9058b78cu /* consommable : Sculpture d'ours */
#define YW3_ITEM_FR_LANTERNE_CARASSIN            0x0e3c222fu /* consommable : Lanterne carassin */
#define YW3_ITEM_FR_LANTERNE_DU_MAITRE           0x793b12b9u /* consommable : Lanterne du maître */
#define YW3_ITEM_FR_EMBLEME_D_OR                 0xe0324303u /* consommable : Emblème d'or */
#define YW3_ITEM_FR_MOULE_A_TAKOYAKI             0x97357395u /* consommable : Moule à takoyaki */
#define YW3_ITEM_FR_SABLE_DES_DUNES              0x078a6e04u /* consommable : Sable des dunes */
#define YW3_ITEM_FR_CHAPEAU_DE_PAILLE            0x708d5e92u /* consommable : Chapeau de paille */
#define YW3_ITEM_FR_STATUE_TERRE_CUITE           0x104ad777u /* consommable : Statue terre cuite */
#define YW3_ITEM_FR_HIBISCUS_ROUGE               0x674de7e1u /* consommable : Hibiscus rouge */
#define YW3_ITEM_FR_AME_TOURBILL                 0xfe44b65bu /* consommable : Âme tourbill. */
#define YW3_ITEM_FR_CLE_DE_VOUTE                 0x894386cdu /* consommable : Clé de voûte */
#define YW3_ITEM_FR_PLACARD_CONFORTABLE          0x1727136eu /* consommable : Placard confortable */
#define YW3_ITEM_FR_PERLE_PERILLEUSE             0x602023f8u /* consommable : Perle périlleuse */
#define YW3_ITEM_FR_CERAMIQ_ANCIENNE             0xf9297242u /* consommable : Céramiq. ancienne */
#define YW3_ITEM_FR_BOULE_BARBARE                0x8e2e42d4u /* consommable : Boule barbare */
#define YW3_ITEM_FR_HUILE_BAIN_PARFUMEE          0x1e915f45u /* consommable : Huile bain parfumée */
#define YW3_ITEM_FR_MAUVAISE_NOUVELLE            0x69966fd3u /* consommable : Mauvaise nouvelle */
#define YW3_ITEM_FR_ADN_DE_DINOSAURE             0x3b6784b4u /* consommable : ADN de dinosaure */
#define YW3_ITEM_FR_PRIX_MEILLEUR_JOUEUR         0xa26ed50eu /* consommable : Prix meilleur joueur */
#define YW3_ITEM_FR_ESSENCE_MALEFIQUE            0x4c60b422u /* consommable : Essence maléfique */
#define YW3_ITEM_FR_VERMICELLES_COLORES          0xd569e598u /* consommable : Vermicelles colorés */
#define YW3_ITEM_FR_PIECE_ROUGE                  0x9a89bf7cu /* consommable : Pièce rouge */
#define YW3_ITEM_FR_PIECE_JAUNE                  0x0380eec6u /* consommable : Pièce jaune */
#define YW3_ITEM_FR_PIECE_ORANGE                 0x7487de50u /* consommable : Pièce orange */
#define YW3_ITEM_FR_PIECE_ROSE                   0xeae34bf3u /* consommable : Pièce rose */
#define YW3_ITEM_FR_PIECE_VERTE                  0x9de47b65u /* consommable : Pièce verte */
#define YW3_ITEM_FR_PIECE_BLEUE                  0x04ed2adfu /* consommable : Pièce bleue */
#define YW3_ITEM_FR_PIECE_MAUVE                  0x73ea1a49u /* consommable : Pièce mauve */
#define YW3_ITEM_FR_PIECE_BLEU_CIEL              0xe35507d8u /* consommable : Pièce bleu ciel */
#define YW3_ITEM_FR_PIECE_1_ETOILE               0x2235d819u /* consommable : Pièce 1 étoile */
#define YW3_ITEM_FR_PIECE_5_ETOILES              0xcb567d2cu /* consommable : Pièce 5 étoiles */
#define YW3_ITEM_FR_PIECE_SPECIALE               0x5be960bdu /* consommable : Pièce spéciale */
#define YW3_ITEM_FR_PIECE_MYSTERE_YO             0x2cee502bu /* consommable : Pièce mystère (Yo) */
#define YW3_ITEM_FR_PIECE_MYSTERE_KAI            0x4c29d9ceu /* consommable : Pièce mystère (Kai) */
#define YW3_ITEM_FR_PIEC_MYSTERE_ONI             0x3b2ee958u /* consommable : Pièc. mystère (Oni) */
#define YW3_ITEM_FR_PIECE_A_SUSHI                0xd5208874u /* consommable : Pièce à sushi */
#define YW3_ITEM_FR_PIECE_A_TEMPURA              0x4b441dd7u /* consommable : Pièce à tempura */
#define YW3_ITEM_FR_PIECE_TORNADE                0x3c432d41u /* consommable : Pièce tornade */
#define YW3_ITEM_FR_PIECE_ERRANTE                0xa54a7cfbu /* consommable : Pièce errante */
#define YW3_ITEM_FR_PIECE_OXYDEE                 0xd24d4c6du /* consommable : Pièce oxydée */
#define YW3_ITEM_FR_PIECE_FRISSON_FLEUR          0x35f5616au /* consommable : Pièce frisson (fleur) */
#define YW3_ITEM_FR_PIECE_FRISS_OISEAU           0x67048a0du /* consommable : Pièce friss. (oiseau) */
#define YW3_ITEM_FR_PIECE_FRISSON_VENT           0x1003ba9bu /* consommable : Pièce frisson (vent) */
#define YW3_ITEM_FR_PIECE_FRISSON_LUNE           0x890aeb21u /* consommable : Pièce frisson (lune) */
#define YW3_ITEM_FR_PIECE_FRISSON_CIEL           0x5f422c5cu /* consommable : Pièce frisson (ciel) */
#define YW3_ITEM_FR_DOUCE_PIECE                  0xfe0ddbb7u /* consommable : Douce pièce */
#define YW3_ITEM_FR_PIEC_REV_COURAGE             0x60694e14u /* consommable : Pièc. rêv. (courage) */
#define YW3_ITEM_FR_PIEC_REVE_LUMIERE            0x176e7e82u /* consommable : Pièc. rêve (lumière) */
#define YW3_ITEM_FR_PIEC_REVE_PLATINE            0x8e672f38u /* consommable : Pièc. rêve (platine) */
#define YW3_ITEM_FR_PIEC_REV_RICHESSE            0xf9601faeu /* consommable : Pièc. rêv. (richesse) */
#define YW3_ITEM_FR_PIECE_REVE_PCESSE            0x69df023fu /* consommable : Pièce rêve (Pcesse) */
#define YW3_ITEM_FR_PIEC_REV_SAGESSE             0x1ed832a9u /* consommable : Pièc. rêv. (sagesse) */
#define YW3_ITEM_FR_PIECE_REVE_FIERTE            0x7e1fbb4cu /* consommable : Pièce rêve (fierté) */
#define YW3_ITEM_FR_PIECE_REVE_NOBL              0x09188bdau /* consommable : Pièce rêve (nobl.) */
#define YW3_ITEM_FR_PIECE_DE_REVE_G1             0x9011da60u /* consommable : Pièce de rêve (G1) */
#define YW3_ITEM_FR_PIECE_DE_REVE_G2             0xe716eaf6u /* consommable : Pièce de rêve (G2) */
#define YW3_ITEM_FR_PIECE_DE_REVE_G3             0x79727f55u /* consommable : Pièce de rêve (G3) */
#define YW3_ITEM_FR_PIECE_DE_REVE_G4             0x0e754fc3u /* consommable : Pièce de rêve (G4) */
#define YW3_ITEM_FR_PIECE_DE_2E_RATION           0xe07b2eefu /* consommable : Pièce de 2e ration */
#define YW3_ITEM_FR_PIECE_GASTRONOMIQ            0x3633e992u /* consommable : Pièce gastronomiq. */
#define YW3_ITEM_FR_PIECE_SOUVENIR_L             0x70c4337eu /* consommable : Pièce-souvenir (L) */
#define YW3_ITEM_FR_PIECE_SOUVENIR_F             0x07c303e8u /* consommable : Pièce-souvenir (F) */
#define YW3_ITEM_FR_PIECE_SOUVENIR_S             0x315e2d8bu /* consommable : Pièce-souvenir (S) */
#define YW3_ITEM_FR_PIECE_SOUVENIR_K             0x46591d1du /* consommable : Pièce-souvenir (K) */
#define YW3_ITEM_FR_PIECE_RADIEUSE               0xdf504ca7u /* consommable : Pièce radieuse */
#define YW3_ITEM_FR_PIECE_EXCELLENCE             0xa8577c31u /* consommable : Pièce Excellence */
#define YW3_ITEM_FR_PIECE_RESPLENDISS            0x4134d904u /* consommable : Pièce resplendiss. */
#define YW3_ITEM_FR_PIEC_MARMITE_EN_FER          0xd83d88beu /* consommable : Pièc. marmite en fer */
#define YW3_ITEM_FR_PIECE_FANCY_THAT             0xaf3ab828u /* consommable : Pièce Fancy That! */
#define YW3_ITEM_FR_PIECE_NOIRE                  0x3f85a5b9u /* consommable : Pièce noire */
#define YW3_ITEM_FR_PIECE_NOIR_DE_JAIS           0x4882952fu /* consommable : Pièce noir de jais */
#define YW3_ITEM_FR_PIECE_DEMONIAQUE             0x28451ccau /* consommable : Pièce démoniaque */
#define YW3_ITEM_FR_PIECE_DES_ABYSSES            0xc64b7de6u /* consommable : Pièce des abysses */
#define YW3_ITEM_FR_PIECE_SCELLEE                0xb14c4d70u /* consommable : Pièce scellée */
#define YW3_ITEM_FR_PIECE_D_EMBLEME              0x2f28d8d3u /* consommable : Pièce d'emblème */
#define YW3_ITEM_FR_PIECE_DE_TRESOR              0x582fe845u /* consommable : Pièce de trésor */
#define YW3_ITEM_FR_PIECE_LEGENDAIRE             0xc126b9ffu /* consommable : Pièce légendaire */
#define YW3_ITEM_FR_PIECE_DE_FESTIN              0x837a2ff2u /* consommable : Pièce de festin */
#define YW3_ITEM_FR_PIECE_SUPER_ROUGE            0xb6218969u /* consommable : Pièce super rouge */
#define YW3_ITEM_FR_PIECE_SUPER_JAUNE            0x269e94f8u /* consommable : Pièce super jaune */
#define YW3_ITEM_FR_PIEC_SUPER_ORANGE            0x5199a46eu /* consommable : Pièc. super orange */
#define YW3_ITEM_FR_PIECE_SUPER_ROSE             0x03684f09u /* consommable : Pièce super rose */
#define YW3_ITEM_FR_PIECE_SUPER_VERTE            0x746f7f9fu /* consommable : Pièce super verte */
#define YW3_ITEM_FR_PIECE_SUPER_BLEUE            0xed662e25u /* consommable : Pièce super bleue */
#define YW3_ITEM_FR_PIECE_SUPER_MAUVE            0x9a611eb3u /* consommable : Pièce super mauve */
#define YW3_ITEM_FR_PIEC_SUPER_BLEU_CIEL         0x04058b10u /* consommable : Pièc. super bleu ciel */
#define YW3_ITEM_FR_PIECE_ULTRA_ROUGE            0x7302bb86u /* consommable : Pièce ultra rouge */
#define YW3_ITEM_FR_PIECE_ULTRA_JAUNE            0xea0bea3cu /* consommable : Pièce ultra jaune */
#define YW3_ITEM_FR_PIECE_ULTRA_ORANGE           0x9d0cdaaau /* consommable : Pièce ultra orange */
#define YW3_ITEM_FR_PIECE_ULTRA_ROSE             0x0db3c73bu /* consommable : Pièce ultra rose */
#define YW3_ITEM_FR_PIECE_ULTRA_VERTE            0x7ab4f7adu /* consommable : Pièce ultra verte */
#define YW3_ITEM_FR_PIECE_ULTRA_BLEUE            0x1a737e48u /* consommable : Pièce ultra bleue */
#define YW3_ITEM_FR_PIECE_ULTRA_MAUVE            0x6d744edeu /* consommable : Pièce ultra mauve */
#define YW3_ITEM_FR_PIECE_ULTRA_BLEU_CIEL        0xf47d1f64u /* consommable : Pièce ultra bleu ciel */
#define YW3_ITEM_FR_ECLAT_PIECE_1_ETOILE         0x86e798a0u /* consommable : Éclat pièce 1 étoile */
#define YW3_ITEM_FR_ECLAT_PIECE_5_ETOILES        0xe6201145u /* consommable : Éclat pièce 5 étoiles */
#define YW3_ITEM_FR_ECLAT_PIECE_SPECIALE         0x912721d3u /* consommable : Éclat pièce spéciale */
#define YW3_ITEM_FR_ETOILE_DANSANTE              0xac952579u /* consommable : Étoile dansante */
#define YW3_ITEM_FR_BILLET_DE_LOTERIE            0x359c74c3u /* consommable : Billet de loterie */
#define YW3_ITEM_FR_CARTE_CAD_MUSIQUE            0x429b4455u /* consommable : Carte cad. musique */
#define YW3_ITEM_FR_FRAGMENT_EFFRAYANT           0x663271beu /* consommable : Fragment effrayant */
#define YW3_ITEM_FR_GLOBE_DE_PORTAIL             0x46452d56u /* consommable : Globe de portail */
#define YW3_ITEM_FR_AMANITE_INSOLITE             0x883c1092u /* consommable : Amanite insolite */
#define YW3_ITEM_FR_CLICHE_DE_POPSTAR            0xba0a7210u /* consommable : Cliché de popstar */
#define YW3_ITEM_FR_DECHETS                      0x230323aau /* consommable : Déchets */
#define YW3_ITEM_FR_TICKET_CHAMPISTIVAL          0x082e7069u /* consommable : Ticket Champistival */
#define YW3_ITEM_FR_PASS_ULTIME                  0x7f2940ffu /* consommable : Pass ultime */
#define YW3_ITEM_FR_PASS_PLATINE                 0xe14dd55cu /* consommable : Pass platine */
#define YW3_ITEM_FR_PASS_ECLATANT                0x964ae5cau /* consommable : Pass éclatant */
#define YW3_ITEM_FR_PASS_DORE                    0x0f43b470u /* consommable : Pass doré */
#define YW3_ITEM_FR_PASS_DE_BARATINA             0x784484e6u /* consommable : Pass de Baratina */
#define YW3_ITEM_FR_PASS_D_INSTITOURS            0xe8fb9977u /* consommable : Pass d'Institours */
#define YW3_ITEM_FR_PASS_MEGALOPAUL              0x9ffca9e1u /* consommable : Pass Mégalopaul */
#define YW3_ITEM_FR_PASS_ARISTOCORNIOT           0xcd0d4286u /* consommable : Pass Aristocorniot */
#define YW3_ITEM_FR_INVIT_TEMPURA_SUSHI          0x5404133cu /* consommable : Invit. Tempura Sushi */
#define YW3_ITEM_FR_INVIT_SUKIYAKI_SUSHI         0xca60869fu /* consommable : Invit. Sukiyaki Sushi */
#define YW3_ITEM_FR_INVIT_SUK_TEMPURA            0xbd67b609u /* consommable : Invit. Suk. Tempura */
#define YW3_ITEM_FR_BOITE_ROUGE                  0x47874761u /* consommable : Boîte rouge */
#define YW3_ITEM_FR_PLACE_DE_CIRQUE              0xf1e0a836u /* consommable : Place de cirque */
#define YW3_ITEM_FR_MANGUE_VERTE_5369D725        0x5369d725u /* consommable : Mangue verte */
#define YW3_ITEM_FR_GROSSE_BUCHE                 0xf856e41du /* consommable : Grosse bûche */
#define YW3_ITEM_FR_BRANCHE_SOLIDE               0x8f51d48bu /* consommable : Branche solide */
#define YW3_ITEM_FR_RAMEAU_RIGIDE                0x16588531u /* consommable : Rameau rigide */
#define YW3_ITEM_FR_POSTER_DE_L_AGENCE           0x615fb5a7u /* consommable : Poster de l'agence */
#define YW3_ITEM_FR_PIERRE_TOMBALE               0xc3d6cab4u /* consommable : Pierre tombale */
#define YW3_ITEM_FR_PIERRE_SOUVERAINE            0xb4d1fa22u /* consommable : Pierre souveraine */
#define YW3_ITEM_FR_PIERRE_DE_PANDORE            0xd41673c7u /* consommable : Pierre de Pandore */
#define YW3_ITEM_FR_PIERRE_AMUSANTE              0xa3114351u /* consommable : Pierre amusante */
#define YW3_ITEM_FR_PIERRE_DE_REFUGE             0x3a1812ebu /* consommable : Pierre de refuge */
#define YW3_ITEM_FR_PIERRE_FOSSOYEUR             0x4d1f227du /* consommable : Pierre fossoyeur */
#define YW3_ITEM_FR_PIERRE_PROPHETIE             0x7559842cu /* consommable : Pierre prophétie */
#define YW3_ITEM_FR_PIERRE_DESTRUCTION           0x025eb4bau /* consommable : Pierre destruction */
#define YW3_ITEM_FR_PIERRE_S                     0xd37bb7deu /* consommable : Pierre S */
#define YW3_ITEM_FR_PIER_DEMON_D_ACIER           0xa47c8748u /* consommable : Pier. démon d'acier */
#define YW3_ITEM_FR_PIERRE_RENAISSANCE           0x9c3a2119u /* consommable : Pierre renaissance */
#define YW3_ITEM_FR_PIERRE_D_AVARICE             0xeb3d118fu /* consommable : Pierre d'avarice */
#define YW3_ITEM_FR_PIERRE_DE_STUPIDITE          0x72344035u /* consommable : Pierre de stupidité */
#define YW3_ITEM_FR_PIERRE_ORNEE                 0x053370a3u /* consommable : Pierre ornée */
#define YW3_ITEM_FR_PIERRE_DE_SANG               0x958c6d32u /* consommable : Pierre de sang */
#define YW3_ITEM_FR_PIERRE_DES_ABYSSES           0xe28b5da4u /* consommable : Pierre des abysses */
#define YW3_ITEM_FR_PIERRE_LEGENDAIRE            0x824cd441u /* consommable : Pierre légendaire */
#define YW3_ITEM_FR_PIERRE_PREC_CACHEE           0xf54be4d7u /* consommable : Pierre préc. cachée */
#define YW3_ITEM_FR_ECLAT_S_1                    0x3d75d6f2u /* consommable : Éclat S 1 ∞ */
#define YW3_ITEM_FR_ECLAT_S_2                    0x4a72e664u /* consommable : Éclat S 2 ∞ */
#define YW3_ITEM_FR_ECLAT_DU_PHENIX_1            0x6c42b56du /* consommable : Éclat du phénix 1 ∞ */
#define YW3_ITEM_FR_ECLAT_DU_PHENIX_2            0x1b4585fbu /* consommable : Éclat du phénix 2 ∞ */
#define YW3_ITEM_FR_ECLAT_AVARE_1                0x85211058u /* consommable : Éclat avare 1 ∞ */
#define YW3_ITEM_FR_ECLAT_AVARE_2                0xf22620ceu /* consommable : Éclat avare 2 ∞ */
#define YW3_ITEM_FR_ECLAT_STUPIDE_1              0x6b2f7174u /* consommable : Éclat stupide 1 ∞ */
#define YW3_ITEM_FR_ECLAT_STUPIDE_2              0x1c2841e2u /* consommable : Éclat stupide 2 ∞ */
#define YW3_ITEM_FR_ECLAT_ORNE_1                 0x8c975c73u /* consommable : Éclat orné 1 ∞ */
#define YW3_ITEM_FR_ECLAT_ORNE_2                 0xfb906ce5u /* consommable : Éclat orné 2 ∞ */
#define YW3_ITEM_FR_ETIQUETTE_DE_BONTE           0xdacdfbf5u /* consommable : Étiquette de bonté */
#define YW3_ITEM_FR_ETIQUETTE_NOVATRICE          0xadcacb63u /* consommable : Étiquette novatrice */
#define YW3_ITEM_FR_ETIQUETTE_ANCIENNE           0x9b57e500u /* consommable : Étiquette ancienne */
#define YW3_ITEM_FR_ETIQUETTE_2_0                0xec50d596u /* consommable : Étiquette 2.0 */
#define YW3_ITEM_FR_CIGALE_VERTE                 0xd03e27feu /* créature : Cigale verte */
#define YW3_ITEM_FR_CIGALE_VERTE_6882409B        0x6882409bu /* créature : Cigale verte★ */
#define YW3_ITEM_FR_CIGALE_MARRON                0x49377644u /* créature : Cigale marron */
#define YW3_ITEM_FR_CIGALE_MARRON_F18B1121       0xf18b1121u /* créature : Cigale marron★ */
#define YW3_ITEM_FR_GROSSE_CIGALE                0x6577e19eu /* créature : Grosse cigale */
#define YW3_ITEM_FR_GROSSE_CIGALE_DDCB86FB       0xddcb86fbu /* créature : Grosse cigale★ */
#define YW3_ITEM_FR_CIGALE_D_AFRIQUE             0xfc7eb024u /* créature : Cigale d'Afrique */
#define YW3_ITEM_FR_CIGALE_D_AFRIQUE_44C2D741    0x44c2d741u /* créature : Cigale d'Afrique★ */
#define YW3_ITEM_FR_CIGALE_DU_SOIR               0x3e3046d2u /* créature : Cigale du soir */
#define YW3_ITEM_FR_CIGALE_DU_SOIR_868C21B7      0x868c21b7u /* créature : Cigale du soir★ */
#define YW3_ITEM_FR_CIGALE_D_ASIE                0x8b7980b2u /* créature : Cigale d'Asie */
#define YW3_ITEM_FR_CIGALE_D_ASIE_33C5E7D7       0x33c5e7d7u /* créature : Cigale d'Asie★ */
#define YW3_ITEM_FR_LUCANE                       0x4e5ab25du /* créature : Lucane */
#define YW3_ITEM_FR_LUCANE_F6E6D538              0xf6e6d538u /* créature : Lucane★ */
#define YW3_ITEM_FR_LUCANE_CERF_VOLANT           0x332d4618u /* créature : Lucane cerf-volant */
#define YW3_ITEM_FR_LUCANE_CERF_VOL              0x8b91217du /* créature : Lucane cerf-vol.★ */
#define YW3_ITEM_FR_LUCANE_DU_JAPON              0x151d1511u /* créature : Lucane du Japon */
#define YW3_ITEM_FR_LUCANE_DU_JAPON_ADA17274     0xada17274u /* créature : Lucane du Japon★ */
#define YW3_ITEM_FR_PETITE_BICHE                 0xd753e3e7u /* créature : Petite biche */
#define YW3_ITEM_FR_PETITE_BICHE_6FEF8482        0x6fef8482u /* créature : Petite biche★ */
#define YW3_ITEM_FR_SCARABEE_RHINO               0xa054d371u /* créature : Scarabée rhino. */
#define YW3_ITEM_FR_SCARAB_RHINO                 0x18e8b414u /* créature : Scarab. rhino.★ */
#define YW3_ITEM_FR_PHALENE_BLANCHE              0x8c1444abu /* créature : Phalène blanche */
#define YW3_ITEM_FR_PHALENE_BLANCHE_34A823CE     0x34a823ceu /* créature : Phalène blanche★ */
#define YW3_ITEM_FR_MACHAON                      0xc92516bfu /* créature : Machaon */
#define YW3_ITEM_FR_MACHAON_719971DA             0x719971dau /* créature : Machaon★ */
#define YW3_ITEM_FR_PAPILLON_PAON                0x7b0114c6u /* créature : Papillon paon */
#define YW3_ITEM_FR_PAPILLON_PAON_C3BD73A3       0xc3bd73a3u /* créature : Papillon paon★ */
#define YW3_ITEM_FR_PAPILLON_MAUVE               0x2046b38au /* créature : Papillon mauve */
#define YW3_ITEM_FR_PAPILLON_MAUVE_98FAD4EF      0x98fad4efu /* créature : Papillon mauve★ */
#define YW3_ITEM_FR_LIBELLULE_LYDIENNE           0xda4ee32du /* créature : Libellule lydienne */
#define YW3_ITEM_FR_LIBELLULE_LYDIENNE_62F28448  0x62f28448u /* créature : Libellule lydienne★ */
#define YW3_ITEM_FR_ANAX_EMPEREUR                0xad49d3bbu /* créature : Anax empereur */
#define YW3_ITEM_FR_ANAX_EMPEREUR_15F5B4DE       0x15f5b4deu /* créature : Anax empereur★ */
#define YW3_ITEM_FR_LIBELLULE_GEANTE             0xb0f9ae1bu /* créature : Libellule géante */
#define YW3_ITEM_FR_LIBELLULE_GEANTE_0845C97E    0x0845c97eu /* créature : Libellule géante★ */
#define YW3_ITEM_FR_LUCIOLE                      0xbe222629u /* créature : Luciole */
#define YW3_ITEM_FR_LUCIOLE_069E414C             0x069e414cu /* créature : Luciole★ */
#define YW3_ITEM_FR_COCCINELLE                   0xb94fe230u /* créature : Coccinelle */
#define YW3_ITEM_FR_COCCINELLE_01F38555          0x01f38555u /* créature : Coccinelle★ */
#define YW3_ITEM_FR_CRIQUET                      0x395d82cbu /* créature : Criquet */
#define YW3_ITEM_FR_CRIQUET_81E1E5AE             0x81e1e5aeu /* créature : Criquet★ */
#define YW3_ITEM_FR_CRIQUET_DU_RIZ               0x5741831cu /* créature : Criquet du riz */
#define YW3_ITEM_FR_CRIQUET_DU_RIZ_EFFDE479      0xeffde479u /* créature : Criquet du riz★ */
#define YW3_ITEM_FR_SAUTERELLE                   0xdee5afccu /* créature : Sauterelle */
#define YW3_ITEM_FR_SAUTERELLE_6659C8A9          0x6659c8a9u /* créature : Sauterelle★ */
#define YW3_ITEM_FR_GRILLON                      0x9262b1f3u /* créature : Grillon */
#define YW3_ITEM_FR_GRILLON_2ADED696             0x2aded696u /* créature : Grillon★ */
#define YW3_ITEM_FR_GRILLON_DU_JAPON             0x7c6cd0dfu /* créature : Grillon du Japon */
#define YW3_ITEM_FR_GRILLON_DU_JAPON_C4D0B7BA    0xc4d0b7bau /* créature : Grillon du Japon★ */
#define YW3_ITEM_FR_SAUTERELLE_VERTE             0x0c062450u /* créature : Sauterelle verte */
#define YW3_ITEM_FR_SAUTERELLE_VERTE_B4BA4335    0xb4ba4335u /* créature : Sauterelle verte★ */
#define YW3_ITEM_FR_MANTE_D_ASIE                 0x5d3147cfu /* créature : Mante d'Asie */
#define YW3_ITEM_FR_MANTE_D_ASIE_E58D20AA        0xe58d20aau /* créature : Mante d'Asie★ */
#define YW3_ITEM_FR_MANTE_RELIGIEUSE             0xa9e29f5au /* créature : Mante religieuse */
#define YW3_ITEM_FR_MANTE_RELIGIEUSE_115EF83F    0x115ef83fu /* créature : Mante religieuse★ */
#define YW3_ITEM_FR_LONGICORNE                   0x502c4705u /* créature : Longicorne */
#define YW3_ITEM_FR_LONGICORNE_E8902060          0xe8902060u /* créature : Longicorne★ */
#define YW3_ITEM_FR_PHASME                       0xcd8e5a5eu /* créature : Phasme */
#define YW3_ITEM_FR_PHASME_75323D3B              0x75323d3bu /* créature : Phasme★ */
#define YW3_ITEM_FR_COURTILIERE                  0xdd232734u /* créature : Courtilière */
#define YW3_ITEM_FR_COURTILIERE_659F4051         0x659f4051u /* créature : Courtilière★ */
#define YW3_ITEM_FR_CLOPORTE                     0x9bd4fdd8u /* créature : Cloporte */
#define YW3_ITEM_FR_CLOPORTE_23689ABD            0x23689abdu /* créature : Cloporte★ */
#define YW3_ITEM_FR_CETOINE                      0x272b7793u /* créature : Cétoine */
#define YW3_ITEM_FR_CETOINE_9F9710F6             0x9f9710f6u /* créature : Cétoine★ */
#define YW3_ITEM_FR_SCARABEE_COMMUN              0xe5658165u /* créature : Scarabée commun */
#define YW3_ITEM_FR_SCARAB_COMMUN                0x5dd9e600u /* créature : Scarab. commun★ */
#define YW3_ITEM_FR_SCARABEE_DU_JAPON            0x950f75eau /* créature : Scarabée du Japon */
#define YW3_ITEM_FR_SCARAB_DU_JAPON              0x2db3128fu /* créature : Scarab. du Japon★ */
#define YW3_ITEM_FR_PUNAISE                      0xe208457cu /* créature : Punaise */
#define YW3_ITEM_FR_PUNAISE_5AB42219             0x5ab42219u /* créature : Punaise★ */
#define YW3_ITEM_FR_DYTIQUE                      0xf5c8fc0fu /* créature : Dytique */
#define YW3_ITEM_FR_DYTIQUE_4D749B6A             0x4d749b6au /* créature : Dytique★ */
#define YW3_ITEM_FR_PUNAISE_D_EAU                0xb452e2fau /* créature : Punaise d'eau */
#define YW3_ITEM_FR_PUNAISE_D_EAU_0CEE859F       0x0cee859fu /* créature : Punaise d'eau★ */
#define YW3_ITEM_FR_BUPRESTE                     0x0b6be049u /* créature : Bupreste */
#define YW3_ITEM_FR_BUPRESTE_B3D7872C            0xb3d7872cu /* créature : Bupreste★ */
#define YW3_ITEM_FR_LEZARD_DU_JAPON              0xecd3cd4eu /* créature : Lézard du Japon */
#define YW3_ITEM_FR_LEZARD_DU_JAPON_546FAA2B     0x546faa2bu /* créature : Lézard du Japon★ */
#define YW3_ITEM_FR_LEZARD                       0xaa2417a2u /* créature : Lézard */
#define YW3_ITEM_FR_LEZARD_129870C7              0x129870c7u /* créature : Lézard★ */
#define YW3_ITEM_FR_TRITON_CYNOPS                0x82cfcc99u /* créature : Triton cynops */
#define YW3_ITEM_FR_TRITON_CYNOPS_3A73ABFC       0x3a73abfcu /* créature : Triton cynops★ */
#define YW3_ITEM_FR_CREVETTE_A_BOUCLIER          0x5a5c83d6u /* créature : Crevette à bouclier */
#define YW3_ITEM_FR_CREV_A_BOUCLIER              0xe2e0e4b3u /* créature : Crev. à bouclier★ */
#define YW3_ITEM_FR_LIMNEE                       0x2a367759u /* créature : Limnée */
#define YW3_ITEM_FR_LIMNEE_928A103C              0x928a103cu /* créature : Limnée★ */
#define YW3_ITEM_FR_ESCARGOT_POMME               0x442a768eu /* créature : Escargot-pomme */
#define YW3_ITEM_FR_ESCARGOT_POMME_FC9611EB      0xfc9611ebu /* créature : Escargot-pomme★ */
#define YW3_ITEM_FR_ESCARGOT                     0xc7fe9e8du /* créature : Escargot */
#define YW3_ITEM_FR_ESCARGOT_7F42F9E8            0x7f42f9e8u /* créature : Escargot★ */
#define YW3_ITEM_FR_GRENOUILLE_ARBOR             0xce48d2a6u /* créature : Grenouille arbor. */
#define YW3_ITEM_FR_GRENOUILLE_ARBOR_76F4B5C3    0x76f4b5c3u /* créature : Grenouille arbor.★ */
#define YW3_ITEM_FR_CRAPAUD                      0xfb13743du /* créature : Crapaud */
#define YW3_ITEM_FR_CRAPAUD_43AF1358             0x43af1358u /* créature : Crapaud★ */
#define YW3_ITEM_FR_LIBELLULE_ROUGE              0xd4956b1fu /* créature : Libellule rouge */
#define YW3_ITEM_FR_LIBELLULE_ROUGE_6C290C7A     0x6c290c7au /* créature : Libellule rouge★ */
#define YW3_ITEM_FR_GERRIS                       0xa3925b89u /* créature : Gerris */
#define YW3_ITEM_FR_GERRIS_1B2E3CEC              0x1b2e3cecu /* créature : Gerris★ */
#define YW3_ITEM_FR_CHARANCON                    0xf163b0eeu /* créature : Charançon */
#define YW3_ITEM_FR_CHARANCON_49DFD78B           0x49dfd78bu /* créature : Charançon★ */
#define YW3_ITEM_FR_GYRIN                        0x86648078u /* créature : Gyrin */
#define YW3_ITEM_FR_GYRIN_3ED8E71D               0x3ed8e71du /* créature : Gyrin★ */
#define YW3_ITEM_FR_LARVE_DE_LIBELLULE           0x1f6dd1c2u /* créature : Larve de libellule */
#define YW3_ITEM_FR_LARVE_DE_LIBELLULE_A7D1B6A7  0xa7d1b6a7u /* créature : Larve de libellule★ */
#define YW3_ITEM_FR_NEPE                         0x686ae154u /* créature : Nèpe */
#define YW3_ITEM_FR_NEPE_D0D68631                0xd0d68631u /* créature : Nèpe★ */
#define YW3_ITEM_FR_CICINDELE                    0xf60e74f7u /* créature : Cicindèle */
#define YW3_ITEM_FR_CICINDELE_4EB21392           0x4eb21392u /* créature : Cicindèle★ */
#define YW3_ITEM_FR_SPHINX                       0x81094461u /* créature : Sphinx */
#define YW3_ITEM_FR_SPHINX_39B52304              0x39b52304u /* créature : Sphinx★ */
#define YW3_ITEM_FR_DEMOISELLE                   0x180015dbu /* créature : Demoiselle */
#define YW3_ITEM_FR_DEMOISELLE_A0BC72BE          0xa0bc72beu /* créature : Demoiselle★ */
#define YW3_ITEM_FR_TAUPIN                       0x6f07254du /* créature : Taupin */
#define YW3_ITEM_FR_TAUPIN_D7BB4228              0xd7bb4228u /* créature : Taupin★ */
#define YW3_ITEM_FR_TORTUE                       0xd1fc4dc9u /* créature : Tortue */
#define YW3_ITEM_FR_TORTUE_69402AAC              0x69402aacu /* créature : Tortue★ */
#define YW3_ITEM_FR_TORTUE_MOLLE                 0xc63cf4bau /* créature : Tortue molle */
#define YW3_ITEM_FR_TORTUE_MOLLE_7E8093DF        0x7e8093dfu /* créature : Tortue molle★ */
#define YW3_ITEM_FR_CRABE                        0x0dc44e67u /* créature : Crabe */
#define YW3_ITEM_FR_CRABE_B5782902               0xb5782902u /* créature : Crabe★ */
#define YW3_ITEM_FR_ECREVISSE                    0x94cd1fddu /* créature : Écrevisse */
#define YW3_ITEM_FR_ECREVISSE_2C7178B8           0x2c7178b8u /* créature : Écrevisse★ */
#define YW3_ITEM_FR_HOMARD_7DAEBAE8              0x7daebae8u /* créature : Homard */
#define YW3_ITEM_FR_HOMARD_C512DD8D              0xc512dd8du /* créature : Homard★ */
#define YW3_ITEM_FR_CREVETTE                     0xc5fa7c42u /* créature : Crevette */
#define YW3_ITEM_FR_CREVETTE_7D461B27            0x7d461b27u /* créature : Crevette★ */
#define YW3_ITEM_FR_ETOILE_DE_MER                0xb2fd4cd4u /* créature : Étoile de mer */
#define YW3_ITEM_FR_ETOILE_DE_MER_0A412BB1       0x0a412bb1u /* créature : Étoile de mer★ */
#define YW3_ITEM_FR_HIPPOCAMPE                   0x14df7f26u /* créature : Hippocampe */
#define YW3_ITEM_FR_HIPPOCAMPE_AC631843          0xac631843u /* créature : Hippocampe★ */
#define YW3_ITEM_FR_CARPE                        0xa196b946u /* créature : Carpe */
#define YW3_ITEM_FR_CARPE_192ADE23               0x192ade23u /* créature : Carpe★ */
#define YW3_ITEM_FR_AYU                          0xd69189d0u /* créature : Ayu */
#define YW3_ITEM_FR_AYU_6E2DEEB5                 0x6e2deeb5u /* créature : Ayu★ */
#define YW3_ITEM_FR_MULET                        0x2c99d977u /* créature : Mulet */
#define YW3_ITEM_FR_MULET_9425BE12               0x9425be12u /* créature : Mulet★ */
#define YW3_ITEM_FR_SAUMON_DU_JAPON              0x93a0dbc4u /* créature : Saumon du Japon */
#define YW3_ITEM_FR_SAUM_DU_JAPON                0x2b1cbca1u /* créature : Saum. du Japon★ */
#define YW3_ITEM_FR_CARPE_KOI                    0xb13bc42cu /* créature : Carpe koï */
#define YW3_ITEM_FR_CARPE_KOI_0987A349           0x0987a349u /* créature : Carpe koï★ */
#define YW3_ITEM_FR_PERCHE_NOIRE                 0x48f51c73u /* créature : Perche noire */
#define YW3_ITEM_FR_PERCHE_NOIRE_F0497B16        0xf0497b16u /* créature : Perche noire★ */
#define YW3_ITEM_FR_SAUMON                       0x7ac37ef1u /* créature : Saumon */
#define YW3_ITEM_FR_SAUMON_C27F1994              0xc27f1994u /* créature : Saumon★ */
#define YW3_ITEM_FR_HUCHON_GEANT                 0x3ff22ce5u /* créature : Huchon géant */
#define YW3_ITEM_FR_HUCHON_GEANT_874E4B80        0x874e4b80u /* créature : Huchon géant★ */
#define YW3_ITEM_FR_SARDINE                      0x0aa98a7eu /* créature : Sardine */
#define YW3_ITEM_FR_SARDINE_B215ED1B             0xb215ed1bu /* créature : Sardine★ */
#define YW3_ITEM_FR_MAQUEREAU                    0x389fe8fcu /* créature : Maquereau */
#define YW3_ITEM_FR_MAQUEREAU_80238F99           0x80238f99u /* créature : Maquereau★ */
#define YW3_ITEM_FR_LISETTE                      0xfad11e0au /* créature : Lisette */
#define YW3_ITEM_FR_LISETTE_426D796F             0x426d796fu /* créature : Lisette★ */
#define YW3_ITEM_FR_SILLAGO                      0x8dd62e9cu /* créature : Sillago */
#define YW3_ITEM_FR_SILLAGO_356A49F9             0x356a49f9u /* créature : Sillago★ */
#define YW3_ITEM_FR_BARRACUDA                    0xdb8c891au /* créature : Barracuda */
#define YW3_ITEM_FR_BARRACUDA_6330EE7F           0x6330ee7fu /* créature : Barracuda★ */
#define YW3_ITEM_FR_POISSON_VOLANT               0x8abbea85u /* créature : Poisson volant */
#define YW3_ITEM_FR_POISSON_VOLANT_32078DE0      0x32078de0u /* créature : Poisson volant★ */
#define YW3_ITEM_FR_TETES_DE_SERPENT             0x4f98d86au /* créature : Têtes-de-serpent */
#define YW3_ITEM_FR_TETES_DE_SERP                0xf724bf0fu /* créature : Têtes-de-serp.★ */
#define YW3_ITEM_FR_RASCASSE                     0xcf8ab891u /* créature : Rascasse */
#define YW3_ITEM_FR_RASCASSE_7736DFF4            0x7736dff4u /* créature : Rascasse★ */
#define YW3_ITEM_FR_MAIGRE                       0x5b9ee9e1u /* créature : Maigre */
#define YW3_ITEM_FR_MAIGRE_E3228E84              0xe3228e84u /* créature : Maigre★ */
#define YW3_ITEM_FR_BAR                          0x5cf32df8u /* créature : Bar */
#define YW3_ITEM_FR_BAR_E44F4A9D                 0xe44f4a9du /* créature : Bar★ */
#define YW3_ITEM_FR_BREME_NOIRE                  0xabe67d95u /* créature : Brème noire */
#define YW3_ITEM_FR_BREME_NOIRE_135A1AF0         0x135a1af0u /* créature : Brème noire★ */
#define YW3_ITEM_FR_MONACANTHE                   0xed11a779u /* créature : Monacanthe */
#define YW3_ITEM_FR_MONACANTHE_55ADC01C          0x55adc01cu /* créature : Monacanthe★ */
#define YW3_ITEM_FR_FLETAN                       0x64b58ba9u /* créature : Flétan */
#define YW3_ITEM_FR_FLETAN_DC09ECCC              0xdc09ecccu /* créature : Flétan★ */
#define YW3_ITEM_FR_FLET                         0xc297b85bu /* créature : Flet */
#define YW3_ITEM_FR_FLET_7A2BDF3E                0x7a2bdf3eu /* créature : Flet★ */
#define YW3_ITEM_FR_VIVANEAU_ROUGE               0xa820f56du /* créature : Vivaneau rouge */
#define YW3_ITEM_FR_VIVANEAU_ROUGE_109C9208      0x109c9208u /* créature : Vivaneau rouge★ */
#define YW3_ITEM_FR_DAURADE_RAYEE                0x5683e92bu /* créature : Daurade rayée */
#define YW3_ITEM_FR_DAURADE_RAYEE_EE3F8E4E       0xee3f8e4eu /* créature : Daurade rayée★ */
#define YW3_ITEM_FR_MARBRE                       0xdce14d03u /* créature : Marbré */
#define YW3_ITEM_FR_MARBRE_645D2A66              0x645d2a66u /* créature : Marbré★ */
#define YW3_ITEM_FR_SERIOLE_13B2BB3F             0x13b2bb3fu /* créature : Sériole */
#define YW3_ITEM_FR_SERIOLE_AB0EDC5A             0xab0edc5au /* créature : Sériole★ */
#define YW3_ITEM_FR_POISSON_LUNE                 0xfdbcda13u /* créature : Poisson-lune */
#define YW3_ITEM_FR_POISSON_LUNE_4500BD76        0x4500bd76u /* créature : Poisson-lune★ */
#define YW3_ITEM_FR_SILURE                       0x2184d9bdu /* créature : Silure */
#define YW3_ITEM_FR_SILURE_9938BED8              0x9938bed8u /* créature : Silure★ */
#define YW3_ITEM_FR_SABRE_ARGENTE                0x2bf41d6eu /* créature : Sabre argenté */
#define YW3_ITEM_FR_SABRE_ARGENTE_93487A0B       0x93487a0bu /* créature : Sabre argenté★ */
#define YW3_ITEM_FR_CONGRE                       0xe4a7eb52u /* créature : Congre */
#define YW3_ITEM_FR_CONGRE_5C1B8C37              0x5c1b8c37u /* créature : Congre★ */
#define YW3_ITEM_FR_ANGUILLE                     0xe3ca2f4bu /* créature : Anguille */
#define YW3_ITEM_FR_ANGUILLE_5B76482E            0x5b76482eu /* créature : Anguille★ */
#define YW3_ITEM_FR_POISSON_CHAT                 0xb88d8807u /* créature : Poisson-chat */
#define YW3_ITEM_FR_POISSON_CHAT_0031EF62        0x0031ef62u /* créature : Poisson-chat★ */
#define YW3_ITEM_FR_MEDUSE                       0xc8e77c88u /* créature : Méduse */
#define YW3_ITEM_FR_MEDUSE_705B1BED              0x705b1bedu /* créature : Méduse★ */
#define YW3_ITEM_FR_PIEUVRE                      0x63d84fb0u /* créature : Pieuvre */
#define YW3_ITEM_FR_PIEUVRE_DB6428D5             0xdb6428d5u /* créature : Pieuvre★ */
#define YW3_ITEM_FR_CALAMAR_DE_RECIF             0xac8bb98cu /* créature : Calamar de récif */
#define YW3_ITEM_FR_CALAMAR_DE_RECIF_1437DEE9    0x1437dee9u /* créature : Calamar de récif★ */
#define YW3_ITEM_FR_SEICHE                       0xf40a9638u /* créature : Seiche */
#define YW3_ITEM_FR_SEICHE_4CB6F15D              0x4cb6f15du /* créature : Seiche★ */
#define YW3_ITEM_FR_CALAMAR_LUCIOLE              0x51ee2d32u /* créature : Calamar-luciole */
#define YW3_ITEM_FR_CALAMAR_LUCIOLE_E9524A57     0xe9524a57u /* créature : Calamar-luciole★ */
#define YW3_ITEM_FR_ENCORNET                     0xb59088cdu /* créature : Encornet */
#define YW3_ITEM_FR_ENCORNET_0D2CEFA8            0x0d2cefa8u /* créature : Encornet★ */
#define YW3_ITEM_FR_CALAMAR_TOTAM                0x3582e836u /* créature : Calamar totam */
#define YW3_ITEM_FR_CALAMAR_TOTAM_8D3E8F53       0x8d3e8f53u /* créature : Calamar totam★ */
#define YW3_ITEM_FR_POISSON_PECHEUR              0x4285d8a0u /* créature : Poisson-pêcheur */
#define YW3_ITEM_FR_POISSON_PECHEUR_FA39BFC5     0xfa39bfc5u /* créature : Poisson-pêcheur★ */
#define YW3_ITEM_FR_RAIE                         0x9a1697efu /* créature : Raie */
#define YW3_ITEM_FR_RAIE_22AAF08A                0x22aaf08au /* créature : Raie★ */
#define YW3_ITEM_FR_MARLIN                       0xbfe04c1eu /* créature : Marlin */
#define YW3_ITEM_FR_MARLIN_075C2B7B              0x075c2b7bu /* créature : Marlin★ */
#define YW3_ITEM_FR_THON                         0x830da6aeu /* créature : Thon */
#define YW3_ITEM_FR_THON_3BB1C1CB                0x3bb1c1cbu /* créature : Thon★ */
#define YW3_ITEM_FR_POISSON_VACHE                0x32ef2c2fu /* créature : Poisson-vache */
#define YW3_ITEM_FR_POISSON_VACHE_8A534B4A       0x8a534b4au /* créature : Poisson-vache★ */
#define YW3_ITEM_FR_MURENE_DU_JAPON              0x45e81cb9u /* créature : Murène du Japon */
#define YW3_ITEM_FR_MURENE_DU_JAPON_FD547BDC     0xfd547bdcu /* créature : Murène du Japon★ */
#define YW3_ITEM_FR_PALOURDE_EAU_DOUCE           0xd5570128u /* créature : Palourde eau douce */
#define YW3_ITEM_FR_PALOUR_EAU_DOUCE             0x6deb664du /* créature : Palour. eau douce★ */
#define YW3_ITEM_FR_TORTUE_D_EAU                 0xa25031beu /* créature : Tortue d'eau */
#define YW3_ITEM_FR_TORTUE_D_EAU_1AEC56DB        0x1aec56dbu /* créature : Tortue d'eau★ */
#define YW3_ITEM_FR_SAUMON_ROYAL                 0xf0a1dad9u /* créature : Saumon royal */
#define YW3_ITEM_FR_SAUMON_ROYAL_481DBDBC        0x481dbdbcu /* créature : Saumon royal★ */
#define YW3_ITEM_FR_POISS_CHAT_GEANT             0x87a6ea4fu /* créature : Poiss.-chat géant */
#define YW3_ITEM_FR_POISS_CHAT_GEANT_3F1A8D2A    0x3f1a8d2au /* créature : Poiss.-chat géant★ */
#define YW3_ITEM_FR_GARPIQUE_ALLIGATOR           0x1eafbbf5u /* créature : Garpique alligator */
#define YW3_ITEM_FR_GARPIQUE_ALLIGATOR_A613DC90  0xa613dc90u /* créature : Garpique alligator★ */
#define YW3_ITEM_FR_BAR_BLANC                    0x69a88b63u /* créature : Bar blanc */
#define YW3_ITEM_FR_BAR_BLANC_D114EC06           0xd114ec06u /* créature : Bar blanc★ */
#define YW3_ITEM_FR_CRAPET_ARLEQUIN              0xf7cc1ec0u /* créature : Crapet arlequin */
#define YW3_ITEM_FR_CRAPET_ARLEQUIN_4F7079A5     0x4f7079a5u /* créature : Crapet arlequin★ */
#define YW3_ITEM_FR_PERCHE_SOLEIL                0x80cb2e56u /* créature : Perche soleil */
#define YW3_ITEM_FR_PERCHE_SOLEIL_38774933       0x38774933u /* créature : Perche soleil★ */
#define YW3_ITEM_FR_TORTUE_DE_FLORIDE            0x19c27fecu /* créature : Tortue de Floride */
#define YW3_ITEM_FR_TORTUE_DE_FLORIDE_A17E1889   0xa17e1889u /* créature : Tortue de Floride★ */
#define YW3_ITEM_FR_TRUITE_MOUCHETEE             0x6ec54f7au /* créature : Truite mouchetée */
#define YW3_ITEM_FR_TRUITE_MOUCHETEE_D679281F    0xd679281fu /* créature : Truite mouchetée★ */
#define YW3_ITEM_FR_YO_KAI_WATCH                 0x4f6b8097u /* objet important : Yo-kai Watch */
#define YW3_ITEM_FR_YOVNI_KAI_WATCH              0x4806448eu /* objet important : Yovni-kai Watch */
#define YW3_ITEM_FR_YO_KAI_WATCH_M_U             0xd662d12du /* objet important : Yo-kai Watch M. U */
#define YW3_ITEM_FR_YO_KAI_WATCH_M_U2            0xa165e1bbu /* objet important : Yo-kai Watch M. U2 */
#define YW3_ITEM_FR_YO_KAI_WATCH_REVE            0x3f017418u /* objet important : Yo-kai Watch rêve */
#define YW3_ITEM_FR_YO_KAI_WATCH_REVE_3571B0CB   0x3571b0cbu /* objet important : Yo-kai Watch rêve */
#define YW3_ITEM_FR_MEDALL_YO_KAI                0xd10f1534u /* objet important : Médall. Yo-kai */
#define YW3_ITEM_FR_MEDALL_YO_KAI_AC78E171       0xac78e171u /* objet important : Médall. Yo-kai */
#define YW3_ITEM_FR_BLASTER_YO_KAI               0xcf79e06cu /* objet important : Blaster Yo-kai */
#define YW3_ITEM_FR_FOREUSE_YO_KAI               0xb87ed0fau /* objet important : Foreuse Yo-kai */
#define YW3_ITEM_FR_ASPIRATEUR_YO_KAI            0x261a4559u /* objet important : Aspirateur Yo-kai */
#define YW3_ITEM_FR_LUNETTES_DE_MAMAN            0x4276805du /* objet important : Lunettes de Maman */
#define YW3_ITEM_FR_ITINERAIRE_DU_BUREAU         0x5c007505u /* objet important : Itinéraire du bureau */
#define YW3_ITEM_FR_FILET_A_INSECTES             0xa60825a2u /* objet important : Filet à insectes */
#define YW3_ITEM_FR_CANNE_A_PECHE                0x36b73833u /* objet important : Canne à pêche */
#define YW3_ITEM_FR_MARTEAU_ZOMBIE               0x25dccda1u /* objet important : Marteau zombie */
#define YW3_ITEM_FR_GILET_PARE_BALLES            0x451b4444u /* objet important : Gilet pare-balles */
#define YW3_ITEM_FR_SAC_A_DOS                    0x321c74d2u /* objet important : Sac à dos */
#define YW3_ITEM_FR_EMETTEUR_RECEPTEUR           0x511d75cfu /* objet important : Émetteur-récepteur */
#define YW3_ITEM_FR_CLE_DE_LA_RESERVE            0x41b008a5u /* objet important : Clé de la réserve */
#define YW3_ITEM_FR_CARTE_DES_LIEUX              0x21778140u /* objet important : Carte des lieux */
#define YW3_ITEM_FR_CLE_DU_YO_KAI_WORLD          0xe33977b6u /* objet important : Clé du Yo-kai World */
#define YW3_ITEM_FR_TORCHE                       0x2b074593u /* objet important : Torche */
#define YW3_ITEM_FR_MAQUETTE_DE_MECHA            0x5670b1d6u /* objet important : Maquette de mécha */
#define YW3_ITEM_FR_INVITATION_YOPPLE            0xb20e1429u /* objet important : Invitation Yopple */
#define YW3_ITEM_FR_INVITATION_YOPPLE_C50924BF   0xc50924bfu /* objet important : Invitation Yopple */
#define YW3_ITEM_FR_CLE_DU_SOUS_SOL              0xc8142475u /* objet important : Clé du sous-sol ◇ */
#define YW3_ITEM_FR_CLE_DU_SOUS_SOL_BF1314E3     0xbf1314e3u /* objet important : Clé du sous-sol ○ */
#define YW3_ITEM_FR_CLE_DU_SOUS_SOL_2FAC0972     0x2fac0972u /* objet important : Clé du sous-sol ▽ */
#define YW3_ITEM_FR_CLE_RECEPTION_EST            0x58ab39e4u /* objet important : Clé réception est */
#define YW3_ITEM_FR_CLE_RECEPTION_OUEST          0x0a5ad283u /* objet important : Clé réception ouest */
#define YW3_ITEM_FR_CLE_DE_L_ENTREE_EST          0x5b6db11cu /* objet important : Clé de l'entrée est */
#define YW3_ITEM_FR_CLE_ENTREE_OUEST             0x2c6a818au /* objet important : Clé entrée ouest */
#define YW3_ITEM_FR_CLE_CHAMBRE_EST              0x7d5de215u /* objet important : Clé chambre est */
#define YW3_ITEM_FR_CLE_CHAMBRE_OUEST            0xe454b3afu /* objet important : Clé chambre ouest */
#define YW3_ITEM_FR_FANCY_THAT_N_1               0x5dde2f79u /* objet important : Fancy That! n° 1 */
#define YW3_ITEM_FR_FANCY_THAT_N_2               0xc4d77ec3u /* objet important : Fancy That! n° 2 */
#define YW3_ITEM_FR_FANCY_THAT_N_3               0xb3d04e55u /* objet important : Fancy That! n° 3 */
#define YW3_ITEM_FR_FANCY_THAT_N_4               0x2db4dbf6u /* objet important : Fancy That! n° 4 */
#define YW3_ITEM_FR_FANCY_THAT_N_5               0x5ab3eb60u /* objet important : Fancy That! n° 5 */
#define YW3_ITEM_FR_FANCY_THAT_N_6               0xc3babadau /* objet important : Fancy That! n° 6 */
#define YW3_ITEM_FR_FANCY_THAT_N_7               0xb4bd8a4cu /* objet important : Fancy That! n° 7 */
#define YW3_ITEM_FR_FANCY_THAT_N_8               0x240297ddu /* objet important : Fancy That! n° 8 */
#define YW3_ITEM_FR_FANCY_THAT_N_9               0x5305a74bu /* objet important : Fancy That! n° 9 */
#define YW3_ITEM_FR_FANCY_THAT_N_10              0x33c22eaeu /* objet important : Fancy That! n° 10 */
#define YW3_ITEM_FR_FANCY_THAT_N_11              0x44c51e38u /* objet important : Fancy That! n° 11 */
#define YW3_ITEM_FR_FANCY_THAT_N_12              0xddcc4f82u /* objet important : Fancy That! n° 12 */
#define YW3_ITEM_FR_FANCY_THAT_N_13              0xaacb7f14u /* objet important : Fancy That! n° 13 */
#define YW3_ITEM_FR_FANCY_THAT_N_14              0x34afeab7u /* objet important : Fancy That! n° 14 */
#define YW3_ITEM_FR_FANCY_THAT_N_15              0x43a8da21u /* objet important : Fancy That! n° 15 */
#define YW3_ITEM_FR_FANCY_THAT_N_16              0xdaa18b9bu /* objet important : Fancy That! n° 16 */
#define YW3_ITEM_FR_FANCY_THAT_N_17              0xada6bb0du /* objet important : Fancy That! n° 17 */
#define YW3_ITEM_FR_FANCY_THAT_N_18              0x3d19a69cu /* objet important : Fancy That! n° 18 */
#define YW3_ITEM_FR_FANCY_THAT_N_19              0x4a1e960au /* objet important : Fancy That! n° 19 */
#define YW3_ITEM_FR_FANCY_THAT_N_20              0x18ef7d6du /* objet important : Fancy That! n° 20 */
#define YW3_ITEM_FR_FANCY_THAT_N_23              0x81e62cd7u /* objet important : Fancy That! n° 23 */
#define YW3_ITEM_FR_SPECIFICATIONS               0x78b570a5u /* objet important : Spécifications */
#define YW3_ITEM_FR_BOL_A_SOUPE_VIDE             0xe1bc211fu /* objet important : Bol à soupe vide */
#define YW3_ITEM_FR_INVITATION_A_LA_FETE         0x96bb1189u /* objet important : Invitation à la fête */
#define YW3_ITEM_FR_ROUAGE_D_HELICO_1            0x08df842au /* objet important : Rouage d'hélico 1 */
#define YW3_ITEM_FR_ROUAGE_D_HELICO_2            0x7fd8b4bcu /* objet important : Rouage d'hélico 2 */
#define YW3_ITEM_FR_ROUAGE_D_HELICO_3            0xe6d1e506u /* objet important : Rouage d'hélico 3 */
#define YW3_ITEM_FR_BONBON_APAISANT              0x91d6d590u /* objet important : Bonbon apaisant */
#define YW3_ITEM_FR_PAQUET_SUSPECT               0x0169c801u /* objet important : Paquet suspect */
#define YW3_ITEM_FR_PROCESSEUR_Y9                0x766ef897u /* objet important : Processeur Y9 */
#define YW3_ITEM_FR_CLES_DE_L_ECOLE_ELE          0x16a97172u /* objet important : Clés de l'école élé. */
#define YW3_ITEM_FR_CLE_DU_VIEUX_MANOIR          0x61ae41e4u /* objet important : Clé du vieux manoir */
#define YW3_ITEM_FR_CLE_TUNNEL_ABAND             0xf8a7105eu /* objet important : Clé tunnel aband. */
#define YW3_ITEM_FR_CLE_DU_SALON_1               0x8fa020c8u /* objet important : Clé du salon 1 */
#define YW3_ITEM_FR_CLE_DU_SALON_2               0x11c4b56bu /* objet important : Clé du salon 2 */
#define YW3_ITEM_FR_TELEZAPHONE                  0x66c385fdu /* objet important : Télézaphone */
#define YW3_ITEM_FR_FILET_AVARIE                 0xffcad447u /* objet important : Filet avarié */
#define YW3_ITEM_FR_CHAMPIGNON_FABUL             0x88cde4d1u /* objet important : Champignon fabul. */
#define YW3_ITEM_FR_OEUF_IRREEL                  0x1872f940u /* objet important : Œuf irréel */
#define YW3_ITEM_FR_POIS_DORES                   0x6f75c9d6u /* objet important : Pois dorés */
#define YW3_ITEM_FR_BOITE_DE_CANDEUR             0x3d8422b1u /* objet important : Boîte de candeur */
#define YW3_ITEM_FR_NOTE_SALLE_SOUTERR           0x4a831227u /* objet important : Note salle souterr. */
#define YW3_ITEM_FR_PASS_ILLIMITE                0x7a30260cu /* objet important : Pass illimité */
#define YW3_ITEM_FR_PASS_JOURNALIER              0x943e4720u /* objet important : Pass journalier */
#define YW3_ITEM_FR_TELEMIR_DE_POCHE             0xc264e0a6u /* objet important : Télémir de poche */
#define YW3_ITEM_FR_SHORT_DE_ZOMBIE              0x52dbfd37u /* objet important : Short de zombie */
#define YW3_ITEM_FR_CAPTEUR_SCIENTIFIB           0xab152568u /* objet important : Capteur Scientifib. */
#define YW3_ITEM_FR_HUILE_DE_TENDINO             0xdc1215feu /* objet important : Huile de Tendino */
#define YW3_ITEM_FR_CLE_APPART_A_104             0x6446d354u /* objet important : Clé appart A-104 */
#define YW3_ITEM_FR_CLE_APPART_A_201             0xfd4f82eeu /* objet important : Clé appart A-201 */
#define YW3_ITEM_FR_CLE_APPART_A_303             0x8a48b278u /* objet important : Clé appart A-303 */
#define YW3_ITEM_FR_CLE_APPART_B_204             0x142c27dbu /* objet important : Clé appart B-204 */
#define YW3_ITEM_FR_CLE_APPART_B_301             0x632b174du /* objet important : Clé appart B-301 */
#define YW3_ITEM_FR_CLE_APPART_C_104             0xfa2246f7u /* objet important : Clé appart C-104 */
#define YW3_ITEM_FR_CLE_APPART_C_201             0x8d257661u /* objet important : Clé appart C-201 */
#define YW3_ITEM_FR_CLE_APPART_C_204             0x1d9a6bf0u /* objet important : Clé appart C-204 */
#define YW3_ITEM_FR_CLE_APPART_C_301             0x6a9d5b66u /* objet important : Clé appart C-301 */
#define YW3_ITEM_FR_COUSSIN_SUSHI                0xed7f7ba9u /* objet important : Coussin sushi */
#define YW3_ITEM_FR_SAC_TEMPURA                  0x9a784b3fu /* objet important : Sac tempura */
#define YW3_ITEM_FR_COUSSIN_TOFU                 0x0ac756aeu /* objet important : Coussin tofu */
#define YW3_ITEM_FR_CLOCHE_DES_ESPRITS           0x041cde9cu /* objet important : Cloche des esprits */
#define YW3_ITEM_FR_SAC_A_FANTOMES               0x731bee0au /* objet important : Sac à fantômes */
#define YW3_ITEM_FR_SAC_A_SPECTRE                0xea12bfb0u /* objet important : Sac à spectre */
#define YW3_ITEM_FR_PASS_CHAT_ROUGE              0x9d158f26u /* objet important : Pass Chat rouge */
#define YW3_ITEM_FR_PASS_CHIEN_BLANC             0x03711a85u /* objet important : Pass Chien blanc */
#define YW3_ITEM_FR_GATEAU_PROMESSE              0x74762a13u /* objet important : Gâteau promesse */
#define YW3_ITEM_FR_WIB_WOB                      0x6a00df4bu /* objet important : Wib wob */
#define YW3_ITEM_FR_RAPPORT_INFERNAL             0xf3098ef1u /* objet important : Rapport infernal */
#define YW3_ITEM_FR_CARTE_A_JOUER_ROI            0x1a6a2bc4u /* objet important : Carte à jouer : roi */
#define YW3_ITEM_FR_CARTE_A_JOUER_DAME           0x6d6d1b52u /* objet important : Carte à jouer : dame */
#define YW3_ITEM_FR_CARTE_A_JOUER_VALET          0xf4644ae8u /* objet important : Carte à jouer : valet */
#define YW3_ITEM_FR_CARTE_A_JOUER_AS             0x83637a7eu /* objet important : Carte à jouer : as */
#define YW3_ITEM_FR_CARTE_A_JOUER_10             0x13dc67efu /* objet important : Carte à jouer : 10 */
#define YW3_ITEM_FR_CARTE_A_JOUER_JOKER          0x64db5779u /* objet important : Carte à jouer : joker */
#define YW3_ITEM_FR_PASS_DU_STUDIO               0x7dc06638u /* objet important : Pass du studio */
#define YW3_ITEM_FR_PASS_EXPRESS                 0x2f318d5fu /* objet important : Pass express */
#define YW3_ITEM_FR_NOIX_DE_KUPO                 0x5836bdc9u /* objet important : Noix de kupo */
#define YW3_ITEM_FR_LEGUME_DE_GYSAHL             0xc13fec73u /* objet important : Légume de Gysahl */
#define YW3_ITEM_FR_TRIO_BRIOCHES_VAP            0xb638dce5u /* objet important : Trio brioches vap. */
#define YW3_ITEM_FR_CAPSULE_DU_HEROS             0x285c4946u /* objet important : Capsule du héros */
#define YW3_ITEM_FR_BADGE_BLASTERS_T             0x5f5b79d0u /* objet important : Badge Blasters T */
#define YW3_ITEM_FR_OEUF_TREMBLOTANT             0xc652286au /* objet important : Œuf tremblotant */
#define YW3_ITEM_FR_PIERRE_OGRE_DE_FER           0xb15518fcu /* objet important : Pierre ogre de fer ∞ */
#define YW3_ITEM_FR_PIERRE_S_21EA056D            0x21ea056du /* objet important : Pierre S ∞ */
#define YW3_ITEM_FR_PIERRE_DU_RENARD             0x56ed35fbu /* objet important : Pierre du renard ∞ */
#define YW3_ITEM_FR_PIERRE_DU_DRAGON             0x362abc1eu /* objet important : Pierre du dragon ∞ */
#define YW3_ITEM_FR_PIERRE_D_OUBLI               0x412d8c88u /* objet important : Pierre d'oubli ∞ */
#define YW3_ITEM_FR_PIERRE_DU_PHENIX             0xd824dd32u /* objet important : Pierre du phénix ∞ */
#define YW3_ITEM_FR_PIERRE_AVARE                 0xaf23eda4u /* objet important : Pierre avare ∞ */
#define YW3_ITEM_FR_PIERRE_STUPIDE               0x31477807u /* objet important : Pierre stupide ∞ */
#define YW3_ITEM_FR_PIERRE_ORNEE_46404891        0x46404891u /* objet important : Pierre ornée ∞ */
#define YW3_ITEM_FR_PIERRE_ABYSSALE              0xa84e29bdu /* objet important : Pierre abyssale ∞ */
#define YW3_ITEM_FR_PIERRE_LEGENDAIRE_38F1342C   0x38f1342cu /* objet important : Pierre légendaire ∞ */
#define YW3_ITEM_FR_VELO_PROMENADE               0xf7d7e7f2u /* objet important : Vélo promenade */
#define YW3_ITEM_FR_VELO_ROCK_N_ROLL             0x6edeb648u /* objet important : Vélo Rock 'n' Roll */
#define YW3_ITEM_FR_VELO_RAYURE_BLEUE            0x19d986deu /* objet important : Vélo rayure bleue */
#define YW3_ITEM_FR_VELO_CHEWING_GUM             0x87bd137du /* objet important : Vélo chewing-gum */
#define YW3_ITEM_FR_VELO_BOSSA_NOVA              0xf0ba23ebu /* objet important : Vélo bossa nova */
#define YW3_ITEM_FR_VELO_NUIT_NOIRE              0x69b37251u /* objet important : Vélo nuit noire */
#define YW3_ITEM_FR_VELO_CHARME_RURAL            0x1eb442c7u /* objet important : Vélo charme rural */
#define YW3_ITEM_FR_VELO_FRAICHEUR_FUNKY         0x8e0b5f56u /* objet important : Vélo fraîcheur funky */
#define YW3_ITEM_FR_VELO_ROUGE_FLAMBOY           0xf90c6fc0u /* objet important : Vélo rouge flamboy. */
#define YW3_ITEM_FR_VELO_VORTEX                  0x99cbe625u /* objet important : Vélo vortex */
#define YW3_ITEM_FR_VELO_CREME                   0xeeccd6b3u /* objet important : Vélo crème */
#define YW3_ITEM_FR_VELO_BAIES_ROUGES            0x77c58709u /* objet important : Vélo baies rouges */
#define YW3_ITEM_FR_VELO_DOUCE_BRISE             0x00c2b79fu /* objet important : Vélo douce brise */
#define YW3_ITEM_FR_VELO_SORBET_ORANGE           0x9ea6223cu /* objet important : Vélo sorbet orange */
#define YW3_ITEM_FR_VELO_A_LA_CARTE              0xe9a112aau /* objet important : Vélo à la carte */
#define YW3_ITEM_FR_VELO_CITRON_VERT             0x70a84310u /* objet important : Vélo citron vert */
#define YW3_ITEM_FR_VELO_ZESTE_DE_CITRON         0x07af7386u /* objet important : Vélo zeste de citron */
#define YW3_ITEM_FR_VELO_GRAIN_DE_RAISIN         0x97106e17u /* objet important : Vélo grain de raisin */
#define YW3_ITEM_FR_VELO_CAFE_NOIR               0xe0175e81u /* objet important : Vélo café noir */
#define YW3_ITEM_FR_VELO_ETOILE_FILANTE          0xb2e6b5e6u /* objet important : Vélo étoile filante */
#define YW3_ITEM_FR_RESSORT_SAUTEUR              0xd2bcb82eu /* objet important : Ressort sauteur */
#define YW3_ITEM_FR_POING_MARTEAU                0x4bb5e994u /* objet important : Poing-marteau */
#define YW3_ITEM_FR_RADEAU_EN_BOIS               0x3cb2d902u /* objet important : Radeau en bois */
#define YW3_ITEM_FR_RADEAU_EN_BAMBOU             0xa2d64ca1u /* objet important : Radeau en bambou */
#define YW3_ITEM_FR_COQUE_EN_ACIER               0xd5d17c37u /* objet important : Coque en acier */
#define YW3_ITEM_FR_COQUE_PIRATE                 0x4cd82d8du /* objet important : Coque pirate */
#define YW3_ITEM_FR_COQUE_DE_VEDETTE             0x3bdf1d1bu /* objet important : Coque de vedette */
#define YW3_ITEM_FR_RAME_DE_BOIS                 0xab60008au /* objet important : Rame de bois */
#define YW3_ITEM_FR_RAME_WAKAPOEIRA              0xdc67301cu /* objet important : Rame Wakapoeira */
#define YW3_ITEM_FR_RAME_ROUILLEE                0xbca0b9f9u /* objet important : Rame rouillée */
#define YW3_ITEM_FR_RAME_TRIDENT                 0xcba7896fu /* objet important : Rame trident */
#define YW3_ITEM_FR_RAME_AIGUE_MARINE            0x52aed8d5u /* objet important : Rame aigue-marine */
#define YW3_ITEM_FR_PREMIER_DRAPEAU              0x25a9e843u /* objet important : Premier drapeau */
#define YW3_ITEM_FR_VOILE_DE_SALSALGA            0xbbcd7de0u /* objet important : Voile de Salsalga */
#define YW3_ITEM_FR_VOILE_ROTOR                  0xccca4d76u /* objet important : Voile rotor */
#define YW3_ITEM_FR_PAVILLON_DE_PIRATE           0x55c31cccu /* objet important : Pavillon de pirate */
#define YW3_ITEM_FR_VOILE_BLEU_CIEL              0x22c42c5au /* objet important : Voile bleu ciel */
#define YW3_ITEM_FR_AMULETTE_DU_SOLEIL           0xc57c015du /* objet important : Amulette du soleil */
#define YW3_ITEM_FR_AILES_POISSON_VOL            0x978dea3au /* objet important : Ailes poisson vol. */
#define YW3_ITEM_FR_SILENC_ARC_EN_CIEL           0xe08adaacu /* objet important : Silenc. arc-en-ciel */
#define YW3_ITEM_FR_POSTER_SAILOR_NANAS          0xc00917c0u /* objet important : Poster Sailor Nanas */
#define YW3_ITEM_FR_MASQUE_D_ULTRAMAX            0x5900467au /* objet important : Masque d'Ultramax */
#define YW3_ITEM_FR_VOITURE_TELEGUIDEE           0x2e0776ecu /* objet important : Voiture téléguidée */
#define YW3_ITEM_FR_PANNEAU_CHARLINE             0xb063e34fu /* objet important : Panneau Charline */
#define YW3_ITEM_FR_COIFFURE_DE_COSPLAY          0xc764d3d9u /* objet important : Coiffure de cosplay */
#define YW3_ITEM_FR_DOUDOU                       0x5e6d8263u /* objet important : Doudou */
#define YW3_ITEM_FR_CASQUE_SPHERIQUE             0x296ab2f5u /* objet important : Casque sphérique */
#define YW3_ITEM_FR_MAQUETTE_DE_FUSEE            0xb9d5af64u /* objet important : Maquette de fusée */
#define YW3_ITEM_FR_RADIOCASSETTE                0xced29ff2u /* objet important : Radiocassette */
#define YW3_ITEM_FR_BORNE_D_ARCADE               0xae151617u /* objet important : Borne d'arcade */
#define YW3_ITEM_FR_TICKET_DORE_1                0xb1c5e5bdu /* objet important : Ticket doré 1 */
#define YW3_ITEM_FR_TICKET_DORE_2                0xc6c2d52bu /* objet important : Ticket doré 2 */
#define YW3_ITEM_FR_TICKET_DORE_3                0x5fcb8491u /* objet important : Ticket doré 3 */
#define YW3_ITEM_FR_TICKET_DORE_4                0x28ccb407u /* objet important : Ticket doré 4 */
#define YW3_ITEM_FR_TICKET_DORE_5                0xb6a821a4u /* objet important : Ticket doré 5 */
#define YW3_ITEM_FR_TICKET_DORE_6                0xc1af1132u /* objet important : Ticket doré 6 */
#define YW3_ITEM_FR_TICKET_DORE_7                0x31d78546u /* objet important : Ticket doré 7 */
#define YW3_ITEM_FR_TICKET_DORE_8                0xafb310e5u /* objet important : Ticket doré 8 */
#define YW3_ITEM_FR_STATUE_THIBONIM              0x58a64088u /* objet important : Statue Thibonim. */
#define YW3_ITEM_FR_STATUE_DE_MINUSTREL          0x2fa1701eu /* objet important : Statue de Minustrel */
#define YW3_ITEM_FR_STATUE_DU_DR_JOBARD          0xbf1e6d8fu /* objet important : Statue du Dr Jobard */
#define YW3_ITEM_FR_STATUE_YOPPLE_BOT            0xc8195d19u /* objet important : Statue Yopple-bot */
#define YW3_ITEM_FR_STATUE_DODOROTHEE            0xa8ded4fcu /* objet important : Statue Dodorothée */
#define YW3_ITEM_FR_STATUE_KING_KESKLER          0xdfd9e46au /* objet important : Statue King Keskler */
#define YW3_ITEM_FR_STATUE_AGENT_RIXE            0x46d0b5d0u /* objet important : Statue agent Rixe */
#define YW3_ITEM_FR_BARRE_DE_CHOCOLAT_1E4DC8A4   0x1e4dc8a4u /* autre : Barre de chocolat */
#define YW3_ITEM_FR_RIZ_A_LA_PRUNE_80295D07      0x80295d07u /* autre : Riz à la prune */
#define YW3_ITEM_FR_RIZ_A_LA_CREVETTE_694AF832   0x694af832u /* autre : Riz à la crevette */
#define YW3_ITEM_FR_RIZ_SUPERIEUR                0xf043a988u /* autre : Riz supérieur */
#define YW3_ITEM_FR_STAMINUM_6E273C2B            0x6e273c2bu /* autre : Staminum */
#define YW3_ITEM_FR_STAMINUM_ALPHA_8744991E      0x8744991eu /* autre : Staminum alpha */
#define YW3_ITEM_FR_STAMINUM_OMEGA               0x17fb848fu /* autre : Staminum oméga */
#define YW3_ITEM_FR_TALISMAN_DE_FORCE            0x60fcb419u /* autre : Talisman de force */
#define YW3_ITEM_FR_SUPER_TALISM_FORCE           0x003b3dfcu /* autre : Super talism. force */
#define YW3_ITEM_FR_ULTRA_TALISMAN_FORCE         0x773c0d6au /* autre : Ultra talisman force */
#define YW3_ITEM_FR_TALISMAN_D_ESPRIT            0xee355cd0u /* autre : Talisman d'esprit */
#define YW3_ITEM_FR_SUPER_TALIS_D_ESPRIT         0x99326c46u /* autre : Super talis. d'esprit */
#define YW3_ITEM_FR_ULTRA_TALISM_D_ESPRIT        0x0756f9e5u /* autre : Ultra talism. d'esprit */
#define YW3_ITEM_FR_TALISMAN_DEFENSE             0x7051c973u /* autre : Talisman défense */
#define YW3_ITEM_FR_SUPER_TALI_DEFENSE           0xe95898c9u /* autre : Super tali. défense */
#define YW3_ITEM_FR_ULTRA_TALIS_DEFENSE          0x9e5fa85fu /* autre : Ultra talis. défense */
#define YW3_ITEM_FR_POUPEE_DE_FUITE_0EE0B5CE     0x0ee0b5ceu /* autre : Poupée de fuite */
#define YW3_ITEM_FR_PELUCHE_DE_FUITE             0x79e78558u /* autre : Peluche de fuite */
#define YW3_ITEM_FR_DARUMA_DE_FUITE              0x2b166e3fu /* autre : Daruma de fuite */
#define YW3_ITEM_FR_PIEGE_DE_PADREZO             0xdc033e52u /* autre : Piège de Padrézo */
#define YW3_ITEM_FR_PIEGE_D_EMETTOR              0x5c115ea9u /* autre : Piège d'Émettor */
#define YW3_ITEM_FR_PIEGE_DE_DYNAMO              0xc5180f13u /* autre : Piège de Dynamo */
#define YW3_ITEM_FR_BOMBE_INCENDIE               0x450a6fe8u /* autre : Bombe incendie */
#define YW3_ITEM_FR_SUP_BOMBE_DE_FEU             0xb21f3f85u /* autre : Sup. bombe de feu */
#define YW3_ITEM_FR_ULTRA_BOMBE_DE_FEU           0x2c7baa26u /* autre : Ultra bombe de feu */
#define YW3_ITEM_FR_BLASTER_DE_FORCE             0x5b7c9ab0u /* autre : Blaster de force */
#define YW3_ITEM_FR_BLASTER_DE_FORCE_G           0xc275cb0au /* autre : Blaster de force G */
#define YW3_ITEM_FR_BLASTER_DE_FORCE_GX          0xb572fb9cu /* autre : Blaster de force GX */
#define YW3_ITEM_FR_POING_ROBOT                  0xab040ec4u /* autre : Poing-robot */
#define YW3_ITEM_FR_POING_ROBOT_F                0x25cde60du /* autre : Poing-robot F */
#define YW3_ITEM_FR_POING_EN_OR                  0x52cad69bu /* autre : Poing en or */
#define YW3_ITEM_FR_CHAMP_MARCOGNITO             0x35609b67u /* autre : Champ Marcognito */
#define YW3_ITEM_FR_CHAMP_NINJAMEVU              0x4267abf1u /* autre : Champ Ninjamévu */
#define YW3_ITEM_FR_CHAMP_NIHILO                 0xdb6efa4bu /* autre : Champ Nihilo */
#define YW3_ITEM_FR_CARTE_DETAILLEE              0x7d4cc9b9u /* autre : Carte détaillée */
#define YW3_ITEM_FR_FIOLE_A_PIEGE                0x6457f8f8u /* autre : Fiole à piège */
#define YW3_ITEM_FR_SENTEUR_DE_CHARME            0x4f7aab3bu /* autre : Senteur de charme */
#define YW3_ITEM_FR_SENTEUR_SEDUCTION            0x387d9badu /* autre : Senteur séduction */
#define YW3_ITEM_FR_SENTEUR_FASCINATION          0xa174ca17u /* autre : Senteur fascination */
#define YW3_ITEM_FR_ORBE_DE_FUREUR               0x56619a7au /* autre : Orbe de fureur */
#define YW3_ITEM_FR_ORBE_DE_DEFENSE              0xd1f986b5u /* autre : Orbe de défense */
#define YW3_ITEM_FR_ENCAS_CALORIQUE              0x77832ca7u /* autre : Encas calorique */
#define YW3_ITEM_FR_ENCAS_CALORIQUE_L            0xee8a7d1du /* autre : Encas calorique L */
#define YW3_ITEM_FR_ENCAS_CALORIQUE_XL           0x998d4d8bu /* autre : Encas calorique XL */
#define YW3_ITEM_FR_BOCAL_DE_PROTEINES           0x07e9d828u /* autre : Bocal de protéines */
#define YW3_ITEM_FR_POCHETTE_SUPPLEM             0x70eee8beu /* autre : Pochette supplém. */
#define YW3_ITEM_FR_TETE_ECRASE_ZOMBIE           0xe9e7b904u /* autre : Tête écrase-zombie */
#define YW3_ITEM_FR_PLAQUE_DE_RENFORT            0x9ee08992u /* autre : Plaque de renfort */
#define YW3_ITEM_FR_STAMINUM_0E5F9403            0x0e5f9403u /* autre : Staminum */
#define YW3_ITEM_FR_POUPEE_DE_FUITE_7958A495     0x7958a495u /* autre : Poupée de fuite */
#define YW3_ITEM_FR_DESODORISANT                 0x76414690u /* autre : Désodorisant */
#define YW3_ITEM_FR_BOTTES_DE_FURTIVITE          0xef48172au /* autre : Bottes de furtivité */
#define YW3_ITEM_FR_CAPTEUR_NECROGNITO           0x984f27bcu /* autre : Capteur Nécrognito */
#define YW3_ITEM_FR_CASQUE_DE_SECURITE           0x062bb21fu /* autre : Casque de sécurité */
#define YW3_ITEM_FR_DETECTEUR_D_OBJET            0x712c8289u /* autre : Détecteur d'objet */
#define YW3_ITEM_FR_CHRONO_RETARDATEUR           0xe825d333u /* autre : Chrono-retardateur */
#define YW3_ITEM_FR_DEBUG_OBJET_1                0x0a8b632du /* autre : Debug objet 1 */
#define YW3_ITEM_FR_DEBUG_OBJET_2                0x93823297u /* autre : Debug objet 2 */
#define YW3_ITEM_FR_DEBUG_OBJET_3                0xe4850201u /* autre : Debug objet 3 */
#define YW3_ITEM_FR_TRESOR_PRESTIGIEUX           0x14d04fe9u /* autre : Trésor prestigieux */
#define YW3_ITEM_FR_TRESOR_PERSPICACE            0x8dd91e53u /* autre : Trésor perspicace */
#define YW3_ITEM_FR_TRESOR_PUISSANT              0xfade2ec5u /* autre : Trésor puissant */
#define YW3_ITEM_FR_TRESOR_SPIRITUEL             0x64babb66u /* autre : Trésor spirituel */
#define YW3_ITEM_FR_AME_FEULION                  0x67f658d0u /* âme : Âme Feulion */
#define YW3_ITEM_FR_AME_ZOZOPARLEUR              0xfeff096au /* âme : Âme Zozoparleur */
#define YW3_ITEM_FR_AME_VIBRILION                0x89f839fcu /* âme : Âme Vibrilion */
#define YW3_ITEM_FR_AME_SIRO                     0x179cac5fu /* âme : Âme Siro */
#define YW3_ITEM_FR_AME_KOMASHURA                0x609b9cc9u /* âme : Âme Komashura */
#define YW3_ITEM_FR_AME_BENKEI                   0xf992cd73u /* âme : Âme Benkei */
#define YW3_ITEM_FR_AME_JIBANYAN                 0x8e95fde5u /* âme : Âme Jibanyan */
#define YW3_ITEM_FR_AME_ROUMINET                 0x1e2ae074u /* âme : Âme Rouminet */
#define YW3_ITEM_FR_AME_R_BADBOYA                0x692dd0e2u /* âme : Âme R. Badboya */
#define YW3_ITEM_FR_AME_B3_NK1                   0x09ea5907u /* âme : Âme B3-NK1 */
#define YW3_ITEM_FR_AME_FOUETAR                  0x7eed6991u /* âme : Âme Fouétar */
#define YW3_ITEM_FR_AME_ARACHNUS                 0xe7e4382bu /* âme : Âme Arachnus */
#define YW3_ITEM_FR_AME_ARACHNIA                 0x90e308bdu /* âme : Âme Arachnia */
#define YW3_ITEM_FR_AME_JIGANYAN                 0x0e879d1eu /* âme : Âme Jiganyan */
#define YW3_ITEM_FR_AME_COACH_ANTONIC            0x7980ad88u /* âme : Âme Coach Antonic */
#define YW3_ITEM_FR_AME_DON_CHAN                 0xe089fc32u /* âme : Âme DON-CHAN */
#define YW3_ITEM_FR_AME_ALGACARENA               0x978ecca4u /* âme : Âme Algacarena */
#define YW3_ITEM_FR_AME_BISON_ANTONIC            0x0731d135u /* âme : Âme Bison Antonic */
#define YW3_ITEM_FR_AME_POGORILLE                0x7036e1a3u /* âme : Âme Pogorille */
#define YW3_ITEM_FR_AME_KAY_MANDEUS              0x22c70ac4u /* âme : Âme Kay Mandeus. */
#define YW3_ITEM_FR_AME_KJ                       0x86c7ebaau /* âme : Âme KJ */
#define YW3_ITEM_FR_AME_HIBLUSION                0x55c03a52u /* âme : Âme Hiblusion */
#define YW3_ITEM_FR_AME_HIBROUILLE               0xccc96be8u /* âme : Âme Hibrouille */
#define YW3_ITEM_FR_AME_HIBOURLING               0xbbce5b7eu /* âme : Âme Hibourling */
#define YW3_ITEM_FR_AME_MALOCOEUR                0x25aaceddu /* âme : Âme Malocœur */
#define YW3_ITEM_FR_AME_W_KONGMING               0xbe814dfbu /* âme : Âme W. Kongming */
#define YW3_ITEM_FR_AME_SQUARLETT                0x52adfe4bu /* âme : Âme Squarlett */
#define YW3_ITEM_FR_AME_MARGOTH                  0xcba4aff1u /* âme : Âme Margoth */
#define YW3_ITEM_FR_AME_NAVIGARMATEUR            0xbca39f67u /* âme : Âme Navigarmateur */
#define YW3_ITEM_FR_AME_MAUDESTIQUE              0x2c1c82f6u /* âme : Âme Maudestique */
#define YW3_ITEM_FR_AME_BARATINA                 0x12d3badau /* âme : Âme Baratina */
#define YW3_ITEM_FR_AME_CYMBALINE                0xf1c0db3cu /* âme : Âme Cymbaline */
#define YW3_ITEM_FR_AME_CORNIOT                  0x5b1bb260u /* âme : Âme Corniot */
#define YW3_ITEM_FR_AME_BICORNIOT                0x3bdc3b85u /* âme : Âme Bicorniot */
#define YW3_ITEM_FR_AME_CERBEBERT                0x4cdb0b13u /* âme : Âme Cerbébert */
#define YW3_ITEM_FR_AME_PLEURAPLUIE              0xd5d25aa9u /* âme : Âme Pleurapluie */
#define YW3_ITEM_FR_AME_GAMBETH                  0xa2d56a3fu /* âme : Âme Gambeth */
#define YW3_ITEM_FR_AME_CHAGELLAN                0x3cb1ff9cu /* âme : Âme Chagellan */
#define YW3_ITEM_FR_AME_MULANGEUR                0x4bb6cf0au /* âme : Âme Mulangeur */
#define YW3_ITEM_FR_AME_AILEXAGERE               0x95ac1e38u /* âme : Âme Ailexagère */
#define YW3_ITEM_FR_AME_BONNETO                  0xd2bf9eb0u /* âme : Âme Bonneto */
#define YW3_ITEM_FR_AME_JAVABIEN                 0xa5b8ae26u /* âme : Âme Javabien */
#define YW3_ITEM_FR_AME_SABRI                    0x3507b3b7u /* âme : Âme Sabri */
#define YW3_ITEM_FR_AME_OROX                     0x42008321u /* âme : Âme Orox */
#define YW3_ITEM_FR_AME_KOMAK                    0x749dad42u /* âme : Âme Komak */
#define YW3_ITEM_FR_AME_SUPERFOUETAR             0x039a9dd4u /* âme : Âme Superfouétar */
#define YW3_ITEM_FR_AME_HADESPOTE                0x9a93cc6eu /* âme : Âme Hadespote */
#define YW3_ITEM_FR_AME_DIABLOTINE               0xed94fcf8u /* âme : Âme Diablotine */
#define YW3_ITEM_FR_AME_DUC_DELAFEUILLE          0x73f0695bu /* âme : Âme Duc Delafeuille */
#define YW3_ITEM_FR_AME_STEUF                    0x04f759cdu /* âme : Âme Steuf */
#define YW3_ITEM_FR_AME_CRANEIDOSC               0x9dfe0877u /* âme : Âme Crânéidosc. */
#define YW3_ITEM_FR_AME_VOLATRISTE               0xeaf938e1u /* âme : Âme Volatriste */
#define YW3_ITEM_FR_AME_EDDYLAPID                0x7a462570u /* âme : Âme Eddylapid */
#define YW3_ITEM_FR_AME_FEUILDECHOU              0x0d4115e6u /* âme : Âme Feuildechou */
#define YW3_ITEM_FR_AME_DIEGOISTE                0x6d869c03u /* âme : Âme Diegoïste */
#define YW3_ITEM_FR_AME_ZAZEL                    0x62b94e55u /* âme : Âme Zazel */
#define YW3_ITEM_FR_AME_HEAUMER                  0x1a81ac95u /* âme : Âme Heaumer */
#define YW3_ITEM_FR_AME_NANPART                  0x8388fd2fu /* âme : Âme Nanpart */
#define YW3_ITEM_FR_AME_HAUBER                   0xf48fcdb9u /* âme : Âme Hauber */
#define YW3_ITEM_FR_AME_ANGHIHIHILLE             0x6aeb581au /* âme : Âme Anghihihille */
#define YW3_ITEM_FR_AME_MEROUBADOUR              0x1dec688cu /* âme : Âme Méroubadour */
#define YW3_ITEM_FR_AME_URNACONDA                0x84e53936u /* âme : Âme Urnaconda */
#define YW3_ITEM_FR_AME_BUSHIDOS                 0xf3e209a0u /* âme : Âme Bushidos */
#define YW3_ITEM_FR_AME_PASSPA                   0x635d1431u /* âme : Âme Passpa */
#define YW3_ITEM_FR_AME_GRANPART                 0x145a24a7u /* âme : Âme Granpart */
#define YW3_ITEM_FR_AME_FANFANFARON              0x46abcfc0u /* âme : Âme Fanfanfaron */
#define YW3_ITEM_FR_AME_ORQANOS                  0x31acff56u /* âme : Âme Orqanos */
#define YW3_ITEM_FR_AME_GROMEL                   0x6fa44e9fu /* âme : Âme Gromel */
#define YW3_ITEM_FR_AME_VITO                     0xa8a5aeecu /* âme : Âme Vito */
#define YW3_ITEM_FR_AME_APELICAIN                0xdfa29e7au /* âme : Âme Apélicain */
#define YW3_ITEM_FR_AME_QUESACOURT               0x41c60bd9u /* âme : Âme Quésacourt */
#define YW3_ITEM_FR_AME_JETNYAN                  0x36c13b4fu /* âme : Âme Jetnyan */
#define YW3_ITEM_FR_AME_SHURIKENNY               0xafc86af5u /* âme : Âme Shurikenny */
#define YW3_ITEM_FR_AME_FAUSTILLE                0xd8cf5a63u /* âme : Âme Faustille */
#define YW3_ITEM_FR_AME_SURVOLT                  0x487047f2u /* âme : Âme Survolt */
#define YW3_ITEM_FR_AME_SUPERVOLT                0x3f777764u /* âme : Âme Supervolt */
#define YW3_ITEM_FR_AME_PEPESBROUF               0x28b7ce17u /* âme : Âme Pépésbrouf */
#define YW3_ITEM_FR_AME_DAGAMBERGE               0xb1be9fadu /* âme : Âme Dagamberge */
#define YW3_ITEM_FR_AME_BARBUZZ                  0xf6c973e0u /* âme : Âme Barbuzz */
#define YW3_ITEM_FR_AME_DIAMANYAN                0xc6b9af3bu /* âme : Âme Diamanyan */
#define YW3_ITEM_FR_AME_SAPHINYAN                0x58dd3a98u /* âme : Âme Saphinyan */
#define YW3_ITEM_FR_AME_EMERANYAN                0x2fda0a0eu /* âme : Âme Émeranyan */
#define YW3_ITEM_FR_AME_RUBINYAN                 0xb6d35bb4u /* âme : Âme Rubinyan */
#define YW3_ITEM_FR_AME_TOPANYAN                 0xc1d46b22u /* âme : Âme Topanyan */
#define YW3_ITEM_FR_AME_JAVAMAL                  0x516b76b3u /* âme : Âme Javamal */
#define YW3_ITEM_FR_AME_SUMOCHI                  0x266c4625u /* âme : Âme Sumochi */
#define YW3_ITEM_FR_AME_DARABAJOIE               0xd828e24eu /* âme : Âme Darabajoie */
#define YW3_ITEM_FR_AME_CHIPERPIOU               0xaf2fd2d8u /* âme : Âme Chiperpiou */
#define YW3_ITEM_FR_AME_PIOUBIDOU                0x36268362u /* âme : Âme Pioubidou */
#define YW3_ITEM_FR_AME_HUMAINEQUIN              0x4121b3f4u /* âme : Âme Humainequin */
#define YW3_ITEM_FR_AME_YOGARATOI                0x3e932d00u /* âme : Âme Yogaratoi */
#define YW3_ITEM_FR_AME_DARUMASTAR               0xdf452657u /* âme : Âme Darumastar */
#define YW3_ITEM_FR_AME_GORUMA                   0xa84216c1u /* âme : Âme Goruma */
#define YW3_ITEM_FR_AME_RAPIAF                   0x314b477bu /* âme : Âme Rapiaf */
#define YW3_ITEM_FR_AME_CROCHO                   0x464c77edu /* âme : Âme Crocho */
#define YW3_ITEM_FR_AME_BUCHINYAN                0xd6f36a7cu /* âme : Âme Buchinyan */
#define YW3_ITEM_FR_AME_TEMPURASAN               0xa1f45aeau /* âme : Âme Tempurasan */
#define YW3_ITEM_FR_AME_WOBBLENYAN               0xc133d30fu /* âme : Âme Wobblenyan */
#define YW3_ITEM_FR_AME_SATANDRE                 0xb634e399u /* âme : Âme Satandre */
#define YW3_ITEM_FR_AME_LULUGUBRE                0x2f3db223u /* âme : Âme Lulugubre */
#define YW3_ITEM_FR_AME_HATILA                   0x583a82b5u /* âme : Âme Hâtila */
#define YW3_ITEM_FR_AME_NAVETERAN                0xc65e1716u /* âme : Âme Navétéran */
#define YW3_ITEM_FR_AME_AUBERCHOUINE             0xb1592780u /* âme : Âme Auberchouine */
#define YW3_ITEM_FR_AME_FLAGESTE                 0x2850763au /* âme : Âme Flagesté */
#define YW3_ITEM_FR_AME_CEODIEUX                 0xd09d4c2cu /* âme : Âme Céodieux */
#define YW3_ITEM_FR_AME_PADELOU                  0x5f5746acu /* âme : Âme Padelou */
#define YW3_ITEM_FR_AME_DAMONA                   0xcfe85b3du /* âme : Âme Damona */
#define YW3_ITEM_FR_AME_HENNIMI                  0xb8ef6babu /* âme : Âme Hennimi */
#define YW3_ITEM_FR_AME_MALTESSE                 0x11330271u /* âme : Âme Maltesse */
#define YW3_ITEM_FR_AME_FIELIPPINE               0x663432e7u /* âme : Âme Fielippine */
#define YW3_ITEM_FR_AME_COCO_BARJO               0x39fee919u /* âme : Âme Coco Barjo */
#define YW3_ITEM_FR_AME_TREPIGNO                 0xff3d635du /* âme : Âme Trépigno */
#define YW3_ITEM_FR_AME_AGONIGIRI                0x883a53cbu /* âme : Âme Agonigiri */
#define YW3_ITEM_FR_AME_ZERBERKER                0x165ec668u /* âme : Âme Zerberker */
#define YW3_ITEM_FR_AME_SIRE_DRAGON              0x6159f6feu /* âme : Âme Sire Dragon */
#define YW3_ITEM_FR_AME_DRAGO                    0xf850a744u /* âme : Âme Dragô */
#define YW3_ITEM_FR_AME_ONIGIRIX                 0x8f5797d2u /* âme : Âme Onigirix */
#define YW3_ITEM_FR_AME_ROBONYAN_F               0x1fe88a43u /* âme : Âme Robonyan F */
#define YW3_ITEM_FR_AME_POPCORNE                 0x68efbad5u /* âme : Âme Popcorne */
#define YW3_ITEM_FR_AME_SUPRARACHNUS             0x08283330u /* âme : Âme Suprarachnus */
#define YW3_ITEM_FR_AME_KOMA_SUN_CE              0x7f2f03a6u /* âme : Âme Koma. Sun Ce */
#define YW3_ITEM_FR_AME_HOTEI                    0xe626521cu /* âme : Âme Hotei */
#define YW3_ITEM_FR_AME_VOCIFERO                 0x18a37e09u /* âme : Âme Vociféro */
#define YW3_ITEM_FR_AME_HIIIVON                  0xadeab869u /* âme : Âme Hiiivon */
#define YW3_ITEM_FR_AME_MLLE_COUCOU              0x9121628au /* âme : Âme Mlle Coucou */
#define YW3_ITEM_FR_AME_RALTESSE                 0x0f45f729u /* âme : Âme Raltesse */
#define YW3_ITEM_FR_AME_AFRONAUTE                0x7842c7bfu /* âme : Âme Afronaute */
#define YW3_ITEM_FR_AME_AMIRAL                   0xe14b9605u /* âme : Âme Âmiral */
#define YW3_ITEM_FR_AME_MLLE_COURROUX            0x964ca693u /* âme : Âme Mlle Courroux */
#define YW3_ITEM_FR_AME_PR_PLUMAGE               0x06f3bb02u /* âme : Âme Pr Plumage */
#define YW3_ITEM_FR_AME_BOBDRUCHE                0x71f48b94u /* âme : Âme Bobdruche */
#define YW3_ITEM_FR_AME_ROI_JIBANYAN             0x230560f3u /* âme : Âme Roi Jibanyan */
#define YW3_ITEM_FR_AME_OCTORBOT                 0x1b65f6f1u /* âme : Âme Octorbot */
#define YW3_ITEM_FR_AME_KYUBOT                   0x6c62c667u /* âme : Âme Kyubot */
#define YW3_ITEM_FR_AME_SUPERNOEL                0x54025065u /* âme : Âme Supernoël */
#define YW3_ITEM_FR_AME_MYTHOVNI                 0xcd0b01dfu /* âme : Âme Mythovni */
#define YW3_ITEM_FR_AME_FLUORENCE                0xba0c3149u /* âme : Âme Fluorence */
#define YW3_ITEM_FR_AME_TRIPTYK                  0x2468a4eau /* âme : Âme Triptyk */
#define YW3_ITEM_FR_AME_DRACONFUS                0x536f947cu /* âme : Âme Draconfus */
#define YW3_ITEM_FR_AME_ROBOCAP                  0xca66c5c6u /* âme : Âme Robocap */
#define YW3_ITEM_FR_AME_ROBOKOMA                 0xbd61f550u /* âme : Âme Robokoma */
#define YW3_ITEM_FR_AME_ROBOPAPETI               0x2ddee8c1u /* âme : Âme Robopapéti */
#define YW3_ITEM_FR_AME_ROBOCORNIOT              0x5ad9d857u /* âme : Âme Robocorniot */
#define YW3_ITEM_FR_AME_ROBONOKO                 0x3a1e51b2u /* âme : Âme Robonoko */
#define YW3_ITEM_FR_AME_ROBODRACOU               0x4d196124u /* âme : Âme Robodracou */
#define YW3_ITEM_FR_AME_PAPI_TALISTE             0xd410309eu /* âme : Âme Papi Taliste */
#define YW3_ITEM_FR_AME_WIBBLEKOMA               0xa3170008u /* âme : Âme Wibblekoma */
#define YW3_ITEM_FR_AME_MOCHIMACHO               0x3d7395abu /* âme : Âme Mochimacho */
#define YW3_ITEM_FR_AME_RENGAINAEL               0x4a74a53du /* âme : Âme Rengainaël */
#define YW3_ITEM_FR_AME_TAI_BASSE                0xd37df487u /* âme : Âme Taï basse */
#define YW3_ITEM_FR_AME_ORIDJINN                 0x34c5d980u /* âme : Âme Oridjinn */
#define YW3_ITEM_FR_AME_HORRIDJINN               0x43c2e916u /* âme : Âme Horridjinn */
#define YW3_ITEM_FR_AME_TERMINYANATOR            0xab451647u /* âme : Âme Terminyanator */
#define YW3_ITEM_FR_AME_KOALANYAN                0x8cb72f79u /* âme : Âme Koalanyan */
#define YW3_ITEM_FR_AME_PITOU                    0x755fc775u /* âme : Âme Pitou */
#define YW3_ITEM_FR_AME_CHOUBIDOU                0x0258f7e3u /* âme : Âme Choubidou */
#define YW3_ITEM_FR_AME_MAUDICKO                 0x9b51a659u /* âme : Âme Maudicko */
#define YW3_ITEM_FR_AME_PAPY_CHARLES             0xec5696cfu /* âme : Âme Papy Charles */
#define YW3_ITEM_FR_AME_MOG_NYAN                 0x7232036cu /* âme : Âme Mog-nyan */
#define YW3_ITEM_FR_AME_EXTRABUKI                0x053533fau /* âme : Âme Extrabuki */
#define YW3_ITEM_FR_AME_TOMNYAN                  0xeb3b52d6u /* âme : Âme Tomnyan */
#define YW3_ITEM_FR_AME_KOMAVENTUR               0x7b844f47u /* âme : Âme Komaventur. */
#define YW3_ITEM_FR_AME_CHIHUAGLAGLA             0x0c837fd1u /* âme : Âme Chihuaglagla */
#define YW3_ITEM_FR_AME_FRERES_TOPLA             0x6c44f634u /* âme : Âme frères Topla */
#define YW3_ITEM_FR_AME_SEULIMANE                0x1b43c6a2u /* âme : Âme Seulimane */
#define YW3_ITEM_FR_AME_FROAHUAHUA               0x824a9718u /* âme : Âme Froahuahua */
#define YW3_ITEM_FR_AME_ENTOUT_HATILA            0xf54da78eu /* âme : Âme Entout' Hâtila */
#define YW3_ITEM_FR_AME_SAINCOPE                 0x6b29322du /* âme : Âme Saincope */
#define YW3_ITEM_FR_AME_DERNIER_NYAN             0x1c2e02bbu /* âme : Âme dernier Nyan. */
#define YW3_ITEM_FR_AME_MEGALOPAUL               0x8bdaeb60u /* âme : Âme Mégalopaul */
#define YW3_ITEM_FR_AME_POTACHE                  0x85275301u /* âme : Âme Potache */
#define YW3_ITEM_FR_AME_ZIKAFON                  0xf2206397u /* âme : Âme Zikafon */
#define YW3_ITEM_FR_AME_BOULET_FRIT              0x629f7e06u /* âme : Âme Boulet frit */
#define YW3_ITEM_FR_AME_LIONGUISTE               0x15984e90u /* âme : Âme Lionguiste */
#define YW3_ITEM_FR_AME_BABAROUF                 0x4769a5f7u /* âme : Âme Babarouf */
#define YW3_ITEM_FR_AME_XXL_DE_BAIN              0x306e9561u /* âme : Âme XXL de bain */
#define YW3_ITEM_FR_AME_SQUALE_MASQ              0xa967c4dbu /* âme : Âme Squale masq. */
#define YW3_ITEM_FR_AME_EL_SQUALADOR             0xde60f44du /* âme : Âme El Squalador */
#define YW3_ITEM_FR_AME_HALTELA                  0xe2ab2eaeu /* âme : Âme Haltela */
#define YW3_ITEM_FR_AME_GROVIDE                  0xceebb974u /* âme : Âme Grovide */
#define YW3_ITEM_FR_AME_MELOBE                   0x37035178u /* âme : Âme Mélobê */
#define YW3_ITEM_FR_AME_EL_GALLARDO              0xae0a00c2u /* âme : Âme El Gallardo */
#define YW3_ITEM_FR_AME_CARNANOVA                0xd90d3054u /* âme : Âme Carnanova */
#define YW3_ITEM_FR_AME_GEIGNEAU                 0x49b22dc5u /* âme : Âme Geigneau */
#define YW3_ITEM_FR_AME_GRANDE_GALLAR            0x3eb51d53u /* âme : Âme Grande Gallar. */
#define YW3_ITEM_FR_AME_PAIN_SURPRISE            0x5e7294b6u /* âme : Âme Pain surprise */
#define YW3_ITEM_FR_AME_BAMBINFLAMM              0x2975a420u /* âme : Âme Bambinflamm. */
#define YW3_ITEM_FR_AME_JIBAN_LIU_BEI            0xb07cf59au /* âme : Âme Jiban. Liu Bei */
#define YW3_ITEM_FR_AME_MEUHLINDA                0x34e3e9d3u /* âme : Âme Meuhlinda */
#define YW3_ITEM_FR_AME_HERBERT                  0xc77bc50cu /* âme : Âme Herbert */
#define YW3_ITEM_FR_AME_ORNELLA                  0x591f50afu /* âme : Âme Ornella */
#define YW3_ITEM_FR_AME_MAUDIEUSE                0x2e186039u /* âme : Âme Maudieuse */
#define YW3_ITEM_FR_AME_NARINOS                  0xb7113183u /* âme : Âme Narinos */
#define YW3_ITEM_FR_AME_CALIMEBALLE              0xc0160115u /* âme : Âme Caliméballe */
#define YW3_ITEM_FR_AME_TIMOUCHAR                0x50a91c84u /* âme : Âme Timouchar */
#define YW3_ITEM_FR_AME_BAZARONIN                0x27ae2c12u /* âme : Âme Bazaronin */
#define YW3_ITEM_FR_AME_ARBREZO                  0x18c712ccu /* âme : Âme Arbrézo */
#define YW3_ITEM_FR_AME_PROCRASTINOC             0xb9ec89e2u /* âme : Âme Procrastinoc. */
#define YW3_ITEM_FR_AME_SORNELLA                 0xd9ea8879u /* âme : Âme Sornella */
#define YW3_ITEM_FR_AME_ARBREZO_SOCIAL           0xaeedb8efu /* âme : Âme Arbrézo social */
#define YW3_ITEM_FR_AME_SINECUREUIL              0x37e4e955u /* âme : Âme Sinécureuil */
#define YW3_ITEM_FR_AME_DR_NEANT                 0x40e3d9c3u /* âme : Âme Dr Néant */
#define YW3_ITEM_FR_AME_DR_CREPUSCULE            0xde874c60u /* âme : Âme Dr Crépuscule */
#define YW3_ITEM_FR_AME_JIBANYAN_T               0x0bc88b9bu /* âme : Âme Jibanyan T */
#define YW3_ITEM_FR_AME_DEADCOOL                 0xe8dbea7du /* âme : Âme Deadcool */
#define YW3_ITEM_FR_AME_TRAVIOLETTE              0xa9807cf6u /* âme : Âme Traviolette */
#define YW3_ITEM_FR_AME_NON_NON                  0x30892d4cu /* âme : Âme Non-non */
#define YW3_ITEM_FR_AME_TREMPETTA                0x478e1ddau /* âme : Âme Trempetta */
#define YW3_ITEM_FR_AME_MOUFPETE                 0xd731004bu /* âme : Âme Moufpète */
#define YW3_ITEM_FR_AME_CHARLOGNARD              0xa03630ddu /* âme : Âme Charlognard */
#define YW3_ITEM_FR_AME_THEOPPORTUN              0xc0f1b938u /* âme : Âme Théopportun */
#define YW3_ITEM_FR_AME_CRASSIELLA               0xb7f689aeu /* âme : Âme Crassiella */
#define YW3_ITEM_FR_AME_JEREMYA                  0x2effd814u /* âme : Âme Jérémya */
#define YW3_ITEM_FR_AME_VOLROULO                 0x59f8e882u /* âme : Âme Volroulo */
#define YW3_ITEM_FR_AME_TRIOPPORTUN              0xc79c7d21u /* âme : Âme Triopportun */
#define YW3_ITEM_FR_AME_TOUMOU                   0xb09b4db7u /* âme : Âme Toumou */
#define YW3_ITEM_FR_AME_LAMLAM_MOU               0x29921c0du /* âme : Âme Lamlam'mou */
#define YW3_ITEM_FR_AME_SCOLTINE                 0x5e952c9bu /* âme : Âme Scoltine */
#define YW3_ITEM_FR_AME_PETIT_PANJA              0xce2a310au /* âme : Âme Petit panja */
#define YW3_ITEM_FR_AME_POULPATOUCH              0xb92d019cu /* âme : Âme Poulpatouch */
#define YW3_ITEM_FR_AME_SAMOUMOURAI              0x1375bc28u /* âme : Âme Samoumouraï */
#define YW3_ITEM_FR_AME_BANDINYAN                0x64728cbeu /* âme : Âme Bandinyan */
#define YW3_ITEM_FR_AME_FREROSSE                 0xfd7bdd04u /* âme : Âme Frérosse */
#define YW3_ITEM_FR_AME_INISQUALE                0x8a7ced92u /* âme : Âme Inisquale */
#define YW3_ITEM_FR_AME_SCOLERIQUE               0x14187831u /* âme : Âme Scolérique */
#define YW3_ITEM_FR_AME_PANJA_SAN                0x631f48a7u /* âme : Âme Panja-san */
#define YW3_ITEM_FR_AME_POULPATER                0xfa16191du /* âme : Âme Poulpater */
#define YW3_ITEM_FR_AME_SUPERNYAN                0x7579f726u /* âme : Âme Supernyan */
#define YW3_ITEM_FR_AME_GUILLOTIN                0xa79a7cbau /* âme : Âme Guillotin */
#define YW3_ITEM_FR_AME_LUNATIO                  0x11153222u /* âme : Âme Lunatio */
#define YW3_ITEM_FR_AME_TELEMIR                  0x8d11298bu /* âme : Âme Télémir */
#define YW3_ITEM_FR_AME_GASTONG                  0x1dae341au /* âme : Âme Gastong */
#define YW3_ITEM_FR_AME_NUIROIR                  0x6aa9048cu /* âme : Âme Nuiroir */
#define YW3_ITEM_FR_AME_TRIPTIC_TAC              0x0a6e8d69u /* âme : Âme Triptic-tac */
#define YW3_ITEM_FR_AME_MAITRE_NYADA             0x7d69bdffu /* âme : Âme Maître Nyada */
#define YW3_ITEM_FR_AME_JUS_KOMASQUE             0x27881c41u /* âme : Âme Jus. komasqué */
#define YW3_ITEM_FR_AME_MALMIDAL                 0xe460ec45u /* âme : Âme Malmidal */
#define YW3_ITEM_FR_AME_ECCHINOSE                0x9367dcd3u /* âme : Âme Écchinose */
#define YW3_ITEM_FR_AME_PARASOLAL                0x0d034970u /* âme : Âme Parasolal */
#define YW3_ITEM_FR_AME_PARIASOLAL               0x7a0479e6u /* âme : Âme Pariasolal */
#define YW3_ITEM_FR_AME_EPIGERIEN                0xe30d285cu /* âme : Âme Épigerien */
#define YW3_ITEM_FR_AME_ANDRECUP                 0x940a18cau /* âme : Âme Andrécup */
#define YW3_ITEM_FR_AME_EPINYAN                  0x04b5055bu /* âme : Âme Épinyan */
#define YW3_ITEM_FR_AME_SCARASOL                 0x73b235cdu /* âme : Âme Scarasol */
#define YW3_ITEM_FR_AME_PANDORE                  0xa0f7b8a3u /* âme : Âme Pandore */
#define YW3_ITEM_FR_AME_SUSPICIONI               0x2143deaau /* âme : Âme Suspicioni */
#define YW3_ITEM_FR_AME_RAGIONI                  0x5644ee3cu /* âme : Âme Ragioni */
#define YW3_ITEM_FR_AME_BOUH                     0xcf4dbf86u /* âme : Âme Bouh */
#define YW3_ITEM_FR_AME_MABOUHL                  0xb84a8f10u /* âme : Âme Mabouhl */
#define YW3_ITEM_FR_AME_CRAMPAUD                 0x262e1ab3u /* âme : Âme Crampaud */
#define YW3_ITEM_FR_AME_BRADGUETTE               0x51292a25u /* âme : Âme Bradguette */
#define YW3_ITEM_FR_AME_DESHIRLEY                0xc8207b9fu /* âme : Âme Déshirley */
#define YW3_ITEM_FR_AME_BIBLIOTENGU              0xbf274b09u /* âme : Âme Bibliotengu */
#define YW3_ITEM_FR_AME_CONTRARIONI              0x2f985698u /* âme : Âme Contrarioni */
#define YW3_ITEM_FR_AME_MILLYEUX                 0x589f660eu /* âme : Âme Millyeux */
#define YW3_ITEM_FR_AME_PRECYEUX                 0x3858efebu /* âme : Âme Précyeux */
#define YW3_ITEM_FR_AME_MOMIGNORANTE             0x98b11ef2u /* âme : Âme Momignorante */
#define YW3_ITEM_FR_AME_AFFOLANTERNE             0x43e4d945u /* âme : Âme Affolanterne */
#define YW3_ITEM_FR_AME_SCIENTIFIBORG_Y          0x4f5fdf7du /* âme : Âme Scientifiborg Y */
#define YW3_ITEM_FR_AME_CRAVAT_EN                0xd6568ec7u /* âme : Âme Cravat'en */
#define YW3_ITEM_FR_AME_POULPETARD               0xa151be51u /* âme : Âme Poulpétard */
#define YW3_ITEM_FR_AME_ASURA                    0x3f352bf2u /* âme : Âme Asura */
#define YW3_ITEM_FR_AME_CEFASSLOPODE             0x48321b64u /* âme : Âme Céfasslopode */
#define YW3_ITEM_FR_AME_POULPULAIRE              0xd13b4adeu /* âme : Âme Poulpulaire */
#define YW3_ITEM_FR_AME_ROBONYAN                 0xa63c7a48u /* âme : Âme Robonyan */
#define YW3_ITEM_FR_AME_CRAPOP                   0x368367d9u /* âme : Âme Crapop */
#define YW3_ITEM_FR_AME_NYANCELOT                0x4184574fu /* âme : Âme Nyancelot */
#define YW3_ITEM_FR_AME_DEPOTACHE                0x7719792cu /* âme : Âme Dépotache */
#define YW3_ITEM_FR_AME_FLECHE_D_AZUR            0x001e49bau /* âme : Âme Flèche d'azur */
#define YW3_ITEM_FR_AME_ESCOFFREGRIFFE           0xefb62e64u /* âme : Âme Escoffregriffe */
#define YW3_ITEM_FR_AME_CUPISTOL                 0x99171800u /* âme : Âme Cupistol */
#define YW3_ITEM_FR_AME_LOUPEPIN                 0xee102896u /* âme : Âme Loupépin */
#define YW3_ITEM_FR_AME_OUTRANSSS                0x7074bd35u /* âme : Âme Outransss */
#define YW3_ITEM_FR_AME_JIBANYAN_B               0x07738da3u /* âme : Âme Jibanyan B */
#define YW3_ITEM_FR_AME_KOMASAN_B                0x9e7adc19u /* âme : Âme Komasan B */
#define YW3_ITEM_FR_AME_USAPYON_B                0xe97dec8fu /* âme : Âme Usapyon B */
#define YW3_ITEM_FR_AME_NUNCHUCKY                0x79c2f11eu /* âme : Âme Nunchucky */
#define YW3_ITEM_FR_AME_USAPYON                  0x0ec5c188u /* âme : Âme Usapyon */
#define YW3_ITEM_FR_AME_MEDISANSSS               0x6e02486du /* âme : Âme Médisansss */
#define YW3_ITEM_FR_AME_KOMANUBIS                0x71d2bbc7u /* âme : Âme Komanubis */
#define YW3_ITEM_FR_AME_TOUTOUIE                 0x190578fbu /* âme : Âme Toutouïe */
#define YW3_ITEM_FR_AME_MEMETAL                  0x800c2941u /* âme : Âme Mémétal */
#define YW3_ITEM_FR_AME_BABALANCE                0xf70b19d7u /* âme : Âme Babalance */
#define YW3_ITEM_FR_AME_JOJOJOYEUX               0x696f8c74u /* âme : Âme Jojojoyeux */
#define YW3_ITEM_FR_AME_RATATAM                  0x1e68bce2u /* âme : Âme Ratatam */
#define YW3_ITEM_FR_AME_TATA_AURA                0x8761ed58u /* âme : Âme Tata Aura */
#define YW3_ITEM_FR_AME_TATA_CALIN               0xf066ddceu /* âme : Âme Tata Câlin */
#define YW3_ITEM_FR_AME_NOPROBLEMO               0x60d9c05fu /* âme : Âme Noproblemo */
#define YW3_ITEM_FR_AME_LUMINOCT                 0x17def0c9u /* âme : Âme Luminoct */
#define YW3_ITEM_FR_AME_CAMAIEUL                 0x452f1baeu /* âme : Âme Camaïeul */
#define YW3_ITEM_FR_AME_MAITRE_ODEN              0x32282b38u /* âme : Âme Maître Oden */
#define YW3_ITEM_FR_AME_VALETINO                 0xab217a82u /* âme : Âme Valetino */
#define YW3_ITEM_FR_AME_LACANNE                  0xdc264a14u /* âme : Âme Lacanne */
#define YW3_ITEM_FR_AME_CANASTELLE               0x4242dfb7u /* âme : Âme Canastelle */
#define YW3_ITEM_FR_AME_CHAMEUHLLOW              0x3545ef21u /* âme : Âme Chameuhllow */
#define YW3_ITEM_FR_AME_POT_AU_MEUH              0xac4cbe9bu /* âme : Âme Pot-au-meuh */
#define YW3_ITEM_FR_AME_FICHELINE                0xdb4b8e0du /* âme : Âme Ficheline */
#define YW3_ITEM_FR_AME_DOUBLE_CROCHE            0x4bf4939cu /* âme : Âme Double croche */
#define YW3_ITEM_FR_AME_OPTIMISS                 0x3cf3a30au /* âme : Âme Optimiss */
#define YW3_ITEM_FR_AME_CHOCOBO_NYAN             0x5c342aefu /* âme : Âme Chocobo-nyan */
#define YW3_ITEM_FR_AME_DAME_USAP                0x2b331a79u /* âme : Âme Dame Usap. */
#define YW3_ITEM_FR_AME_ARISTOCORNIOT            0xfcdddbf6u /* âme : Âme Aristocorniot */
#define YW3_ITEM_FR_AME_TRECHERUBINE             0x49941d96u /* âme : Âme Trèchérubine */
#define YW3_ITEM_FR_AME_NIHILISTIK               0xb23a4bc3u /* âme : Âme Nihilistik */
#define YW3_ITEM_FR_AME_EMOUSSTIK                0xc53d7b55u /* âme : Âme Émousstik */
#define YW3_ITEM_FR_AME_PIKOR                    0x5b59eef6u /* âme : Âme Pikor */
#define YW3_ITEM_FR_AME_CHAUVEKIPEUT             0x2c5ede60u /* âme : Âme Chauvekipeut */
#define YW3_ITEM_FR_AME_GRATTOPTERE              0xb5578fdau /* âme : Âme Grattoptère */
#define YW3_ITEM_FR_AME_CHAUV_COUCOU             0xc250bf4cu /* âme : Âme Chauv'coucou */
#define YW3_ITEM_FR_AME_VAMPILOC                 0x52efa2ddu /* âme : Âme Vampiloc */
#define YW3_ITEM_FR_AME_KOMASAN                  0x25e8924bu /* âme : Âme Komasan */
#define YW3_ITEM_FR_AME_KOMAJIRO                 0xdbac3620u /* âme : Âme Komajiro */
#define YW3_ITEM_FR_AME_JENIFLAIR                0xacab06b6u /* âme : Âme Jeniflair */
#define YW3_ITEM_FR_AME_KOMAOUS                  0x35a2570cu /* âme : Âme Komaous */
#define YW3_ITEM_FR_AME_KOMISTIGRI               0x42a5679au /* âme : Âme Komistigri */
#define YW3_ITEM_FR_AME_OCTORGONE                0xdcc1f239u /* âme : Âme Octorgone */
#define YW3_ITEM_FR_AME_OCTORGOMBRE              0xabc6c2afu /* âme : Âme Octorgombre */
#define YW3_ITEM_FR_AME_MAGINYAN                 0x32cf9315u /* âme : Âme Maginyan */
#define YW3_ITEM_FR_AME_WATTSON                  0x45c8a383u /* âme : Âme Wattson */
#define YW3_ITEM_FR_AME_JUROJIN                  0xe5c6eab7u /* âme : Âme Jurojin */
#define YW3_ITEM_FR_AME_PAPA_RESS                0xd577be12u /* âme : Âme Papa Ress */
#define YW3_ITEM_FR_AME_RALBOUC                  0xa2708e84u /* âme : Âme Ralbouc */
#define YW3_ITEM_FR_AME_BASTATA                  0xc2b70761u /* âme : Âme Bastata */
#define YW3_ITEM_FR_AME_KAPPACAP                 0xb5b037f7u /* âme : Âme Kappacap */
#define YW3_ITEM_FR_AME_GRANPAPETI               0x2cb9664du /* âme : Âme Granpapéti */
#define YW3_ITEM_FR_AME_BLABLARA                 0x5bbe56dbu /* âme : Âme Blablara */
#define YW3_ITEM_FR_AME_UMILIE                   0xc5dac378u /* âme : Âme Umilie */
#define YW3_ITEM_FR_AME_CROQUIN                  0xb2ddf3eeu /* âme : Âme Croquin */
#define YW3_ITEM_FR_AME_JACQUASSEUR              0x2bd4a254u /* âme : Âme Jacquasseur */
#define YW3_ITEM_FR_AME_TRODESOLE                0x5cd392c2u /* âme : Âme Trodésolé */
#define YW3_ITEM_FR_AME_SAMUREN                  0xcc6c8f53u /* âme : Âme Samuren */
#define YW3_ITEM_FR_AME_LORD_ECIBEL              0xbb6bbfc5u /* âme : Âme Lord Écibel */
#define YW3_ITEM_FR_AME_TAUPE_MODELE             0xc9867d6du /* âme : Âme Taupe-modèle */
#define YW3_ITEM_FR_AME_APPAK                    0x12b7d61fu /* âme : Âme Appak */
#define YW3_ITEM_FR_AME_PUISSANFON               0x65b0e689u /* âme : Âme Puissanfon */
#define YW3_ITEM_FR_AME_TIMIDEMON                0xfcb9b733u /* âme : Âme Timidémon */
#define YW3_ITEM_FR_AME_BANANAR                  0x8bbe87a5u /* âme : Âme Bananar */
#define YW3_ITEM_FR_AME_PARDOMINO                0x15da1206u /* âme : Âme Pardomino */
#define YW3_ITEM_FR_AME_BARRAKEDA                0x62dd2290u /* âme : Âme Barrakéda */
#define YW3_ITEM_FR_AME_ALPINELLA                0x661202b4u /* âme : Âme Alpinella */
#define YW3_ITEM_FR_AME_JALOUSERIZ               0xfbd4732au /* âme : Âme Jalouseriz */
#define YW3_ITEM_FR_AME_ERZESTINE                0x8cd343bcu /* âme : Âme Erzestine */
#define YW3_ITEM_FR_AME_KOEUD                    0x81ce4376u /* âme : Âme Kœud */
#define YW3_ITEM_FR_AME_RESSAK                   0x1c6c5e2du /* âme : Âme Ressak */
#define YW3_ITEM_FR_AME_GRAINPERE                0x6b6b6ebbu /* âme : Âme Grainpère */
#define YW3_ITEM_FR_AME_MELONYAN                 0x0bace75eu /* âme : Âme Melonyan */
#define YW3_ITEM_FR_AME_ORANYAN                  0x7cabd7c8u /* âme : Âme Oranyan */
#define YW3_ITEM_FR_AME_KIWINYAN                 0xe5a28672u /* âme : Âme Kiwinyan */
#define YW3_ITEM_FR_AME_VIGNINYAN                0x92a5b6e4u /* âme : Âme Vigninyan */
#define YW3_ITEM_FR_AME_MARANYAN                 0x0cc12347u /* âme : Âme Maranyan */
#define YW3_ITEM_FR_AME_PASTENYAN                0x7bc613d1u /* âme : Âme Pastènyan */
#define YW3_ITEM_FR_AME_CHOCOBANANAR             0xe2cf426bu /* âme : Âme Chocobananar */
#define YW3_ITEM_FR_AME_MOMONYAN                 0x68ade643u /* âme : Âme Momonyan */
#define YW3_ITEM_FR_AME_CHIONYAN                 0x1faad6d5u /* âme : Âme Chionyan */
#define YW3_ITEM_FR_AME_CHIMPANYAN               0x86a3876fu /* âme : Âme Chimpanyan */
#define YW3_ITEM_FR_AME_FAISANYAN                0xf1a4b7f9u /* âme : Âme Faisanyan */
#define YW3_ITEM_FR_AME_FUKUROKUJU               0x92c1da21u /* âme : Âme Fukurokuju */
#define YW3_ITEM_FR_AME_SON_OEUXCELL             0x76bf7fdeu /* âme : Âme Son Œuxcell. */
#define YW3_ITEM_FR_AME_ADOLFO_JETON             0x95c872fdu /* âme : Âme Adolfo Jeton */
#define YW3_ITEM_FR_AME_BARBOKAI                 0x05776f6cu /* âme : Âme Barbokai */
#define YW3_ITEM_FR_AME_CHARIVARIZ               0x72705ffau /* âme : Âme Charivariz */
#define YW3_ITEM_FR_AME_CARQUENTIN               0x2081b49du /* âme : Âme Carquentin */
#define YW3_ITEM_FR_AME_GEEKO                    0x5786840bu /* âme : Âme Geeko */
#define YW3_ITEM_FR_AME_KYRYN                    0xce8fd5b1u /* âme : Âme Kyryn */
#define YW3_ITEM_FR_AME_KYRYCORNE                0xb988e527u /* âme : Âme Kyrycorne */
#define YW3_ITEM_FR_AME_TIMOURS                  0x27ec7084u /* âme : Âme Timours */
#define YW3_ITEM_FR_AME_AGRAISSEUR               0xc9e211a8u /* âme : Âme Agraisseur */
#define YW3_ITEM_FR_AME_PAPIXXL                  0xbee5213eu /* âme : Âme PapiXXL */
#define YW3_ITEM_FR_AME_TOFUPYON                 0x57e2e8ceu /* âme : Âme Tofupyon */
#define YW3_ITEM_FR_AME_GENIE_DU_RIRE            0x3048a532u /* âme : Âme Génie du rire */
#define YW3_ITEM_FR_AME_PHEMNISCIAN              0x4d3f5177u /* âme : Âme Phémniscian */
#define YW3_ITEM_FR_AME_COUCHTAR                 0x2e5a3cafu /* âme : Âme Couchtar */
#define YW3_ITEM_FR_AME_AMEDELEGUE               0x595d0c39u /* âme : Âme Amédélègue */
#define YW3_ITEM_FR_AME_SNOBEA                   0x399a85dcu /* âme : Âme Snobéa */
#define YW3_ITEM_FR_AME_DRACUNYAN                0x4e9db54au /* âme : Âme Dracunyan */
#define YW3_ITEM_FR_AME_NOCTAMBILL               0xd794e4f0u /* âme : Âme Noctambill */
#define YW3_ITEM_FR_AME_FORTUNE                  0xa093d466u /* âme : Âme Fortuné */
#define YW3_ITEM_FR_AME_VALET_KOMASAN            0x3ef741c5u /* âme : Âme Valet Komasan */
#define YW3_ITEM_FR_AME_PAPILLA                  0x49f07153u /* âme : Âme Papilla */
#define YW3_ITEM_FR_AME_ESPRESCHIOT              0xd0f920e9u /* âme : Âme Espreschiot */
#define YW3_ITEM_FR_AME_PAPECOLO                 0xa7fe107fu /* âme : Âme Papécolo */
#define YW3_ITEM_FR_AME_OTEMPOURMOA              0x0ca54f82u /* âme : Âme Otempourmoa */
#define YW3_ITEM_FR_AME_DEMOPHAGE                0x37410deeu /* âme : Âme Démophage */
#define YW3_ITEM_FR_AME_VAMPERIC                 0x40463d78u /* âme : Âme Vampéric */
#define YW3_ITEM_FR_AME_MME_PAPILLA              0x76db131bu /* âme : Âme Mme Papilla */
#define YW3_ITEM_FR_AME_ALOYAU_IER               0x01dc238du /* âme : Âme Aloyau Ier */
#define YW3_ITEM_FR_AME_ARAMIS_TAIRE             0x98d57237u /* âme : Âme Aramis Taire */
#define YW3_ITEM_FR_AME_BAMBINCROY               0xefd242a1u /* âme : Âme Bambincroy. */
#define YW3_ITEM_FR_AME_TATARTELETTE             0x71b6d702u /* âme : Âme Tatartelette */
#define YW3_ITEM_FR_AME_SLURPENT                 0x06b1e794u /* âme : Âme Slurpent */
#define YW3_ITEM_FR_AME_SODARTHA                 0x9fb8b62eu /* âme : Âme Sodartha */
#define YW3_ITEM_FR_AME_BAMBINSUPP               0xe8bf86b8u /* âme : Âme Bambinsupp. */
#define YW3_ITEM_FR_AME_GRAFFAEL                 0x78009b29u /* âme : Âme Graffaël */
#define YW3_ITEM_FR_AME_DAIKOKUTEN               0x0f07abbfu /* âme : Âme Daikokuten */
#define YW3_ITEM_FR_AME_SUINTHAN                 0x6fc0225au /* âme : Âme Suinthan */
#define YW3_ITEM_FR_AME_SAVANTARD                0x611baa68u /* âme : Âme Savantard */
#define YW3_ITEM_FR_AME_IMADJINN                 0x161c9afeu /* âme : Âme Imadjinn */
#define YW3_ITEM_FR_AME_TATINMARRE               0x44ed7199u /* âme : Âme Tatinmarre */
#define YW3_ITEM_FR_AME_RATON_G                  0x33ea410fu /* âme : Âme Raton g. */
#define YW3_ITEM_FR_AME_BLEUN_DE_BAIN            0xaae310b5u /* âme : Âme Bleun. de bain */
#define YW3_ITEM_FR_AME_PAPANA_SPLIT             0xdde42023u /* âme : Âme Papana Split */
#define YW3_ITEM_FR_AME_ANTOILETTE               0x4380b580u /* âme : Âme Antoilette */
#define YW3_ITEM_FR_AME_M_SPIOCHE                0xdaed88ffu /* âme : Âme M. Spioche */
#define YW3_ITEM_FR_AME_SAMOUSSRAI               0x34878516u /* âme : Âme Samoussrai */
#define YW3_ITEM_FR_AME_SALE_DE_BAIN             0xad8ed4acu /* âme : Âme Sale de bain */
#define YW3_ITEM_FR_AME_GALE_DE_BAIN             0xda89e43au /* âme : Âme Gale de bain */
#define YW3_ITEM_FR_AME_RONIMPEC                 0x4a36f9abu /* âme : Âme Ronimpec */
#define YW3_ITEM_FR_AME_SAILORNYAN               0x3d31c93du /* âme : Âme Sailornyan */
#define YW3_ITEM_FR_AME_BRICOLOS                 0x5df640d8u /* âme : Âme Bricolos */
#define YW3_ITEM_FR_AME_CAMELIA                  0x2af1704eu /* âme : Âme Camélia */
#define YW3_ITEM_FR_AME_CORAILLINE               0xb3f821f4u /* âme : Âme Corailline */
#define YW3_ITEM_FR_AME_SUSHINYAN                0xc4ff1162u /* âme : Âme Sushinyan */
#define YW3_ITEM_FR_AME_KOMASAN_T                0x7ccfbb0du /* âme : Âme Komasan T */
#define YW3_ITEM_FR_AME_NORMALINE                0x7f0933f5u /* âme : Âme Normaline */
#define YW3_ITEM_FR_AME_BRUMETTE                 0x5a9b84c1u /* âme : Âme Brumette */
#define YW3_ITEM_FR_AME_BRUMELLA                 0x2d9cb457u /* âme : Âme Brumella */
#define YW3_ITEM_FR_AME_FUMELLA                  0xb495e5edu /* âme : Âme Fumella */
#define YW3_ITEM_FR_AME_SABRILLE                 0xc392d57bu /* âme : Âme Sabrille */
#define YW3_ITEM_FR_AME_PFFFUJI                  0x532dc8eau /* âme : Âme Pfffuji */
#define YW3_ITEM_FR_AME_FOURCHELANGUE            0x242af87cu /* âme : Âme Fourchelangue */
#define YW3_ITEM_FR_AME_TETE_DE_LARD             0xda6e5c17u /* âme : Âme Tête de lard */
#define YW3_ITEM_FR_AME_KYUBI                    0xad696c81u /* âme : Âme Kyubi */
#define YW3_ITEM_FR_AME_KOMASAN_S                0x34603d3bu /* âme : Âme Komasan S */
#define YW3_ITEM_FR_AME_CHO_CHO                  0x43670dadu /* âme : Âme Cho-cho */
#define YW3_ITEM_FR_AME_TENGUROU                 0xdd03980eu /* âme : Âme Tengurou */
#define YW3_ITEM_FR_AME_VEXTURGEON               0xaa04a898u /* âme : Âme Vexturgeon */
#define YW3_ITEM_FR_AME_VIPETESEC                0x330df922u /* âme : Âme Vipètesec */
#define YW3_ITEM_FR_AME_JIBAKOMA                 0x440ac9b4u /* âme : Âme Jibakoma */
#define YW3_ITEM_FR_AME_KRAKATOUAAAH             0xd4b5d425u /* âme : Âme Krakatouaaah */
#define YW3_ITEM_FR_AME_BISHAMONTEN              0xa3b2e4b3u /* âme : Âme Bishamonten */
#define YW3_ITEM_FR_AME_MORVOBEC                 0xc3756d56u /* âme : Âme Morvobec */
#define YW3_ITEM_FR_AME_HUMIDON                  0xb4725dc0u /* âme : Âme Humidon */
#define YW3_ITEM_FR_AME_MURHAINE                 0x2d7b0c7au /* âme : Âme Murhaine */
#define YW3_ITEM_FR_AME_SABRUINE                 0x5a7c3cecu /* âme : Âme Sabruine */
#define YW3_ITEM_FR_AME_V_DE_GAMIAOU             0xc418a94fu /* âme : Âme V. de Gamiaou */
#define YW3_ITEM_FR_AME_DELUJIEN                 0xb31f99d9u /* âme : Âme Délujien */
#define YW3_ITEM_FR_AME_SAUMHONNI                0x2a16c863u /* âme : Âme Saumhonni */
#define YW3_ITEM_FR_AME_CARPITAINE               0x5d11f8f5u /* âme : Âme Carpitaine */
#define YW3_ITEM_FR_AME_OGRALOS                  0xcdaee564u /* âme : Âme Ogralos */
#define YW3_ITEM_FR_AME_ENTRAINETTE              0xbaa9d5f2u /* âme : Âme Entraînette */
#define YW3_ITEM_FR_AME_EBISU                    0x17f8c09au /* âme : Âme Ebisu */
#define YW3_ITEM_FR_AME_ATHLAITUE                0x7ba27f14u /* âme : Âme Athlaitue */
#define YW3_ITEM_FR_AME_FANTIMORE                0x5e54a4e5u /* âme : Âme Fantimoré */
#define YW3_ITEM_FR_AME_PADREZO                  0x60fff00cu /* âme : Âme Padrézo */
#define YW3_ITEM_FR_AME_CLIC_BULL                0xf9f6a1b6u /* âme : Âme Clic-bull */
#define YW3_ITEM_FR_AME_EMETTOR                  0x8ef19120u /* âme : Âme Émettor */
#define YW3_ITEM_FR_AME_MISTERRE                 0x10950483u /* âme : Âme Misterre */
#define YW3_ITEM_FR_AME_KOMAJIRO_S               0x67923415u /* âme : Âme Komajiro S */
#define YW3_ITEM_FR_AME_PARANTONN                0xfe9b65afu /* âme : Âme Parantonn */
#define YW3_ITEM_FR_AME_T_ENERGISON              0x899c5539u /* âme : Âme T. Energison */
#define YW3_ITEM_FR_AME_KOMASTAR                 0x192348a8u /* âme : Âme Komastar */
#define YW3_ITEM_FR_AME_EGARE_DARE               0x6e24783eu /* âme : Âme Égare-dare */
#define YW3_ITEM_FR_AME_AVALLEE                  0x0ee3f1dbu /* âme : Âme Avallée */
#define YW3_ITEM_FR_AME_AXELERATOR               0x79e4c14du /* âme : Âme Axelérator */
#define YW3_ITEM_FR_AME_BARBUCHERON              0xe0ed90f7u /* âme : Âme Barbucheron */
#define YW3_ITEM_FR_AME_CHARIVARI                0x97eaa061u /* âme : Âme Charivari */
#define YW3_ITEM_FR_AME_MONT_MERCI               0x098e35c2u /* âme : Âme Mont merci */
#define YW3_ITEM_FR_AME_JEAN_MECHEL              0x7e890554u /* âme : Âme Jean-Mèchel */
#define YW3_ITEM_FR_AME_MATCHOU                  0xe78054eeu /* âme : Âme Matchou */
#define YW3_ITEM_FR_AME_FRYZEUR                  0x90876478u /* âme : Âme Fryzeur */
#define YW3_ITEM_FR_AME_ANTITAIE                 0x003879e9u /* âme : Âme Antitaie */
#define YW3_ITEM_FR_AME_TOUTOURNEMAL             0x773f497fu /* âme : Âme Toutournemal */
#define YW3_ITEM_FR_AME_ANGELIK                  0x25cea218u /* âme : Âme Angélik */
#define YW3_ITEM_FR_AME_BLIZZARIA                0x52c9928eu /* âme : Âme Blizzaria */
#define YW3_ITEM_FR_AME_KONGEL                   0xcbc0c334u /* âme : Âme Kongel */
#define YW3_ITEM_FR_AME_MATA_HASE                0xbcc7f3a2u /* âme : Âme Mata Hase */
#define YW3_ITEM_FR_AME_BLANCHE_HASE             0x22a36601u /* âme : Âme Blanche Hase */
#define YW3_ITEM_FR_AME_BLIZZIE                  0x1fceba10u /* âme : Âme Blizzie */
#define YW3_ITEM_FR_AME_CIGALOPIN                0x55a45697u /* âme : Âme Cigalopin */
#define YW3_ITEM_FR_AME_CIGAILLARD               0xccad072du /* âme : Âme Cigaillard */
#define YW3_ITEM_FR_AME_FLAMENTE                 0xbbaa37bbu /* âme : Âme Flamente */
#define YW3_ITEM_FR_AME_VOLIBRIUS                0x2b152a2au /* âme : Âme Volibrius */
#define YW3_ITEM_FR_AME_EGARONI                  0x5c121abcu /* âme : Âme Égaroni */
#define YW3_ITEM_FR_AME_ONISOI                   0x3cd59359u /* âme : Âme Onisoi */
#define YW3_ITEM_FR_AME_TENGUBRE                 0x4bd2a3cfu /* âme : Âme Tengubre */
#define YW3_ITEM_FR_AME_YVANTOUSE                0xd2dbf275u /* âme : Âme Yvantouse */
#define YW3_ITEM_FR_AME_TENGU                    0xa5dcc2e3u /* âme : Âme Tengu */
#define YW3_ITEM_FR_AME_ED_MEMOIRE               0x3bb85740u /* âme : Âme Ed Mémoire */
#define YW3_ITEM_FR_AME_TENGURIGINAL             0x4cbf67d6u /* âme : Âme Tenguriginal */
#define YW3_ITEM_FR_AME_CASTELIUS_II             0xd5b6366cu /* âme : Âme Castelius II */
#define YW3_ITEM_FR_AME_CASTELIUS_III            0xa2b106fau /* âme : Âme Castelius III */
#define YW3_ITEM_FR_AME_CASTELIUS_I              0x320e1b6bu /* âme : Âme Castelius I */
#define YW3_ITEM_FR_AME_ORONYAN                  0x45092bfdu /* âme : Âme Oronyan */
#define YW3_ITEM_FR_AME_SORCOPHAGE               0x4ef9d98fu /* âme : Âme Sorcophage */
#define YW3_ITEM_FR_AME_CASTELIUS_MAX            0x7394059eu /* âme : Âme Castelius Max */
#define YW3_ITEM_FR_AME_PLATINOS                 0x04933508u /* âme : Âme Platinos */
#define YW3_ITEM_FR_AME_SUPEROBONYAN             0x9d9a64b2u /* âme : Âme Superobonyan */
#define YW3_ITEM_FR_AME_WHISPER                  0xea9d5424u /* âme : Âme Whisper */
#define YW3_ITEM_FR_AME_WHISPOCRATES             0x74f9c187u /* âme : Âme Whispocrates */
#define YW3_ITEM_FR_AME_WOKO                     0x03fef111u /* âme : Âme Woko */
#define YW3_ITEM_FR_AME_PAGNO                    0x9af7a0abu /* âme : Âme Pagno */
#define YW3_ITEM_FR_AME_WERNER_AVIF              0xedf0903du /* âme : Âme Werner Avif */
#define YW3_ITEM_FR_AME_ALFONCEO                 0x7d4f8dacu /* âme : Âme Alfoncéo */
#define YW3_ITEM_FR_AME_JIBANYAN_S               0x0a48bd3au /* âme : Âme Jibanyan S */
#define YW3_ITEM_FR_AME_KAPPALOHA                0x6a8f34dfu /* âme : Âme Kappaloha */
#define YW3_ITEM_FR_AME_DEDE                     0x1d880449u /* âme : Âme Dédé */
#define YW3_ITEM_FR_AME_DEDESTIN                 0x848155f3u /* âme : Âme Dédestin */
#define YW3_ITEM_FR_AME_PARADOXA                 0xf3866565u /* âme : Âme Paradoxa */
#define YW3_ITEM_FR_AME_POTAUMOROSE              0x6de2f0c6u /* âme : Âme Potaumorose */
#define YW3_ITEM_FR_AME_INSOMNELLE               0x1ae5c050u /* âme : Âme Insomnelle */
#define YW3_ITEM_FR_AME_GROLOS                   0x83ec91eau /* âme : Âme Grolos */
#define YW3_ITEM_FR_AME_ANGE_GARUD               0xf4eba17cu /* âme : Âme Ange garud. */
#define YW3_ITEM_FR_AME_AS_DE_NYAN               0x6454bcedu /* âme : Âme As de nyan */
#define YW3_ITEM_FR_AME_HOV_CAO_CAO              0xfbb01fefu /* âme : Âme Hov. Cao Cao */
#define YW3_ITEM_FR_AME_TORTICO                  0x13538c7bu /* âme : Âme Tortico */
#define YW3_ITEM_FR_AME_TENDINO                  0x41a2671cu /* âme : Âme Tendino */
#define YW3_ITEM_FR_AME_CONTRACTO                0x36a5578au /* âme : Âme Contracto */
#define YW3_ITEM_FR_AME_LOUBARBARE               0xafac0630u /* âme : Âme Loubarbare */
#define YW3_ITEM_FR_AME_RACAID                   0xd8ab36a6u /* âme : Âme Racaïd */
#define YW3_ITEM_FR_AME_DENTE                    0x46cfa305u /* âme : Âme Dente */
#define YW3_ITEM_FR_AME_SHOGUNYAN                0x31c89393u /* âme : Âme Shogunyan */
#define YW3_ITEM_FR_AME_GORGOUILLE               0xa8c1c229u /* âme : Âme Gorgouille */
#define YW3_ITEM_FR_AME_CYRUSTRE                 0xdfc6f2bfu /* âme : Âme Cyrustre */
#define YW3_ITEM_FR_AME_BON_HUIII                0x4f79ef2eu /* âme : Âme Bon-huiii */
#define YW3_ITEM_FR_AME_VERRASCIBLE              0x387edfb8u /* âme : Âme Verrascible */
#define YW3_ITEM_FR_AME_KINTARONYAN              0x58b9565du /* âme : Âme Kintaronyan */
#define YW3_ITEM_FR_AME_HOVERNYAN_S              0x15be7ec3u /* âme : Âme Hovernyan S */
#define YW3_ITEM_FR_AME_SHIVATENGUER             0x68c98a86u /* âme : Âme Shivatenguer. */
#define YW3_ITEM_FR_AME_ANTONNERRE               0x2fbe66cbu /* âme : Âme Antonnerre */
#define YW3_ITEM_FR_AME_YOKOEIL                  0xb6b73771u /* âme : Âme Yokœil */
#define YW3_ITEM_FR_AME_BARAKABO                 0xc1b007e7u /* âme : Âme Barakabo */
#define YW3_ITEM_FR_AME_CIGAZOUILLE              0x5fd49244u /* âme : Âme Cigazouille */
#define YW3_ITEM_FR_AME_MEPHITO                  0x28d3a2d2u /* âme : Âme Méphito */
#define YW3_ITEM_FR_AME_BATTANT                  0xb1daf368u /* âme : Âme Battant */
#define YW3_ITEM_FR_AME_USA_ZHONGDA              0xc6ddc3feu /* âme : Âme Usa. Zhongda */
#define YW3_ITEM_FR_AME_BENZAITEN                0x5662de6fu /* âme : Âme Benzaiten */
#define YW3_ITEM_FR_AME_ROI_POURKOID             0x9fdcdaebu /* âme : Âme Roi Pourkoid. */
#define YW3_ITEM_FR_AME_ZOMBIGOUT                0x338e2dcau /* âme : Âme Zombigoût */
#define YW3_ITEM_FR_AME_GAGALURIN                0x2165eef9u /* âme : Âme Gagalurin */
#define YW3_ITEM_FR_AME_BABABOU                  0xdf214a92u /* âme : Âme Bababou */
#define YW3_ITEM_FR_AME_NORIPOP                  0xa8267a04u /* âme : Âme Noripop */
#define YW3_ITEM_FR_AME_WAKAPOEIRA               0x312f2bbeu /* âme : Âme Wakapoeira */
#define YW3_ITEM_FR_AME_SALSALGA                 0x46281b28u /* âme : Âme Salsalga */
#define YW3_ITEM_FR_AME_PEGAZ                    0xd84c8e8bu /* âme : Âme Pégaz */
#define YW3_ITEM_FR_AME_MARCOGNITO               0xaf4bbe1du /* âme : Âme Marcognito */
#define YW3_ITEM_FR_AME_METAUREAULOG             0x3642efa7u /* âme : Âme Métaureaulog */
#define YW3_ITEM_FR_AME_METAREAULOG              0x4145df31u /* âme : Âme Métaréaulog */
#define YW3_ITEM_FR_AME_MOINON                   0xd1fac2a0u /* âme : Âme Moinon */
#define YW3_ITEM_FR_AME_MAINDECIS                0xa6fdf236u /* âme : Âme Maindécis */
#define YW3_ITEM_FR_AME_MARCEAUTERELLE           0xc63a7bd3u /* âme : Âme Marceauterelle */
#define YW3_ITEM_FR_AME_TOURNEBOUL               0xb13d4b45u /* âme : Âme Tourneboul */
#define YW3_ITEM_FR_AME_NINJAMEVU                0x28341affu /* âme : Âme Ninjamévu */
#define YW3_ITEM_FR_AME_NIHILO                   0x5f332a69u /* âme : Âme Nihilo */
#define YW3_ITEM_FR_AME_HOVERNYAN                0xc157bfcau /* âme : Âme Hovernyan */
#define YW3_ITEM_FR_AME_TAURACLE                 0xb6508f5cu /* âme : Âme Tauracle */
#define YW3_ITEM_FR_AME_SCINTINOKO               0x2f59dee6u /* âme : Âme Scintinoko */
#define YW3_ITEM_FR_AME_DOMNISCIAN               0x06d58b51u /* âme : Âme Domniscian */
#define YW3_ITEM_FR_AME_SOMNORACLE               0x080e0363u /* âme : Âme Somnoracle */
#define YW3_ITEM_FR_AME_GLAPIE                   0x81aa2fb3u /* âme : Âme Glapie */
#define YW3_ITEM_FR_AME_ESPI                     0x585eee70u /* âme : Âme Espi */
#define YW3_ITEM_FR_AME_MARRA                    0xc8e1f3e1u /* âme : Âme Marra */
#define YW3_ITEM_FR_AME_VIOLETTE                 0xbfe6c377u /* âme : Âme Violette */
#define YW3_ITEM_FR_AME_PAPILTATION              0x163aaaadu /* âme : Âme Papiltation */
#define YW3_ITEM_FR_AME_PAPILTENSION             0x613d9a3bu /* âme : Âme Papiltension */
#define YW3_ITEM_FR_AME_MISTERBIDE               0xf834cb81u /* âme : Âme Misterbide */
#define YW3_ITEM_FR_AME_CLAQUILLE                0x8f33fb17u /* âme : Âme Claquille */
#define YW3_ITEM_FR_AME_OVIDE                    0x11576eb4u /* âme : Âme Ovide */
#define YW3_ITEM_FR_AME_POILUX                   0x66505e22u /* âme : Âme Poilux */
#define YW3_ITEM_FR_AME_POULUX                   0xff590f98u /* âme : Âme Poulux */
#define YW3_ITEM_FR_AME_SIRENEE                  0x885e3f0eu /* âme : Âme Sirénée */
#define YW3_ITEM_FR_AME_SINISRENEE               0x18e1229fu /* âme : Âme Sinisrénée */
#define YW3_ITEM_FR_AME_ESCARCOOL                0x6fe61209u /* âme : Âme Escarcool */
#define YW3_ITEM_FR_AME_ETASSIVILIA              0x0f219becu /* âme : Âme Étassivilia */
#define YW3_ITEM_FR_AME_SQUELEBELLE              0x7826ab7au /* âme : Âme Squelèbelle */
#define YW3_ITEM_FR_AME_HYPRAPILLON              0xe12ffac0u /* âme : Âme Hyprapillon */
#define YW3_ITEM_FR_AME_VITAPILLON               0x9628ca56u /* âme : Âme Vitapillon */
#define YW3_ITEM_FR_AME_NIMPEGASE                0x084c5ff5u /* âme : Âme Nimpégase */
#define YW3_ITEM_FR_AME_FLOPITO                  0x7f4b6f63u /* âme : Âme Flopito */
#define YW3_ITEM_FR_AME_COCPILLE                 0xe6423ed9u /* âme : Âme Cocpille */
#define YW3_ITEM_FR_AME_POIL_EMILE               0x91450e4fu /* âme : Âme Poil-Émile */
#define YW3_ITEM_FR_AME_SIRENITE                 0x01fa13deu /* âme : Âme Sirènité */
#define YW3_ITEM_FR_AME_SIREINE_MERE             0x76fd2348u /* âme : Âme Sireine-mère */
#define YW3_ITEM_FR_AME_PERSEPOIL                0x240cc82fu /* âme : Âme Persépoil */
#define YW3_ITEM_FR_AME_ROBONYAN_ULT             0x508f2cd7u /* âme : Âme Robonyan ult. */
#define YW3_ITEM_FR_AME_MOQUA_GLACE              0x29539473u /* âme : Âme Moqua glacé */
#define YW3_ITEM_FR_AME_TROMPELAMOR              0xd7f08835u /* âme : Âme Trompelamor */
#define YW3_ITEM_FR_AME_BASTETNYAN               0x474f95a4u /* âme : Âme Bastetnyan */
#define YW3_ITEM_FR_AME_TURBOSS                  0xf6ad1f25u /* âme : Âme Turboss */
#define YW3_ITEM_FR_AME_NYANSES_II               0xaa877c70u /* âme : Âme Nyansès II */
#define YW3_ITEM_FR_AME_TAPUR                    0x530bf8b9u /* âme : Âme Tapur */
#define YW3_ITEM_FR_AME_HEMORHINO                0xca02a903u /* âme : Âme Hémorhino */
#define YW3_ITEM_FR_AME_NOMONE                   0xbd059995u /* âme : Âme Nomoné */
#define YW3_ITEM_FR_AME_NOKO                     0x23610c36u /* âme : Âme Noko */
#define YW3_ITEM_FR_AME_LULUTIN                  0x54663ca0u /* âme : Âme Lulutin */
#define YW3_ITEM_FR_AME_FATALUTIN                0xcd6f6d1au /* âme : Âme Fatalutin */
#define YW3_ITEM_FR_AME_PANDANOKO                0xba685d8cu /* âme : Âme Pandanoko */
#define YW3_ITEM_FR_AME_NENUNOKO                 0x2ad7401du /* âme : Âme Nénunoko */
#define YW3_ITEM_FR_AME_GREGRIGRY                0x5dd0708bu /* âme : Âme Grégrigry */
#define YW3_ITEM_FR_AME_AMB_CHARME               0x027ec7b0u /* âme : Âme Amb. charme */
#define YW3_ITEM_FR_AME_AMOIZ                    0x3d17f96eu /* âme : Âme Amoiz */
#define YW3_ITEM_FR_AME_GLOUPS                   0x4a10c9f8u /* âme : Âme Gloups */
#define YW3_ITEM_FR_AME_COMTE_ZAPZAP             0xd3199842u /* âme : Âme Comte Zapzap */
#define YW3_ITEM_FR_AME_ESCROCORICO              0xa41ea8d4u /* âme : Âme Escrocorico */
#define YW3_ITEM_FR_AME_VIPERALE                 0x3a7a3d77u /* âme : Âme Vipérâle */
#define YW3_ITEM_FR_AME_CHIP_CHOPE               0x4d7d0de1u /* âme : Âme Chip-Chope */
#define YW3_ITEM_FR_AME_ODYSSENYAN               0xd4745c5bu /* âme : Âme Odyssényan */
#define YW3_ITEM_FR_AME_INDIANA_JAWS             0x44891d5cu /* âme : Âme Indiana Jaws */
#define YW3_ITEM_FR_AME_NEFERTYRANNIE            0xdd804ce6u /* âme : Âme Néfertyrannie */
#define YW3_ITEM_FR_AME_DRACOUNET                0xa3736ccdu /* âme : Âme Dracounet */
#define YW3_ITEM_FR_AME_ROUPILION                0x33cc715cu /* âme : Âme Roupilion */
#define YW3_ITEM_FR_AME_ECLOPAIN                 0x44cb41cau /* âme : Âme Éclopain */
#define YW3_ITEM_FR_AME_DONJOUANT                0x72566fa9u /* âme : Âme Donjouant */
#define YW3_ITEM_FR_AME_NONJUAN                  0x05515f3fu /* âme : Âme Nonjuan */
#define YW3_ITEM_FR_AME_CABOTIN                  0x9c580e85u /* âme : Âme Cabotin */
#define YW3_ITEM_FR_AME_RUGIS                    0xeb5f3e13u /* âme : Âme Rugis */
#define YW3_ITEM_FR_AME_BOULAPIC                 0x753babb0u /* âme : Âme Boulapic */
#define YW3_ITEM_FR_AME_BOULDACIER               0x023c9b26u /* âme : Âme Bouldacier */
#define YW3_ITEM_FR_AME_LAMA_LAYA                0x9b35ca9cu /* âme : Âme Lama Laya */
#define YW3_ITEM_FR_AME_ETNA_MAGMA               0xec32fa0au /* âme : Âme Etna Magma */
#define YW3_ITEM_FR_AME_PACHYCOUL                0x7c8de79bu /* âme : Âme Pachycoul */
#define YW3_ITEM_FR_AME_PERSEVEFANT              0x0b8ad70du /* âme : Âme Persévéfant */
#define YW3_ITEM_FR_AME_PACHYPIPI                0x6b4d5ee8u /* âme : Âme Pachypipi */
#define YW3_ITEM_FR_AME_MASKONYAN                0x1c4a6e7eu /* âme : Âme Maskonyan */
#define YW3_ITEM_FR_AME_SUMODON                  0x85433fc4u /* âme : Âme Sumodon */
#define YW3_ITEM_FR_AME_SOUPOTORI                0xf2440f52u /* âme : Âme Soupotori */
#define YW3_ITEM_FR_AME_ALGA_SENSEI              0x6c209af1u /* âme : Âme Alga Sensei */
#define YW3_ITEM_FR_AME_THEPACAP                 0x1b27aa67u /* âme : Âme Thépacap */
#define YW3_ITEM_FR_AME_COCASSEPIED              0x5affe804u /* âme : Âme Cocassepied */
#define YW3_ITEM_FR_AME_CHAIPO                   0x822efbddu /* âme : Âme Chaipô */
#define YW3_ITEM_FR_AME_PIETROS                  0xf529cb4bu /* âme : Âme Piètros */
#define YW3_ITEM_FR_AME_M_ORTHOGAFFE             0x6596d6dau /* âme : Âme M. Orthogaffe */
#define YW3_ITEM_FR_AME_EBOBBY                   0x1291e64cu /* âme : Âme Ébobby */
#define YW3_ITEM_FR_AME_TYRAGEDIE                0x40600d2bu /* âme : Âme Tyragédie */
#define YW3_ITEM_FR_AME_CRIQUETIF                0x37673dbdu /* âme : Âme Criquetif */
#define YW3_ITEM_FR_AME_SUSHIYAMA                0xae6e6c07u /* âme : Âme Sushiyama */
#define YW3_ITEM_FR_AME_KAPUNKI                  0xd9695c91u /* âme : Âme Kapunki */
#define YW3_ITEM_FR_AME_COLEROPTERE              0x470dc932u /* âme : Âme Coléroptère */
#define YW3_ITEM_FR_AME_RHINOLIMIT               0x300af9a4u /* âme : Âme Rhinolimit */
#define YW3_ITEM_FR_AME_CORNIAQUE                0xa903a81eu /* âme : Âme Corniaque */
#define YW3_ITEM_FR_AME_MEMOGRE                  0xde049888u /* âme : Âme Mémogre */
#define YW3_ITEM_FR_AME_RONEAN                   0x4ebb8519u /* âme : Âme Ronéan */
#define YW3_ITEM_FR_AME_GARGAROS                 0x39bcb58fu /* âme : Âme Gargaros */
#define YW3_ITEM_FR_AME_CATASTROSAURE            0x597b3c6au /* âme : Âme Catastrosaure */
#define YW3_ITEM_FR_AME_GODICHEZILLA             0x2e7c0cfcu /* âme : Âme Godichezilla */
#define YW3_ITEM_FR_AME_DIX_DE_KOMAJ             0xb7755d46u /* âme : Âme Dix de Komaj. */
#define YW3_ITEM_FR_AME_JOSPER                   0xc0726dd0u /* âme : Âme Josper */
#define YW3_ITEM_FR_AME_ORQANOS_LU_BU            0x20e5d858u /* âme : Âme Orqanos Lu Bu */
#define YW3_ITEM_FR_AME_TRISTOS                  0x01b84f48u /* âme : Âme Tristos */
#define YW3_ITEM_FR_AME_EL_DRAGONOR              0x3a3861e1u /* âme : Âme El Dragonor */
#define YW3_ITEM_FR_AME_SCATCHEUR                0x5e16f873u /* âme : Âme Scatcheur */
#define YW3_ITEM_FR_AME_SCARMOUCHE               0x2911c8e5u /* âme : Âme Scarmouche */
#define YW3_ITEM_FR_AME_SCARNAGE                 0xb018995fu /* âme : Âme Scarnage */
#define YW3_ITEM_FR_AME_TONTONERRE               0xc71fa9c9u /* âme : Âme Tontonerre */
#define YW3_ITEM_FR_AME_OMNITONTON               0x57a0b458u /* âme : Âme Omnitonton */
#define YW3_ITEM_FR_AME_BELZEL                   0x20a784ceu /* âme : Âme Belzel */
#define YW3_ITEM_FR_AME_VIPAIRFLAY               0xdee320a5u /* âme : Âme Vipairflay */
#define YW3_ITEM_FR_AME_FAUX_KAPPA               0xa9e41033u /* âme : Âme Faux Kappa */
#define YW3_ITEM_FR_AME_KAPPADISSI               0x30ed4189u /* âme : Âme Kappadissi */
#define YW3_ITEM_FR_AME_FOU_KAPPA                0x47ea711fu /* âme : Âme Fou Kappa */
#define YW3_ITEM_FR_AME_FELIPAIX                 0xd98ee4bcu /* âme : Âme Felipaix */
#define YW3_ITEM_FR_AME_M_FELIPAIX               0xae89d42au /* âme : Âme M. Felipaix */
#define YW3_ITEM_FR_AME_OTTO                     0x37808590u /* âme : Âme Otto */
#define YW3_ITEM_FR_AME_DYNAMO                   0x4087b506u /* âme : Âme Dynamo */
#define YW3_ITEM_FR_AME_VENALDO                  0xd038a897u /* âme : Âme Vénaldo */
#define YW3_ITEM_FR_AME_BOUCANYAN                0xa73f9801u /* âme : Âme Boucanyan */
#define YW3_ITEM_FR_AME_MOIYIHIN                 0xc7f811e4u /* âme : Âme MoiYihin */
#define YW3_ITEM_FR_AME_CURRYEUX                 0xb0ff2172u /* âme : Âme Curryeux */
#define YW3_ITEM_FR_AME_CURRYOGI                 0x29f670c8u /* âme : Âme Curryogi */
#define YW3_ITEM_FR_AME_MAINTENDANTE             0x5ef1405eu /* âme : Âme Maintendante */
#define YW3_ITEM_FR_AME_BAKU                     0xc095d5fdu /* âme : Âme Baku */
#define YW3_ITEM_FR_AME_INDEXTER                 0xb792e56bu /* âme : Âme Indexter */
#define YW3_ITEM_FR_AME_OBSKYURBI                0x2e9bb4d1u /* âme : Âme Obskyurbi */
#define YW3_ITEM_FR_AME_CENRIDION                0x599c8447u /* âme : Âme Cenridion */
#define YW3_ITEM_FR_AME_JOUVENCIA                0xc92399d6u /* âme : Âme Jouvencia */
#define YW3_ITEM_FR_AME_ETERNA                   0xbe24a940u /* âme : Âme Éterna */
#define YW3_ITEM_FR_AME_MORFEA                   0x147c14f4u /* âme : Âme Morféa */
#define YW3_ITEM_FR_AME_BAKUKU                   0x637b2462u /* âme : Âme Bakuku */
#define YW3_ITEM_FR_AME_POTOFEU                  0xfa7275d8u /* âme : Âme Potofeu */
#define YW3_ITEM_FR_AME_INJUSTIN                 0x8d75454eu /* âme : Âme Injustin */
#define YW3_ITEM_FR_AME_HACKSEL                  0x1311d0edu /* âme : Âme Hacksel */
#define YW3_ITEM_FR_AME_INSTITOURS               0x65d48a4cu /* âme : Âme Institours */
#define YW3_ITEM_FR_AME_RONAIN                   0x6416e07bu /* âme : Âme Ronain */
#define YW3_ITEM_FR_AME_LESCAMPETTE              0xfd1fb1c1u /* âme : Âme Lescampette */
#define YW3_ITEM_FR_AME_BIG_O_MAX                0x8a188157u /* âme : Âme Big O'Max */
#define YW3_ITEM_FR_AME_VERTIPIOU                0x1aa79cc6u /* âme : Âme Vertipiou */
#define YW3_ITEM_FR_AME_BENJIROUETTE             0x6da0ac50u /* âme : Âme Benjirouette */
#define YW3_ITEM_FR_AME_TUKAPPA                  0x0d6725b5u /* âme : Âme TuKappa */
#define YW3_ITEM_FR_AME_MARACRAQUE               0x7a601523u /* âme : Âme Maracraque */
#define YW3_ITEM_FR_AME_CHYMERE                  0xe3694499u /* âme : Âme Chymère */
#define YW3_ITEM_FR_AME_CHYPER                   0x946e740fu /* âme : Âme Chyper */
#define YW3_ITEM_FR_AME_IVANUPIEDS               0x0a0ae1acu /* âme : Âme Ivanupieds */
#define YW3_ITEM_FR_AME_DEBALLERINE              0x7d0dd13au /* âme : Âme Déballerine */
#define YW3_ITEM_FR_AME_DARKNYAN                 0xe4048080u /* âme : Âme Darknyan */
#define YW3_ITEM_FR_AME_ULTRAMAX_N               0x9303b016u /* âme : Âme Ultramax N */
#define YW3_ITEM_FR_AME_ULTRAMAX_K               0x03bcad87u /* âme : Âme Ultramax K */
#define YW3_ITEM_FR_AME_TETUE                    0xdf4a3fb5u /* âme : Âme têtue */
#define YW3_ITEM_FR_AME_TRANCHEUSE               0x46436e0fu /* âme : Âme trancheuse */
#define YW3_ITEM_FR_AME_COMBO                    0x31445e99u /* âme : Âme combo */
#define YW3_ITEM_FR_AME_BRULANTE                 0xaf20cb3au /* âme : Âme brûlante */
#define YW3_ITEM_FR_AME_MOUILLEE                 0xd827fbacu /* âme : Âme mouillée */
#define YW3_ITEM_FR_AME_SCINTILLANTE             0x412eaa16u /* âme : Âme scintillante */
#define YW3_ITEM_FR_AME_COSMIQUE                 0x36299a80u /* âme : Âme cosmique */
#define YW3_ITEM_FR_AME_GLACIALE                 0xa6968711u /* âme : Âme glaciale */
#define YW3_ITEM_FR_AME_TOURBILLON               0xd191b787u /* âme : Âme tourbillon */
#define YW3_ITEM_FR_AME_PURIFIANT                0xb1563e62u /* âme : Âme purifiant */
#define YW3_ITEM_FR_AME_LISSE                    0xc6510ef4u /* âme : Âme lisse */
#define YW3_ITEM_FR_AME_PROTECTRICE              0x5f585f4eu /* âme : Âme protectrice */
#define YW3_ITEM_FR_AME_INCOMPARABLE             0xb63bfa7bu /* âme : Âme incomparable */
#define YW3_ITEM_FR_AME_LUGUBRE                  0xc13ccaedu /* âme : Âme lugubre */
#define YW3_ITEM_FR_AME_CHARGEE                  0x58359b57u /* âme : Âme chargée */
#define YW3_ITEM_FR_AME_FURTIVE                  0x2f32abc1u /* âme : Âme furtive */
#define YW3_ITEM_FR_AME_SURNATURELLE             0xbf8db650u /* âme : Âme surnaturelle */
#define YW3_ITEM_FR_AME_SUPERSTAR                0xc88a86c6u /* âme : Âme superstar */
#define YW3_ITEM_FR_AME_EN_APESANTEUR            0x9a7b6da1u /* âme : Âme en apesanteur */
#define YW3_ITEM_FR_AME_INVOCATRICE              0xed7c5d37u /* âme : Âme invocatrice */
#define YW3_ITEM_FR_AME_REFOULANTE               0x74750c8du /* âme : Âme refoulante */
#define YW3_ITEM_FR_AME_RUEE_ROUGE               0x03723c1bu /* âme : Âme ruée rouge */
#define YW3_ITEM_FR_BRACELET_USE                 0x4511aa26u /* équipement : Bracelet usé */
#define YW3_ITEM_FR_BRACELET_EN_TOC              0xdb753f85u /* équipement : Bracelet en toc */
#define YW3_ITEM_FR_BRACELET_DE_ROCKER           0xdc18fb9cu /* équipement : Bracelet de rocker */
#define YW3_ITEM_FR_BRACELET_DE_FORCE            0xac720f13u /* équipement : Bracelet de force */
#define YW3_ITEM_FR_BRACELET_DE_BRUTE            0xab1fcb0au /* équipement : Bracelet de brute */
#define YW3_ITEM_FR_BRACELET_MAJEST              0x3ccd1282u /* équipement : Bracelet majest. */
#define YW3_ITEM_FR_BRACELET_SOLAIRE             0x357b5ea9u /* équipement : Bracelet solaire */
#define YW3_ITEM_FR_BRACELET_COMETE              0x4bca2214u /* équipement : Bracelet comète */
#define YW3_ITEM_FR_BRACELET_OBSCUR              0x427c6e3fu /* équipement : Bracelet obscur */
#define YW3_ITEM_FR_BRACELET_LEGEND              0x2b0dabf1u /* équipement : Bracelet légend. */
#define YW3_ITEM_FR_BRACELET_MYTHIQUE            0x5c0a9b67u /* équipement : Bracelet mythique */
#define YW3_ITEM_FR_ANNEAU_ROUILLE               0x44d3c011u /* équipement : Anneau rouillé */
#define YW3_ITEM_FR_ANNEAU_HORRIBLE              0xdab755b2u /* équipement : Anneau horrible */
#define YW3_ITEM_FR_BAGUE_MIMI                   0xddda91abu /* équipement : Bague mimi */
#define YW3_ITEM_FR_ANNEAU_ARC_EN_CIEL           0xadb06524u /* équipement : Anneau arc-en-ciel */
#define YW3_ITEM_FR_ANNEAU_D_ILLUSION            0xaadda13du /* équipement : Anneau d'illusion */
#define YW3_ITEM_FR_ANNEAU_FEERIQUE              0x3d0f78b5u /* équipement : Anneau féérique */
#define YW3_ITEM_FR_ANNEAU_LUNAIRE               0x34b9349eu /* équipement : Anneau lunaire */
#define YW3_ITEM_FR_ANNEAU_DU_DESTIN             0x4a084823u /* équipement : Anneau du destin */
#define YW3_ITEM_FR_ANNEAU_OBSCUR                0x43be0408u /* équipement : Anneau obscur */
#define YW3_ITEM_FR_ANNEAU_LEGENDAIRE            0x2acfc1c6u /* équipement : Anneau légendaire */
#define YW3_ITEM_FR_BAGUE_MYTHIQUE               0x5dc8f150u /* équipement : Bague mythique */
#define YW3_ITEM_FR_AMULETTE_VIEILLOTTE          0x46957e48u /* équipement : Amulette vieillotte */
#define YW3_ITEM_FR_AMULETTE_ANTIQUE             0xd8f1ebebu /* équipement : Amulette antique */
#define YW3_ITEM_FR_AMULETTE_RUNIQUE             0xdf9c2ff2u /* équipement : Amulette runique */
#define YW3_ITEM_FR_AMULET_PROTECTRICE           0xaff6db7du /* équipement : Amulet. protectrice */
#define YW3_ITEM_FR_AMULETTE_ARMURE              0xa89b1f64u /* équipement : Amulette armure */
#define YW3_ITEM_FR_AMUL_DE_CHANCE               0x3f49c6ecu /* équipement : Amul. de chance */
#define YW3_ITEM_FR_AMULETTE_CELESTE             0x36ff8ac7u /* équipement : Amulette céleste */
#define YW3_ITEM_FR_AMULETTE_DE_TERRE            0x484ef67au /* équipement : Amulette de terre */
#define YW3_ITEM_FR_AMULETTE_OBSCURE             0x41f8ba51u /* équipement : Amulette obscure */
#define YW3_ITEM_FR_AMUL_LEGENDAIRE              0x28897f9fu /* équipement : Amul. légendaire */
#define YW3_ITEM_FR_AMULETTE_MYTHIQUE            0x5f8e4f09u /* équipement : Amulette mythique */
#define YW3_ITEM_FR_BADGE_SIMPLE                 0x4757147fu /* équipement : Badge simple */
#define YW3_ITEM_FR_BADGE_NOIR                   0xd93381dcu /* équipement : Badge noir */
#define YW3_ITEM_FR_BADGE_BRILLANT               0xde5e45c5u /* équipement : Badge brillant */
#define YW3_ITEM_FR_BADGE_MIGNON                 0xae34b14au /* équipement : Badge mignon */
#define YW3_ITEM_FR_BADGE_D_HERMES               0xa9597553u /* équipement : Badge d'Hermès */
#define YW3_ITEM_FR_BADGE_DE_L_AURORE            0x3e8bacdbu /* équipement : Badge de l'aurore */
#define YW3_ITEM_FR_BADGE_ETOILES                0x373de0f0u /* équipement : Badge étoiles */
#define YW3_ITEM_FR_BADGE_DE_FOUDRE              0x498c9c4du /* équipement : Badge de foudre */
#define YW3_ITEM_FR_BADGE_OBSCUR                 0x403ad066u /* équipement : Badge obscur */
#define YW3_ITEM_FR_BADGE_LEGENDAIRE             0x294b15a8u /* équipement : Badge légendaire */
#define YW3_ITEM_FR_BADGE_MYTHIQUE               0x5e4c253eu /* équipement : Badge mythique */
#define YW3_ITEM_FR_BANDEAU_DU_FESTIVAL          0xdad33977u /* équipement : Bandeau du festival */
#define YW3_ITEM_FR_COIFFE_DE_SINGE              0x419cd694u /* équipement : Coiffe de singe */
#define YW3_ITEM_FR_CIGATANA                     0x421802fau /* équipement : Cigatana */
#define YW3_ITEM_FR_CLOCHETTE_DE_FORCE           0xdb115340u /* équipement : Clochette de force */
#define YW3_ITEM_FR_CLOCH_CHARME                 0xac1663d6u /* équipement : Cloch. charme */
#define YW3_ITEM_FR_CLOCH_VIGUEUR                0x3272f675u /* équipement : Cloch. vigueur */
#define YW3_ITEM_FR_CLOCH_VITESSE                0x4575c6e3u /* équipement : Cloch. vitesse */
#define YW3_ITEM_FR_GOURDE_SANS_FOND             0xdc7c9759u /* équipement : Gourde sans fond */
#define YW3_ITEM_FR_EVENTAIL_DE_TENGU            0xab7ba7cfu /* équipement : Éventail de tengu */
#define YW3_ITEM_FR_MANTEAU_D_ALLEGR             0x3bc4ba5eu /* équipement : Manteau d'allégr. */
#define YW3_ITEM_FR_BATTE_CLOUTEE                0x4cc38ac8u /* équipement : Batte cloutée */
#define YW3_ITEM_FR_BAGUETTES_DE_TAMB            0x5c6ef7a2u /* équipement : Baguettes de tamb. */
#define YW3_ITEM_FR_ROBOVITAMINE_E               0xc567a618u /* équipement : Robovitamine E */
#define YW3_ITEM_FR_POIGNET_D_ANTONIC            0xb260968eu /* équipement : Poignet d'Antonic */
#define YW3_ITEM_FR_GRELOT_DU_SOUVENIR           0x22df8b1fu /* équipement : Grelot du souvenir */
#define YW3_ITEM_FR_LAMELIORE                    0x2c04032du /* équipement : Laméliore */
#define YW3_ITEM_FR_GRIGRIFIFI                   0x5b0333bbu /* équipement : Grigrififi */
#define YW3_ITEM_FR_REFLECTOR                    0xc20a6201u /* équipement : Réflector */
#define YW3_ITEM_FR_BOULE_DU_PARADIS             0x55d8bb89u /* équipement : Boule du paradis */
#define YW3_ITEM_FR_AILES_DE_DEDALE              0x072950eeu /* équipement : Ailes de Dédale */
#define YW3_ITEM_FR_T_SHIRT_PATRIOTIQUE          0x702e6078u /* équipement : T-shirt patriotique */
#define YW3_ITEM_FR_CEINTURE_ANCESTRALE          0xe92731c2u /* équipement : Ceinture ancestrale */
#define YW3_ITEM_FR_SCEAU_EMPEREUR               0x9e200154u /* équipement : Sceau Empereur */
#define YW3_ITEM_FR_INSIGNE_DE_BRAVOURE          0x004494f7u /* équipement : Insigne de bravoure */
#define YW3_ITEM_FR_BLASTER_LAPIN                0x7743a461u /* équipement : Blaster lapin */
#define YW3_ITEM_FR_PAILLE_GLAMOUR               0xee4af5dbu /* équipement : Paille glamour */
#define YW3_ITEM_FR_SAC_TOURBILLONNANT           0x994dc54du /* équipement : Sac tourbillonnant */
#define YW3_ITEM_FR_BANNIERE_SEIGNEUR            0x7ef5e84au /* équipement : Bannière seigneur */
#define YW3_ITEM_FR_EPEE_EMOUSSEE                0x1e3261afu /* équipement : Épée émoussée */
#define YW3_ITEM_FR_PUCE_IMPERIALE               0x69355139u /* équipement : Puce impériale */
#define YW3_ITEM_FR_EPEE_AMERICAINE              0xf03c0083u /* équipement : Épée américaine */
#define YW3_ITEM_FR_BAGUETTE_AMERIC              0x873b3015u /* équipement : Baguette améric. */
#define YW3_ITEM_FR_BOUCLIER_AMERICAIN           0x195fa5b6u /* équipement : Bouclier américain */
#define YW3_ITEM_FR_EPEE_ENMA                    0x09f2d8dcu /* équipement : Épée Enma */
#define YW3_ITEM_FR_PERLE_ILLUSTRE               0x10e9e99du /* équipement : Perle illustre */
#define YW3_ITEM_FR_BATON_DE_CHEF                0x6e589520u /* équipement : Bâton de chef */
#define YW3_ITEM_FR_FLUTE_ENCHANTEE              0xf751c49au /* équipement : Flûte enchantée */
#define YW3_ITEM_FR_BRAS_MASSUE                  0x8056f40cu /* équipement : Bras-massue */
#define YW3_ITEM_FR_CROIX_ANKH_DOREE             0x67eed90bu /* équipement : Croix ankh dorée */
#define YW3_ITEM_FR_EPEE_D_APPRENTI              0x76cf4c58u /* autre : Épée d'apprenti */
#define YW3_ITEM_FR_EPEE_DE_BON_ELEVE            0xefc61de2u /* autre : Épée de bon élève */
#define YW3_ITEM_FR_EPEE_DU_MAITRE               0x98c12d74u /* autre : Épée du maître */
#define YW3_ITEM_FR_CIMETERRE_FRIPOUILLE         0x06a5b8d7u /* autre : Cimeterre fripouille */
#define YW3_ITEM_FR_EPEE_DU_SORCIER              0x71a28841u /* autre : Épée du sorcier */
#define YW3_ITEM_FR_SABRE_DE_ROI_PIRATE          0xe8abd9fbu /* autre : Sabre de roi pirate */
#define YW3_ITEM_FR_EPEE_DU_MALIN                0x9face96du /* autre : Épée du malin */
#define YW3_ITEM_FR_SABRE_DE_TONNERRE            0x0f13f4fcu /* autre : Sabre de tonnerre */
#define YW3_ITEM_FR_CROISSANT_DE_LUNE            0x7814c46au /* autre : Croissant de lune */
#define YW3_ITEM_FR_EPEE_ECARLATE                0x18d34d8fu /* autre : Épée écarlate */
#define YW3_ITEM_FR_SABRE_DIVIN                  0x6fd47d19u /* autre : Sabre divin */
#define YW3_ITEM_FR_DUPANDAL                     0xf6dd2ca3u /* autre : Dupandal */
#define YW3_ITEM_FR_MOUSTACHE_FELINE             0xce732b3du /* autre : Moustache féline */
#define YW3_ITEM_FR_MOUSQUETON_FELIN             0x577a7a87u /* autre : Mousqueton félin */
#define YW3_ITEM_FR_OREILLES_DU_LAPIN            0x207d4a11u /* autre : Oreilles du lapin */
#define YW3_ITEM_FR_LANCE_DU_DRAGON              0xbe19dfb2u /* autre : Lance du dragon */
#define YW3_ITEM_FR_CANNE_GARDIENNE              0xc91eef24u /* autre : Canne gardienne */
#define YW3_ITEM_FR_SPHERE_CELESTE               0x5017be9eu /* autre : Sphère céleste */
#define YW3_ITEM_FR_CROC_FELIN                   0x27108e08u /* autre : Croc félin */
#define YW3_ITEM_FR_GRIFFES_DU_GOUPIL            0xb7af9399u /* autre : Griffes du goupil */
#define YW3_ITEM_FR_CODEX_GARDIEN                0xc0a8a30fu /* autre : Codex gardien */
#define YW3_ITEM_FR_PATTE_DU_CHAT                0xa06f2aeau /* autre : Patte du chat */
#define YW3_ITEM_FR_ARC_DU_SPECTRE               0xd7681a7cu /* autre : Arc du spectre */
#define YW3_ITEM_FR_BATON_PRINCIER               0x4e614bc6u /* autre : Bâton princier */
#define YW3_ITEM_FR_GRIMOIRE_CANIN               0x39667b50u /* autre : Grimoire canin */
#define YW3_ITEM_FR_TREASURE_WATCH               0xdcc684d3u /* autre : Treasure Watch */
#define YW3_ITEM_FR_EPEE_ECARLATE_0BC703D2       0x0bc703d2u /* autre : Épée écarlate */
#define YW3_ITEM_FR_EPEE_ECARLATE_92CE5268       0x92ce5268u /* autre : Épée écarlate */
#define YW3_ITEM_FR_EPEE_ECARLATE_E5C962FE       0xe5c962feu /* autre : Épée écarlate */
#define YW3_ITEM_FR_BOUCLIER_ROND                0x996f2e7au /* autre : Bouclier rond */
#define YW3_ITEM_FR_BOUCLIER_DE_FER              0x00667fc0u /* autre : Bouclier de fer */
#define YW3_ITEM_FR_BOUCLIER_D_ARGENT            0x77614f56u /* autre : Bouclier d'argent */
#define YW3_ITEM_FR_BOUCLIER_DE_SOLDAT           0xe905daf5u /* autre : Bouclier de soldat */
#define YW3_ITEM_FR_BOUCLIER_DE_PALADIN          0x9e02ea63u /* autre : Bouclier de paladin */
#define YW3_ITEM_FR_BOUCLIER_DE_CRISTAL          0x070bbbd9u /* autre : Bouclier de cristal */
#define YW3_ITEM_FR_BOUCLIER_DE_VERITE           0x700c8b4fu /* autre : Bouclier de vérité */
#define YW3_ITEM_FR_BOUCLIER_LEGENDAIRE          0xe0b396deu /* autre : Bouclier légendaire */
#define YW3_ITEM_FR_BOUCLIER_DE_HEROS            0x97b4a648u /* autre : Bouclier de héros */
#define YW3_ITEM_FR_BOUCLIER_DE_NEPTUNE          0xf7732fadu /* autre : Bouclier de Neptune */
#define YW3_ITEM_FR_BOUCLIER_D_ETERNITE          0x80741f3bu /* autre : Bouclier d'éternité */
#define YW3_ITEM_FR_BOUCLIER_DIABOLIQUE          0x197d4e81u /* autre : Bouclier diabolique */
#define YW3_ITEM_FR_RONDACHE_FELINE              0x21d3491fu /* autre : Rondache féline */
#define YW3_ITEM_FR_BOUCLIER_DE_HEROS_E46761F0   0xe46761f0u /* autre : Bouclier de héros */
#define YW3_ITEM_FR_BOUCLIER_DE_HEROS_7D6E304A   0x7d6e304au /* autre : Bouclier de héros */
#define YW3_ITEM_FR_BOUCLIER_DE_HEROS_0A6900DC   0x0a6900dcu /* autre : Bouclier de héros */

#endif /* YW3_ITEMS_H */
