// Généré par data/scripts/gen_flags.py depuis le code et les scripts du jeu : ne pas modifier à la main.
//
// Drapeaux d'histoire globaux (api->flag_get / flag_set, flag_byte_get / flag_byte_set).
// Le jeu ne garde que l'empreinte 32 bits (CRC32) de leur nom : YW3_FLAG_ID_<HEX> pour tous ceux
// que son code ou ses scripts utilisent, et un nom pour ceux qu'on a retrouvés (écrits en clair
// dans un script, ou de la même famille : ev50_6100, hlp_0920, warp_t501i01...) ou compris
// (KNOWN dans le script). « bit » = flag_get / flag_set, « octet » = flag_byte_get / flag_byte_set.
// Avant tout essai : sauvegarder, noter la valeur, la remettre après.

#ifndef YW3_FLAGS_H
#define YW3_FLAGS_H

/* --- drapeaux nommés --- */
#define YW3_FLAG_ARGENT_MAX_999999            0x07596c9eu /* [lu] bit : plafond d'argent 999 999 au lieu de 300 000 ; bit, lu 51 fois, écrit 1 fois ; scripts : ConfigMenu_001a, MainMenu_0.07.07, MainMenu_002i (+3) */
#define YW3_FLAG_PERSONNAGE_IMPOSE            0x5eea3531u /* [lu] bit : le personnage joué est celui de YW3_FLAG_PERSONNAGE_CHOIX ; bit, lu 43 fois, écrit 0 fois ; scripts : ConfigMenu_001a, HackSlashMemberMenu_3.01.01, InspectionGameMenu_00509 (+16) */
#define YW3_FLAG_EV_BRANCH_01                 0xdf0b0383u /* [lu] octet : nom trouvé dans le code (« ev_branch_01 »), choix d'un événement ; octet, lu 33 fois, écrit 5 fois ; scripts : MovieAppMenu, c02a_trigger_0.01, ev41_7200 (+8) */
#define YW3_FLAG_WANTED_NO                    0x81b5a9fcu /* octet, lu 19 fois, écrit 6 fois ; scripts : ev76_0100, ev76_0200, ev76_0300 (+4) */
#define YW3_FLAG_DONNEES_JOUEUR_AUTRES        0x43677dbau /* [lu] bit : le jeu prend l'autre jeu de données du joueur (argent...) ; bit, lu 18 fois, écrit 2 fois ; scripts : prog_common_0.07.10, prog_common_002i, prog_common_00323 (+3) */
#define YW3_FLAG_TIME_LOCK                    0x2a329223u /* bit, lu 8 fois, écrit 10 fois ; scripts : ev75_0230, phase_set_c03_0.01, phase_set_c04_0.01 (+9) */
#define YW3_FLAG_EV_BRANCH_02                 0x46025239u /* [lu] octet : nom trouvé dans le code (« ev_branch_02 ») ; octet, lu 13 fois, écrit 1 fois ; scripts : MovieAppMenu, ev27_0100, ev27_0300 (+6) */
#define YW3_FLAG_WATCH_DREAM_RELEASE          0x20e01a08u /* bit, lu 4 fois, écrit 3 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+2) */
#define YW3_FLAG_EV_BRANCH_03                 0x310562afu /* [lu] octet : nom trouvé dans le code (« ev_branch_03 ») ; octet, lu 2 fois, écrit 5 fois ; scripts : MovieAppMenu, c08_trigger_0.01 */
#define YW3_FLAG_EV03_7850                    0xc9604633u /* bit, lu 0 fois, écrit 6 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_WATCH_DREAM_RELEASE_F        0xed90c49bu /* bit, lu 4 fois, écrit 1 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+1) */
#define YW3_FLAG_EV03_5300                    0x124b951cu /* bit, lu 0 fois, écrit 4 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EXIST_MITIBIKI_TBOX          0x65d5b885u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev98_0030, ev98_0070 */
#define YW3_FLAG_EV11_1950                    0x0676d967u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1900, ev11_1950 */
#define YW3_FLAG_EV11_1850                    0x07b4b350u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1800, ev11_1850 */
#define YW3_FLAG_EV11_1150                    0x086588dfu /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1100, ev11_1150 */
#define YW3_FLAG_EV11_1250                    0x0a233686u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1200, ev11_1250 */
#define YW3_FLAG_EV11_1350                    0x0be15cb1u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1300, ev11_1350 */
#define YW3_FLAG_EV11_1750                    0x0ce8f46du /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1700, ev11_1750 */
#define YW3_FLAG_EV11_1650                    0x0d2a9e5au /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1600, ev11_1650 */
#define YW3_FLAG_EV11_1450                    0x0eae4a34u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1400, ev11_1450 */
#define YW3_FLAG_EV11_1550                    0x0f6c2003u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1500, ev11_1550 */
#define YW3_FLAG_EV98_1150                    0x1c859770u /* bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_HLP_2090                     0xcd4f7f81u /* bit, lu 1 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_EV75_8100                    0xf05b443cu /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8100, ev75_8110 */
#define YW3_FLAG_EV75_8200                    0xf21dfa65u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8200, ev75_8210 */
#define YW3_FLAG_EV75_8300                    0xf3df9052u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8300, ev75_8310 */
#define YW3_FLAG_EV75_8700                    0xf4d6388eu /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8700, ev75_8710 */
#define YW3_FLAG_EV75_8600                    0xf51452b9u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8600, ev75_8610 */
#define YW3_FLAG_EV75_8400                    0xf69086d7u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8400, ev75_8410 */
#define YW3_FLAG_EV75_8500                    0xf752ece0u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8500, ev75_8510 */
#define YW3_FLAG_GOOD_BOY_B_USA               0x008b4635u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_EV07_1700                    0x01b1e881u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_EV07_1500                    0x02353cefu /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_HLP_2110                     0x04549fbeu /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_EV51_1200_020                0x0b544d2eu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_EV51_1200_030                0x124f7c6fu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_WARP_T103G00                 0x14fd84f5u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_EV03_5700                    0x15423dc0u /* bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01, c03b_trigger_0.01 */
#define YW3_FLAG_HLP_2100                     0x1d4faeffu /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_EV51_1200_010                0x20791eedu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_EV02_1450                    0x2e4d332eu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev25_5150, ev25_5300 */
#define YW3_FLAG_EV98_1160                    0x37a8c4b3u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV51_1200_100                0x38a0459bu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_EV50_4820                    0x40382213u /* bit, lu 2 fois, écrit 0 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_EV51_1200_050                0x4415dbe9u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_GOOD_BOY_A_USA               0x472b3ce5u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_WARP_T106I11                 0x47a1581au /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_EV08_3700                    0x5aee92dfu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_4700 */
#define YW3_FLAG_EV04_6550                    0x640182bdu /* bit, lu 0 fois, écrit 2 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_EV07_1550                    0x7f42c8aau /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_EV06_BTL0010                 0x80f13db5u /* bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_EV04_1700                    0x87259a2fu /* bit, lu 0 fois, écrit 2 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_EV07_5200                    0x8818bd3du /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_EV07_5300                    0x89dad70au /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_EV07_5100                    0x8a5e0364u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_HLP_0920                     0x8b63554eu /* bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501 */
#define YW3_FLAG_HLP_0930                     0x9278640fu /* bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501 */
#define YW3_FLAG_EV04_2300                    0x92999d1du /* bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_EV07_6100                    0x98ebac8au /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_BAD_BOY_B_USA                0x9949eff9u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_EV07_6200                    0x9aad12d3u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ORGETIMEMODE                 0x9ed422fcu /* octet, lu 1 fois, écrit 1 fois ; scripts : c03_trigger_0.01, ev98_1030 */
#define YW3_FLAG_HLP_0910                     0xa04e068du /* bit, lu 0 fois, écrit 2 fois ; scripts : prog_menu_00501 */
#define YW3_FLAG_EV98_1180                    0xa92be93du /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_WARP_T102G00                 0xac41e390u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_EV04_BTL0010                 0xae071533u /* bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_WARP_T108G00                 0xc3fc03f4u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_EV08_4700                    0xc739aa66u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_3700 */
#define YW3_FLAG_EV03_BTL0010                 0xca6678fau /* bit, lu 0 fois, écrit 2 fois ; scripts : c03_trigger_0.01, c03a_trigger_0.01 */
#define YW3_FLAG_RED_BOX_OPEN                 0xd0f6d917u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0230 */
#define YW3_FLAG_BAD_BOY_A_USA                0xdee99529u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_EV75_0290                    0xe66b69c3u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV08_2800                    0xe90eb287u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_3700, ev08_4700 */
#define YW3_FLAG_EV03_6300                    0x00fe3af2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV03_6200                    0x013c50c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV04_5800                    0x031b4a45u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_BOSS_X681000_01              0x040f2432u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_EV03_6400                    0x05b12c77u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV05_8020                    0x06087207u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_EV03_6600                    0x0635f819u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV07_1200                    0x077a2a6au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_WARP_T401I02                 0x0aa991ebu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01 */
#define YW3_FLAG_EV03_6800                    0x0cabd513u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_BOSS_X661000_01              0x11853600u /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_HLP_0295                     0x14a897ebu /* bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348 */
#define YW3_FLAG_BOSS_X632000_04              0x18e7d676u /* bit, lu 0 fois, écrit 1 fois ; scripts : c08_trigger_0.01 */
#define YW3_FLAG_EV11_2450                    0x1c1be5dau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2450 */
#define YW3_FLAG_EV03_5900                    0x1fdc10cau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV03_0400                    0x20da73abu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV03_0600                    0x235ea7c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_EV10_6500                    0x24903f5au /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_CLIMB_POLE_LV_M              0x252cec92u /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010 */
#define YW3_FLAG_EV10_6400                    0x2552556du /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_EV12_0750                    0x32c0e1a6u /* bit, lu 0 fois, écrit 1 fois ; scripts : mi001100 */
#define YW3_FLAG_WARP_T001D21                 0x32df7396u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01 */
#define YW3_FLAG_EV78_1700                    0x354064dau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev78_1700 */
#define YW3_FLAG_EV75_0300                    0x366bb8bdu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV05_8800                    0x3a2d413du /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_HLP_1120                     0x3dcc6393u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_EV02_2000                    0x4686c059u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV08_0500                    0x4bdfe95fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_EV02_9990                    0x4f94c79eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_HLP_5090                     0x50984738u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV02_1700                    0x517c7932u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV05_9990                    0x5291f726u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05_trigger_0.01 */
#define YW3_FLAG_EV51_9610                    0x58bd57a2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_WARP_T501I01                 0x58fc13f4u /* bit, lu 1 fois, écrit 0 fois ; scripts : WarpMenu_001c */
#define YW3_FLAG_BOSS_X631000_01              0x59653864u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_HLP_1160                     0x59a0a697u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_WARP_T101I02                 0x5a640058u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01 */
#define YW3_FLAG_EV09_BTL0610                 0x5bc58ed6u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_EV10_6250                    0x5ca8dd9au /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_EV09_BTL0010                 0x5f48f264u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_EV11_2400                    0x616c119fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2400 */
#define YW3_FLAG_WARP_T131D03                 0x621bd94du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_EV05_8060                    0x6264b703u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_HLP_0290                     0x64c26364u /* bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348 */
#define YW3_FLAG_EV06_3000                    0x65abe52au /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_EV11_2100                    0x67a7d374u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2100 */
#define YW3_FLAG_HLP_3080                     0x6ce829a5u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_FORECAST_USA_W2_TORNADO      0x6d52c4e7u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev98_2100 */
#define YW3_FLAG_EV11_1600                    0x705d6a1fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1600 */
#define YW3_FLAG_EV09_BTL0620                 0x70e8dd15u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_EV11_1700                    0x719f0028u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1700 */
#define YW3_FLAG_EV11_1500                    0x721bd446u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1500 */
#define YW3_FLAG_HLP_1150                     0x728df554u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_EV11_1400                    0x73d9be71u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1400 */
#define YW3_FLAG_EV04_5250                    0x73fb3bd6u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_EV11_1100                    0x75127c9au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1100 */
#define YW3_FLAG_EV10_9900                    0x75e9d668u /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_HLP_3090                     0x75f318e4u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_EV11_1300                    0x7696a8f4u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1300 */
#define YW3_FLAG_EV11_1200                    0x7754c2c3u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1200 */
#define YW3_FLAG_EV11_1800                    0x7ac34715u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1800 */
#define YW3_FLAG_EV11_1900                    0x7b012d22u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1900 */
#define YW3_FLAG_HLP_0380                     0x7c1b3812u /* bit, lu 1 fois, écrit 0 fois ; scripts : InspectionGameMenu_00509 */
#define YW3_FLAG_HLP_0280                     0x7dd95225u /* bit, lu 1 fois, écrit 0 fois ; scripts : race_menu_002i */
#define YW3_FLAG_EV01_3400                    0x7fa77d4eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_HLP_5100                     0x80989646u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV01_BTL0050                 0x80fc9578u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_EV03_2800                    0x83c94244u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV03_9990                    0x84c8143bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_WARP_T131I01                 0x84cd2b32u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_EV04_BTL0020                 0x852a46f0u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_HLP_0320                     0x86f4d098u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_EV09_0800                    0x885ba9a9u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_EV05_9500                    0x8a49b50bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_EV03_2000                    0x8dda13fcu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV03_1900                    0x90be879du /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV04_2000                    0x90df2344u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_EV03_1800                    0x917cedaau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_BOSS_X621000_01              0x95cf38fau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_HLP_5110                     0x9983a707u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV04_9990                    0x99cd2483u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_EV01_BTL0040                 0x99e7a439u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_PERSONNAGE_CHOIX             0x99ef4deeu /* [lu] octet : personnage joué quand YW3_FLAG_PERSONNAGE_IMPOSE vaut 1 ; octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_EV03_1700                    0x9a20aa97u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_HLP_0130                     0x9c6b35b7u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_BOSS_X651000_01              0x9f0a31e3u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_HLP_0330                     0x9fefe1d9u /* bit, lu 1 fois, écrit 0 fois ; scripts : MusicGameMenu_00325 */
#define YW3_FLAG_HLP_0045                     0xa2823dc8u /* bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_HLP_3200                     0xa7b577c3u /* bit, lu 1 fois, écrit 0 fois ; scripts : robotbattle_menu */
#define YW3_FLAG_HLP_5130                     0xabb5c585u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV06_BTL0020                 0xabdc6e76u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_HLP_0310                     0xadd9835bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_HLP_5120                     0xb2aef4c4u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV06_BTL0030                 0xb2c75f37u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_EV04_BTL5020                 0xb2f4b6c2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_CLIMB_POLE_LV_F              0xb2fe351au /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010 */
#define YW3_FLAG_WANTED_PHASE                 0xb5891c2bu /* octet, lu 0 fois, écrit 1 fois ; scripts : ev98_1060 */
#define YW3_FLAG_EV03_7300                    0xb8425d97u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_DAY_WANTED_FOUND             0xbfa26de6u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev98_1060 */
#define YW3_FLAG_BOSS_X631000_02              0xc06c69deu /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_BOSS_X701000_01              0xc0912bc4u /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_EV02_BTL5020                 0xc1eecf48u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_HLP_0150                     0xca319231u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_HLP_0050                     0xcbf3f806u /* bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_EV01_BTL0020                 0xcfbd03bfu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_HLP_0340                     0xd0ae771eu /* bit, lu 1 fois, écrit 0 fois ; scripts : DinnerGameMenu_00338 */
#define YW3_FLAG_HLP_0140                     0xd32aa370u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_EV02_5900                    0xd480c36fu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_EV01_BTL0030                 0xd6a632feu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_HLP_5160                     0xd6c231c0u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV50_6100                    0xd7d6b395u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t106d41 */
#define YW3_FLAG_HLP_3150                     0xd8843ddfu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_EV02_BTL5030                 0xd8f5fe09u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_WARP_T404G00                 0xd9e72dffu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01 */
#define YW3_FLAG_EV02_BTL0010                 0xdd1d6cb9u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_BOSS_X671000_01              0xdd2f369eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_HLP_0940                     0xdd39f2c8u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_menu_00501 */
#define YW3_FLAG_ORGETIMEGOALID               0xde40daa8u /* octet, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV03_BTL0020                 0xe14b2b39u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV04_2850                    0xe3bb86b9u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_EV01_BTL0010                 0xe490507cu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_HLP_5140                     0xe4f45342u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV01_4200                    0xe6fd3945u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_EV25_4100                    0xe8b5d423u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02a_trigger_0.01 */
#define YW3_FLAG_HLP_3170                     0xeab25f5du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_EV02_BTL5010                 0xeac39c8bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_EV02_0400                    0xeb86a00eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV03_8800                    0xec74a220u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_EV02_0300                    0xeec9b68bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV02_BTL0030                 0xef2b0e3bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV08_1600                    0xf1253063u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_HLP_3060                     0xf26b042bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_HLP_3160                     0xf3a96e1cu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_T405D21_SHORTCUT_01          0xf5a512bbu /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t405d11 */
#define YW3_FLAG_EV02_BTL0020                 0xf6303f7au /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_EV03_BTL5010                 0xfdb888c8u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_HLP_5150                     0xfdef6203u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_EV03_2850                    0xfebeb601u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_EV75_0280                    0xff705882u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */

/* --- tous les drapeaux utilisés par le code ou les scripts --- */
#define YW3_FLAG_ID_07596C9E 0x07596c9eu /* bit, lu 51 fois, écrit 1 fois ; scripts : ConfigMenu_001a, MainMenu_0.07.07, MainMenu_002i (+3) */
#define YW3_FLAG_ID_5EEA3531 0x5eea3531u /* bit, lu 43 fois, écrit 0 fois ; scripts : ConfigMenu_001a, HackSlashMemberMenu_3.01.01, InspectionGameMenu_00509 (+16) */
#define YW3_FLAG_ID_DF0B0383 0xdf0b0383u /* octet, lu 33 fois, écrit 5 fois ; scripts : MovieAppMenu, c02a_trigger_0.01, ev41_7200 (+8) */
#define YW3_FLAG_ID_81B5A9FC 0x81b5a9fcu /* octet, lu 19 fois, écrit 6 fois ; scripts : ev76_0100, ev76_0200, ev76_0300 (+4) */
#define YW3_FLAG_ID_43677DBA 0x43677dbau /* bit, lu 18 fois, écrit 2 fois ; scripts : prog_common_0.07.10, prog_common_002i, prog_common_00323 (+3) */
#define YW3_FLAG_ID_2A329223 0x2a329223u /* bit, lu 8 fois, écrit 10 fois ; scripts : ev75_0230, phase_set_c03_0.01, phase_set_c04_0.01 (+9) */
#define YW3_FLAG_ID_46025239 0x46025239u /* octet, lu 13 fois, écrit 1 fois ; scripts : MovieAppMenu, ev27_0100, ev27_0300 (+6) */
#define YW3_FLAG_ID_20E01A08 0x20e01a08u /* bit, lu 4 fois, écrit 3 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+2) */
#define YW3_FLAG_ID_310562AF 0x310562afu /* octet, lu 2 fois, écrit 5 fois ; scripts : MovieAppMenu, c08_trigger_0.01 */
#define YW3_FLAG_ID_C9604633 0xc9604633u /* bit, lu 0 fois, écrit 6 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_ED90C49B 0xed90c49bu /* bit, lu 4 fois, écrit 1 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+1) */
#define YW3_FLAG_ID_124B951C 0x124b951cu /* bit, lu 0 fois, écrit 4 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_65D5B885 0x65d5b885u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev98_0030, ev98_0070 */
#define YW3_FLAG_ID_0676D967 0x0676d967u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1900, ev11_1950 */
#define YW3_FLAG_ID_07B4B350 0x07b4b350u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1800, ev11_1850 */
#define YW3_FLAG_ID_086588DF 0x086588dfu /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1100, ev11_1150 */
#define YW3_FLAG_ID_0A233686 0x0a233686u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1200, ev11_1250 */
#define YW3_FLAG_ID_0BE15CB1 0x0be15cb1u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1300, ev11_1350 */
#define YW3_FLAG_ID_0CE8F46D 0x0ce8f46du /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1700, ev11_1750 */
#define YW3_FLAG_ID_0D2A9E5A 0x0d2a9e5au /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1600, ev11_1650 */
#define YW3_FLAG_ID_0EAE4A34 0x0eae4a34u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1400, ev11_1450 */
#define YW3_FLAG_ID_0F6C2003 0x0f6c2003u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1500, ev11_1550 */
#define YW3_FLAG_ID_1C859770 0x1c859770u /* bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_CD4F7F81 0xcd4f7f81u /* bit, lu 1 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_ID_F05B443C 0xf05b443cu /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8100, ev75_8110 */
#define YW3_FLAG_ID_F21DFA65 0xf21dfa65u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8200, ev75_8210 */
#define YW3_FLAG_ID_F3DF9052 0xf3df9052u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8300, ev75_8310 */
#define YW3_FLAG_ID_F4D6388E 0xf4d6388eu /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8700, ev75_8710 */
#define YW3_FLAG_ID_F51452B9 0xf51452b9u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8600, ev75_8610 */
#define YW3_FLAG_ID_F69086D7 0xf69086d7u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8400, ev75_8410 */
#define YW3_FLAG_ID_F752ECE0 0xf752ece0u /* bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8500, ev75_8510 */
#define YW3_FLAG_ID_008B4635 0x008b4635u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_ID_01B1E881 0x01b1e881u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_02353CEF 0x02353cefu /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_04549FBE 0x04549fbeu /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_ID_0B544D2E 0x0b544d2eu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_124F7C6F 0x124f7c6fu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_14FD84F5 0x14fd84f5u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_ID_15423DC0 0x15423dc0u /* bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01, c03b_trigger_0.01 */
#define YW3_FLAG_ID_1D4FAEFF 0x1d4faeffu /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_ID_20791EED 0x20791eedu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_2E4D332E 0x2e4d332eu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev25_5150, ev25_5300 */
#define YW3_FLAG_ID_37A8C4B3 0x37a8c4b3u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_38A0459B 0x38a0459bu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_40382213 0x40382213u /* bit, lu 2 fois, écrit 0 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_4415DBE9 0x4415dbe9u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_472B3CE5 0x472b3ce5u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_ID_47A1581A 0x47a1581au /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_ID_5AEE92DF 0x5aee92dfu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_4700 */
#define YW3_FLAG_ID_640182BD 0x640182bdu /* bit, lu 0 fois, écrit 2 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_7F42C8AA 0x7f42c8aau /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_80F13DB5 0x80f13db5u /* bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_87259A2F 0x87259a2fu /* bit, lu 0 fois, écrit 2 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_ID_8818BD3D 0x8818bd3du /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_89DAD70A 0x89dad70au /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_8A5E0364 0x8a5e0364u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_8B63554E 0x8b63554eu /* bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501 */
#define YW3_FLAG_ID_9278640F 0x9278640fu /* bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501 */
#define YW3_FLAG_ID_92999D1D 0x92999d1du /* bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_98EBAC8A 0x98ebac8au /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_9949EFF9 0x9949eff9u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_ID_9AAD12D3 0x9aad12d3u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_9ED422FC 0x9ed422fcu /* octet, lu 1 fois, écrit 1 fois ; scripts : c03_trigger_0.01, ev98_1030 */
#define YW3_FLAG_ID_A04E068D 0xa04e068du /* bit, lu 0 fois, écrit 2 fois ; scripts : prog_menu_00501 */
#define YW3_FLAG_ID_A92BE93D 0xa92be93du /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_AC41E390 0xac41e390u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_ID_AE071533 0xae071533u /* bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_C3FC03F4 0xc3fc03f4u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_ID_C739AA66 0xc739aa66u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_3700 */
#define YW3_FLAG_ID_CA6678FA 0xca6678fau /* bit, lu 0 fois, écrit 2 fois ; scripts : c03_trigger_0.01, c03a_trigger_0.01 */
#define YW3_FLAG_ID_D0F6D917 0xd0f6d917u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0230 */
#define YW3_FLAG_ID_DEE99529 0xdee99529u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350 */
#define YW3_FLAG_ID_E66B69C3 0xe66b69c3u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_E90EB287 0xe90eb287u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev08_3700, ev08_4700 */
#define YW3_FLAG_ID_00FE3AF2 0x00fe3af2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_013C50C5 0x013c50c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_031B4A45 0x031b4a45u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_040F2432 0x040f2432u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_ID_05B12C77 0x05b12c77u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_06087207 0x06087207u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_0635F819 0x0635f819u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_077A2A6A 0x077a2a6au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_0AA991EB 0x0aa991ebu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01 */
#define YW3_FLAG_ID_0CABD513 0x0cabd513u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_11853600 0x11853600u /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_14A897EB 0x14a897ebu /* bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348 */
#define YW3_FLAG_ID_18E7D676 0x18e7d676u /* bit, lu 0 fois, écrit 1 fois ; scripts : c08_trigger_0.01 */
#define YW3_FLAG_ID_1C1BE5DA 0x1c1be5dau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2450 */
#define YW3_FLAG_ID_1FDC10CA 0x1fdc10cau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_20DA73AB 0x20da73abu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_235EA7C5 0x235ea7c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_ID_24903F5A 0x24903f5au /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_252CEC92 0x252cec92u /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010 */
#define YW3_FLAG_ID_2552556D 0x2552556du /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_32C0E1A6 0x32c0e1a6u /* bit, lu 0 fois, écrit 1 fois ; scripts : mi001100 */
#define YW3_FLAG_ID_32DF7396 0x32df7396u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01 */
#define YW3_FLAG_ID_354064DA 0x354064dau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev78_1700 */
#define YW3_FLAG_ID_366BB8BD 0x366bb8bdu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_3A2D413D 0x3a2d413du /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_3DCC6393 0x3dcc6393u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_4686C059 0x4686c059u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_4BDFE95F 0x4bdfe95fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_4F94C79E 0x4f94c79eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_50984738 0x50984738u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_517C7932 0x517c7932u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_5291F726 0x5291f726u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05_trigger_0.01 */
#define YW3_FLAG_ID_58BD57A2 0x58bd57a2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_58FC13F4 0x58fc13f4u /* bit, lu 1 fois, écrit 0 fois ; scripts : WarpMenu_001c */
#define YW3_FLAG_ID_59653864 0x59653864u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_ID_59A0A697 0x59a0a697u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_5A640058 0x5a640058u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01 */
#define YW3_FLAG_ID_5BC58ED6 0x5bc58ed6u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_ID_5CA8DD9A 0x5ca8dd9au /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_5F48F264 0x5f48f264u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_ID_616C119F 0x616c119fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2400 */
#define YW3_FLAG_ID_621BD94D 0x621bd94du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_6264B703 0x6264b703u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_ID_64C26364 0x64c26364u /* bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348 */
#define YW3_FLAG_ID_65ABE52A 0x65abe52au /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_67A7D374 0x67a7d374u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2100 */
#define YW3_FLAG_ID_6CE829A5 0x6ce829a5u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_6D52C4E7 0x6d52c4e7u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev98_2100 */
#define YW3_FLAG_ID_705D6A1F 0x705d6a1fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1600 */
#define YW3_FLAG_ID_70E8DD15 0x70e8dd15u /* bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01 */
#define YW3_FLAG_ID_719F0028 0x719f0028u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1700 */
#define YW3_FLAG_ID_721BD446 0x721bd446u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1500 */
#define YW3_FLAG_ID_728DF554 0x728df554u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_73D9BE71 0x73d9be71u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1400 */
#define YW3_FLAG_ID_73FB3BD6 0x73fb3bd6u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_75127C9A 0x75127c9au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1100 */
#define YW3_FLAG_ID_75E9D668 0x75e9d668u /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_75F318E4 0x75f318e4u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_7696A8F4 0x7696a8f4u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1300 */
#define YW3_FLAG_ID_7754C2C3 0x7754c2c3u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1200 */
#define YW3_FLAG_ID_7AC34715 0x7ac34715u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1800 */
#define YW3_FLAG_ID_7B012D22 0x7b012d22u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1900 */
#define YW3_FLAG_ID_7C1B3812 0x7c1b3812u /* bit, lu 1 fois, écrit 0 fois ; scripts : InspectionGameMenu_00509 */
#define YW3_FLAG_ID_7DD95225 0x7dd95225u /* bit, lu 1 fois, écrit 0 fois ; scripts : race_menu_002i */
#define YW3_FLAG_ID_7FA77D4E 0x7fa77d4eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_80989646 0x80989646u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_80FC9578 0x80fc9578u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_83C94244 0x83c94244u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_84C8143B 0x84c8143bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_84CD2B32 0x84cd2b32u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_852A46F0 0x852a46f0u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_86F4D098 0x86f4d098u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_885BA9A9 0x885ba9a9u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_8A49B50B 0x8a49b50bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_ID_8DDA13FC 0x8dda13fcu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_90BE879D 0x90be879du /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_90DF2344 0x90df2344u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01 */
#define YW3_FLAG_ID_917CEDAA 0x917cedaau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_95CF38FA 0x95cf38fau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_9983A707 0x9983a707u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_99CD2483 0x99cd2483u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_99E7A439 0x99e7a439u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_99EF4DEE 0x99ef4deeu /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_9A20AA97 0x9a20aa97u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_9C6B35B7 0x9c6b35b7u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_9F0A31E3 0x9f0a31e3u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_9FEFE1D9 0x9fefe1d9u /* bit, lu 1 fois, écrit 0 fois ; scripts : MusicGameMenu_00325 */
#define YW3_FLAG_ID_A2823DC8 0xa2823dc8u /* bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_ID_A7B577C3 0xa7b577c3u /* bit, lu 1 fois, écrit 0 fois ; scripts : robotbattle_menu */
#define YW3_FLAG_ID_ABB5C585 0xabb5c585u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_ABDC6E76 0xabdc6e76u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_ADD9835B 0xadd9835bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_B2AEF4C4 0xb2aef4c4u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_B2C75F37 0xb2c75f37u /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_B2F4B6C2 0xb2f4b6c2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_B2FE351A 0xb2fe351au /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010 */
#define YW3_FLAG_ID_B5891C2B 0xb5891c2bu /* octet, lu 0 fois, écrit 1 fois ; scripts : ev98_1060 */
#define YW3_FLAG_ID_B8425D97 0xb8425d97u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_BFA26DE6 0xbfa26de6u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev98_1060 */
#define YW3_FLAG_ID_C06C69DE 0xc06c69deu /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_C0912BC4 0xc0912bc4u /* bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01 */
#define YW3_FLAG_ID_C1EECF48 0xc1eecf48u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_CA319231 0xca319231u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_CBF3F806 0xcbf3f806u /* bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_ID_CFBD03BF 0xcfbd03bfu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_D0AE771E 0xd0ae771eu /* bit, lu 1 fois, écrit 0 fois ; scripts : DinnerGameMenu_00338 */
#define YW3_FLAG_ID_D32AA370 0xd32aa370u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_D480C36F 0xd480c36fu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_D6A632FE 0xd6a632feu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_D6C231C0 0xd6c231c0u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_D7D6B395 0xd7d6b395u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t106d41 */
#define YW3_FLAG_ID_D8843DDF 0xd8843ddfu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_D8F5FE09 0xd8f5fe09u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_D9E72DFF 0xd9e72dffu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01 */
#define YW3_FLAG_ID_DD1D6CB9 0xdd1d6cb9u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_DD2F369E 0xdd2f369eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_DD39F2C8 0xdd39f2c8u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_menu_00501 */
#define YW3_FLAG_ID_DE40DAA8 0xde40daa8u /* octet, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_E14B2B39 0xe14b2b39u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_E3BB86B9 0xe3bb86b9u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_E490507C 0xe490507cu /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_E4F45342 0xe4f45342u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_E6FD3945 0xe6fd3945u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_E8B5D423 0xe8b5d423u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02a_trigger_0.01 */
#define YW3_FLAG_ID_EAB25F5D 0xeab25f5du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_EAC39C8B 0xeac39c8bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_EB86A00E 0xeb86a00eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_EC74A220 0xec74a220u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_EEC9B68B 0xeec9b68bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_EF2B0E3B 0xef2b0e3bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_F1253063 0xf1253063u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_F26B042B 0xf26b042bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_F3A96E1C 0xf3a96e1cu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_F5A512BB 0xf5a512bbu /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t405d11 */
#define YW3_FLAG_ID_F6303F7A 0xf6303f7au /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_FDB888C8 0xfdb888c8u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_FDEF6203 0xfdef6203u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_FEBEB601 0xfebeb601u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_FF705882 0xff705882u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C629E7F8 0xc629e7f8u /* octet, lu 309 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+11) */
#define YW3_FLAG_ID_6E9A22CF 0x6e9a22cfu /* bit, lu 120 fois, écrit 61 fois ; scripts : phase_set_c01_0.01, prog_common_001, prog_common_001b (+10) */
#define YW3_FLAG_ID_A45A65EC 0xa45a65ecu /* octet, lu 38 fois, écrit 39 fois ; scripts : CapsuleMenu_00348, DartsMenu_00345, MainMenu_0.07.07 (+23) */
#define YW3_FLAG_ID_053DA610 0x053da610u /* bit, lu 1 fois, écrit 52 fois ; scripts : c02_trigger_0.01, c03_trigger_0.01, c03a_trigger_0.01 (+26) */
#define YW3_FLAG_ID_BE28C919 0xbe28c919u /* octet, lu 42 fois, écrit 9 fois ; scripts : common_trigger_0.01, ev75_0230, prog_common_001 (+14) */
#define YW3_FLAG_ID_ACAA3D15 0xacaa3d15u /* bit, lu 1 fois, écrit 48 fois ; scripts : c03b_trigger_0.01, c04b_trigger_0.01, c05b_trigger_0.01 (+12) */
#define YW3_FLAG_ID_7E34D611 0x7e34d611u /* bit, lu 35 fois, écrit 13 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+14) */
#define YW3_FLAG_ID_AFF78D0C 0xaff78d0cu /* bit, lu 25 fois, écrit 22 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+17) */
#define YW3_FLAG_ID_5AF7B8D2 0x5af7b8d2u /* bit, lu 38 fois, écrit 1 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+19) */
#define YW3_FLAG_ID_B443AA77 0xb443aa77u /* bit, lu 2 fois, écrit 35 fois ; scripts : c03b_trigger_0.01, c04b_trigger_0.01, c05b_trigger_0.01 (+9) */
#define YW3_FLAG_ID_67C9D091 0x67c9d091u /* bit, lu 3 fois, écrit 33 fois ; scripts : ev75_0410, ev75_0420, ev75_0430 (+14) */
#define YW3_FLAG_ID_67B99C8E 0x67b99c8eu /* bit, lu 33 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+11) */
#define YW3_FLAG_ID_0D6B2DF9 0x0d6b2df9u /* octet, lu 16 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_6926965F 0x6926965fu /* bit, lu 30 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+9) */
#define YW3_FLAG_ID_2F508D80 0x2f508d80u /* octet, lu 14 fois, écrit 15 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_9076E662 0x9076e662u /* octet, lu 10 fois, écrit 19 fois ; scripts : CapsuleMenu_00348, DartsMenu_00345, MainMenu_0.07.07 (+19) */
#define YW3_FLAG_ID_8A81D006 0x8a81d006u /* bit, lu 13 fois, écrit 12 fois ; scripts : DictionaryMenu_001, DictionaryMenu_001a, DictionaryMenu_001d (+9) */
#define YW3_FLAG_ID_0B87DB54 0x0b87db54u /* bit, lu 24 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+5) */
#define YW3_FLAG_ID_0BAAABF7 0x0baaabf7u /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_0CC76FEE 0x0cc76feeu /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_4E0C7007 0x4e0c7007u /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_5FE6667A 0x5fe6667au /* octet, lu 18 fois, écrit 6 fois ; scripts : c01_trigger_0.01, ev01_4800, ev01_4900 (+1) */
#define YW3_FLAG_ID_751BD74A 0x751bd74au /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_7CAD9B61 0x7cad9b61u /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_92A3FA4D 0x92a3fa4du /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_95CE3E54 0x95ce3e54u /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_B4D0F387 0xb4d0f387u /* bit, lu 22 fois, écrit 2 fois ; scripts : BattleMenu_Ex_001, BattleMenu_Ex_001a, BattleMenu_Ex_001t (+12) */
#define YW3_FLAG_ID_D70521BD 0xd70521bdu /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_E2C90EC2 0xe2c90ec2u /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_E5A4CADB 0xe5a4cadbu /* octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_61195A40 0x61195a40u /* bit, lu 1 fois, écrit 22 fois ; scripts : RecoverPointMenu_002f, c03b_trigger_0.01, c06_trigger_0.01 (+7) */
#define YW3_FLAG_ID_487CE688 0x487ce688u /* bit, lu 20 fois, écrit 2 fois ; scripts : BattleMenu_001, BattleMenu_001a, BattleMenu_001p (+19) */
#define YW3_FLAG_ID_64EA5265 0x64ea5265u /* octet, lu 17 fois, écrit 5 fois ; scripts : ev75_7540, prog_common_0.07.10, prog_common_00338 (+1) */
#define YW3_FLAG_ID_F3388BED 0xf3388bedu /* octet, lu 17 fois, écrit 5 fois ; scripts : ev75_7540, prog_common_0.07.10, prog_common_00338 (+1) */
#define YW3_FLAG_ID_B164A519 0xb164a519u /* octet, lu 21 fois, écrit 0 fois ; scripts : ev28_3250, ev28_3300, ev28_6220 (+3) */
#define YW3_FLAG_ID_B42589B1 0xb42589b1u /* bit, lu 20 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01, prog_common_001, prog_common_001b (+12) */
#define YW3_FLAG_ID_3E1E067A 0x3e1e067au /* bit, lu 19 fois, écrit 1 fois ; scripts : BattleMenu_001w, BattleMenu_001y, BattleMenu_002d (+16) */
#define YW3_FLAG_ID_ADA935D1 0xada935d1u /* bit, lu 19 fois, écrit 0 fois ; scripts : prog_common_002i, prog_common_00323, prog_common_00334 (+3) */
#define YW3_FLAG_ID_D3CF30A4 0xd3cf30a4u /* octet, lu 15 fois, écrit 3 fois ; scripts : c07_trigger_0.01, ev07_3150, ev07_3250 (+1) */
#define YW3_FLAG_ID_073475DD 0x073475ddu /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_0E8239F6 0x0e8239f6u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_10F4CCAE 0x10f4ccaeu /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_169C1EA3 0x169c1ea3u /* bit+octet, lu 14 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+13) */
#define YW3_FLAG_ID_179908B7 0x179908b7u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_1BE6116A 0x1be6116au /* bit, lu 0 fois, écrit 16 fois ; scripts : ev75_0210, ev75_0220, prog_common_0.07.10 (+13) */
#define YW3_FLAG_ID_609E3821 0x609e3821u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_67F3FC38 0x67f3fc38u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_7033454B 0x7033454bu /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_79850960 0x79850960u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_7EE8CD79 0x7ee8cd79u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_89FD9D14 0x89fd9d14u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_90E6AC55 0x90e6ac55u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_978B684C 0x978b684cu /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_E08C58DA 0xe08c58dau /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_E7E19CC3 0xe7e19cc3u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_FEFAAD82 0xfefaad82u /* bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12) */
#define YW3_FLAG_ID_D97587DF 0xd97587dfu /* bit, lu 0 fois, écrit 15 fois ; scripts : ev75_0410, prog_common_0.07.10, prog_common_001 (+12) */
#define YW3_FLAG_ID_03B88FFD 0x03b88ffdu /* octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_43EC8993 0x43ec8993u /* bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_7E3D8F19 0x7e3d8f19u /* bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_9AB1DE47 0x9ab1de47u /* octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_A1A4A14D 0xa1a4a14du /* bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_C2BD02E7 0xc2bd02e7u /* bit, lu 6 fois, écrit 8 fois ; scripts : c03a_trigger_0.01, common_trigger_0.01, phase_set_c03a_0.01 (+4) */
#define YW3_FLAG_ID_DE3AEC45 0xde3aec45u /* octet, lu 6 fois, écrit 8 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_E261D9FE 0xe261d9feu /* bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_EBB229AB 0xebb229abu /* octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_EFAFA129 0xefafa129u /* bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_F84DA5F1 0xf84da5f1u /* octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11) */
#define YW3_FLAG_ID_AD5C86B8 0xad5c86b8u /* bit, lu 0 fois, écrit 13 fois ; scripts : phase_set_c02b_0.01, phase_set_c03b_0.01, phase_set_c05b_0.01 */
#define YW3_FLAG_ID_0042D17E 0x0042d17eu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_072F1567 0x072f1567u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_09A940C3 0x09a940c3u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_1437657E 0x1437657eu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_1782680D 0x1782680du /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_1DAB1698 0x1dab1698u /* bit, lu 0 fois, écrit 12 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+4) */
#define YW3_FLAG_ID_1E342426 0x1e342426u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_2389FE38 0x2389fe38u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_24E43A21 0x24e43a21u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_2A3FB213 0x2a3fb213u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_34C96973 0x34c96973u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_44B7E391 0x44b7e391u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_4750FA3D 0x4750fa3du /* octet, lu 0 fois, écrit 12 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_548ECEAE 0x548eceaeu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_56024C7F 0x56024c7fu /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_5D388285 0x5d388285u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_6085589B 0x6085589bu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_61DCBC4D 0x61dcbc4du /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_693314B0 0x693314b0u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_6E5ED0A9 0x6e5ed0a9u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_712FAFD2 0x712fafd2u /* octet, lu 0 fois, écrit 12 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_736913A3 0x736913a3u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_7745E1E8 0x7745e1e8u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_8050B185 0x8050b185u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_85E6663C 0x85e6663cu /* bit, lu 5 fois, écrit 7 fois ; scripts : ev76_0200, ev76_0300, ev76_0610 (+3) */
#define YW3_FLAG_ID_873D759C 0x873d759cu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_91B9489C 0x91b9489cu /* bit, lu 0 fois, écrit 12 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+4) */
#define YW3_FLAG_ID_94EAABB5 0x94eaabb5u /* bit, lu 3 fois, écrit 9 fois ; scripts : c03b_trigger_0.01, phase_set_c03b_0.01 */
#define YW3_FLAG_ID_994B80C4 0x994b80c4u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_A5011B7E 0xa5011b7eu /* bit, lu 2 fois, écrit 10 fois ; scripts : c03b_trigger_0.01, phase_set_c01_0.01, phase_set_c02_0.01 (+1) */
#define YW3_FLAG_ID_B2E1EF95 0xb2e1ef95u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_B3BB0432 0xb3bb0432u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_BA80AF82 0xba80af82u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_BDED6B9B 0xbded6b9bu /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_CAEA5B0D 0xcaea5b0du /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_D16562A1 0xd16562a1u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_D960DB28 0xd960db28u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_EE4CB052 0xee4cb052u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_EEBE2B1A 0xeebe2b1au /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_EF24E3E5 0xef24e3e5u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_F03A450A 0xf03a450au /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_F7578113 0xf7578113u /* bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_FC0B84F4 0xfc0b84f4u /* bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9) */
#define YW3_FLAG_ID_0646F45E 0x0646f45eu /* octet, lu 10 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, prog_menu_00501 */
#define YW3_FLAG_ID_48B689E4 0x48b689e4u /* bit, lu 7 fois, écrit 4 fois ; scripts : ev76_0400, ev98_1940, prog_common_0.07.10 (+1) */
#define YW3_FLAG_ID_8446BEBB 0x8446bebbu /* octet, lu 7 fois, écrit 4 fois ; scripts : GymMenuBuildupExe_001a, GymMenu_001a, ev98_1200 (+3) */
#define YW3_FLAG_ID_8E0E672C 0x8e0e672cu /* bit, lu 10 fois, écrit 1 fois ; scripts : ev20_4200, ev20_9450, phase_set_c98_0.01 (+8) */
#define YW3_FLAG_ID_2B660368 0x2b660368u /* octet, lu 5 fois, écrit 5 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+2) */
#define YW3_FLAG_ID_40BA71A2 0x40ba71a2u /* bit, lu 5 fois, écrit 5 fois ; scripts : FriendBookFriendListMenu_00330, FriendBookMenu_00330, FriendBookRankingMenu_00330 (+5) */
#define YW3_FLAG_ID_4AE86950 0x4ae86950u /* bit, lu 5 fois, écrit 5 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+2) */
#define YW3_FLAG_ID_76FC474F 0x76fc474fu /* bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d32 */
#define YW3_FLAG_ID_7F4A0B64 0x7f4a0b64u /* bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d32 */
#define YW3_FLAG_ID_906AFB40 0x906afb40u /* bit, lu 3 fois, écrit 7 fois ; scripts : ev75_0450, ev75_0460, ev75_0470 (+1) */
#define YW3_FLAG_ID_B6575688 0xb6575688u /* bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d31 */
#define YW3_FLAG_ID_FE232B46 0xfe232b46u /* bit, lu 8 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+7) */
#define YW3_FLAG_ID_032EA1A4 0x032ea1a4u /* bit, lu 1 fois, écrit 8 fois ; scripts : ev75_0230, phase_set_c03_0.01, phase_set_c04_0.01 (+1) */
#define YW3_FLAG_ID_035B3F5C 0x035b3f5cu /* bit, lu 6 fois, écrit 3 fois ; scripts : MainMenu_0.07.07, MainMenu_002i, c02b_trigger_0.01 (+4) */
#define YW3_FLAG_ID_176F56BB 0x176f56bbu /* bit, lu 8 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, c10_trigger_0.01, ev10_7000 (+3) */
#define YW3_FLAG_ID_1C366312 0x1c366312u /* bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0410, ev75_0420 (+4) */
#define YW3_FLAG_ID_25614349 0x25614349u /* bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0450, ev75_0460 (+4) */
#define YW3_FLAG_ID_42A66AF6 0x42a66af6u /* octet, lu 9 fois, écrit 0 fois ; scripts : ev76_0100, ev76_0700 */
#define YW3_FLAG_ID_52042509 0x52042509u /* octet, lu 7 fois, écrit 2 fois ; scripts : ElevatorMenu_0.03.44, prog_map_t001d51, prog_menu_00501 */
#define YW3_FLAG_ID_533256D6 0x533256d6u /* bit, lu 1 fois, écrit 8 fois ; scripts : phase_set_c07_0.01, phase_set_c08_0.01, phase_set_c10_0.01 (+1) */
#define YW3_FLAG_ID_8BE4BA9A 0x8be4ba9au /* bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0410, ev75_0420 (+4) */
#define YW3_FLAG_ID_9D7E7649 0x9d7e7649u /* bit, lu 3 fois, écrit 6 fois ; scripts : CapsuleMenu_00348, c02a_trigger_0.01, c03b_trigger_0.01 (+1) */
#define YW3_FLAG_ID_B2B39AC1 0xb2b39ac1u /* bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0450, ev75_0460 (+4) */
#define YW3_FLAG_ID_5841A738 0x5841a738u /* bit, lu 1 fois, écrit 7 fois ; scripts : phase_set_c04a_0.01, phase_set_c05a_0.01, phase_set_c07_0.01 (+1) */
#define YW3_FLAG_ID_5F4D2E4D 0x5f4d2e4du /* bit, lu 2 fois, écrit 6 fois ; scripts : common_trigger_0.01, prog_map_t101i31, prog_map_t402g00 */
#define YW3_FLAG_ID_6C260ECC 0x6c260eccu /* bit, lu 1 fois, écrit 7 fois ; scripts : AuraReleaseMenu_003.08, prog_common_0.07.10, prog_common_002i (+4) */
#define YW3_FLAG_ID_7DD2686D 0x7dd2686du /* bit, lu 6 fois, écrit 2 fois ; scripts : c03a_trigger_0.01, phase_set_c03a_0.01, prog_common_0.07.10 (+3) */
#define YW3_FLAG_ID_A70E53DC 0xa70e53dcu /* octet, lu 6 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_common_002i, prog_common_00323 (+4) */
#define YW3_FLAG_ID_AB5B9E4E 0xab5b9e4eu /* bit, lu 6 fois, écrit 2 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+3) */
#define YW3_FLAG_ID_EB671121 0xeb671121u /* bit, lu 4 fois, écrit 4 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_F19E0A16 0xf19e0a16u /* octet, lu 5 fois, écrit 3 fois ; scripts : prog_map_t101i31, prog_map_t402g00 */
#define YW3_FLAG_ID_F1B0ED54 0xf1b0ed54u /* bit, lu 2 fois, écrit 6 fois ; scripts : c07_trigger_0.01, ev07_2200, ev07_2400 */
#define YW3_FLAG_ID_0030A6B0 0x0030a6b0u /* bit, lu 5 fois, écrit 2 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+4) */
#define YW3_FLAG_ID_4A9754F9 0x4a9754f9u /* bit, lu 2 fois, écrit 5 fois ; scripts : phase_set_c01_0.01, prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_B16CFB41 0xb16cfb41u /* bit, lu 7 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+4) */
#define YW3_FLAG_ID_01ED6A71 0x01ed6a71u /* bit, lu 1 fois, écrit 5 fois ; scripts : phase_set_c01_0.01, prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_07E61B09 0x07e61b09u /* bit, lu 5 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, prog_common_0.07.10, prog_common_00323 (+3) */
#define YW3_FLAG_ID_1288236D 0x1288236du /* bit, lu 5 fois, écrit 1 fois ; scripts : ZombieSelectMenu_003.23, ev98_1700 */
#define YW3_FLAG_ID_138C2632 0x138c2632u /* bit, lu 0 fois, écrit 6 fois ; scripts : ev42_3600 */
#define YW3_FLAG_ID_3ABC5212 0x3abc5212u /* octet, lu 3 fois, écrit 3 fois ; scripts : ScratchMenu_001, common_trigger_0.01 */
#define YW3_FLAG_ID_3CDB0D89 0x3cdb0d89u /* bit, lu 6 fois, écrit 0 fois ; scripts : ev98_0100, prog_map_t103g00, prog_map_t403g00 */
#define YW3_FLAG_ID_41BCEE10 0x41bcee10u /* bit, lu 2 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_79A2ABEB 0x79a2abebu /* bit, lu 5 fois, écrit 1 fois ; scripts : GekigaSwitchMenu, ev51_1200, prog_common_0.07.10 */
#define YW3_FLAG_ID_97580970 0x97580970u /* octet, lu 3 fois, écrit 3 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_DE415994 0xde415994u /* octet, lu 4 fois, écrit 2 fois ; scripts : CapsuleMenu_00348 */
#define YW3_FLAG_ID_EB87E5AB 0xeb87e5abu /* bit, lu 4 fois, écrit 2 fois ; scripts : FriendBookEditTopMenu_001a, prog_map_t103g00, prog_map_t403g00 */
#define YW3_FLAG_ID_EC5A92F8 0xec5a92f8u /* octet, lu 3 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940 */
#define YW3_FLAG_ID_187D3371 0x187d3371u /* bit, lu 5 fois, écrit 0 fois */
#define YW3_FLAG_ID_21EFC7C8 0x21efc7c8u /* bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_232C6951 0x232c6951u /* bit, lu 1 fois, écrit 4 fois ; scripts : c02_trigger_0.01, phase_set_c01_0.01, phase_set_c98_0.01 */
#define YW3_FLAG_ID_285BFBDB 0x285bfbdbu /* bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01, phase_set_c10_0.01, prog_common_0.07.10 */
#define YW3_FLAG_ID_5BA074EC 0x5ba074ecu /* bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2) */
#define YW3_FLAG_ID_5CB6E872 0x5cb6e872u /* bit, lu 3 fois, écrit 2 fois ; scripts : ElevatorMenu_0.03.44, prog_map_t001d51, prog_menu_00501 */
#define YW3_FLAG_ID_6D258626 0x6d258626u /* bit, lu 0 fois, écrit 5 fois ; scripts : c04b_trigger_0.01 */
#define YW3_FLAG_ID_76EA5AE7 0x76ea5ae7u /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_781DCD97 0x781dcd97u /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_78DB4509 0x78db4509u /* bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7F5C16CC 0x7f5c16ccu /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_8E8D5E84 0x8e8d5e84u /* bit, lu 5 fois, écrit 0 fois ; scripts : prog_map_t103g00, prog_map_t403g00 */
#define YW3_FLAG_ID_8F67B9F8 0x8f67b9f8u /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_9058CE31 0x9058ce31u /* bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2) */
#define YW3_FLAG_ID_915277E0 0x915277e0u /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_9B933272 0x9b933272u /* bit, lu 0 fois, écrit 5 fois ; scripts : phase_set_c98_0.01, prog_common_001u, prog_common_002c (+2) */
#define YW3_FLAG_ID_A3219494 0xa3219494u /* bit, lu 1 fois, écrit 4 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_A68AEF18 0xa68aef18u /* bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_AFB28F3C 0xafb28f3cu /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_B5AE15C0 0xb5ae15c0u /* bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2) */
#define YW3_FLAG_ID_C067226C 0xc067226cu /* bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C2A92556 0xc2a92556u /* bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2) */
#define YW3_FLAG_ID_D2D28D82 0xd2d28d82u /* bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_D8B5BFAA 0xd8b5bfaau /* bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32 */
#define YW3_FLAG_ID_E434FFFF 0xe434ffffu /* bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+2) */
#define YW3_FLAG_ID_E4ED480E 0xe4ed480eu /* octet, lu 2 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940 */
#define YW3_FLAG_ID_E75FFEA7 0xe75ffea7u /* bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2) */
#define YW3_FLAG_ID_FAE09004 0xfae09004u /* bit, lu 4 fois, écrit 1 fois ; scripts : CreatureDictionaryMenu_001u, ObserveMenu_00508, YSpotMenu_001 (+2) */
#define YW3_FLAG_ID_059CCBE2 0x059ccbe2u /* bit, lu 0 fois, écrit 4 fois ; scripts : c05a_trigger_0.01, c05b_trigger_0.01 */
#define YW3_FLAG_ID_066351C6 0x066351c6u /* bit, lu 2 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, c03_trigger_0.01 (+1) */
#define YW3_FLAG_ID_098025C8 0x098025c8u /* bit, lu 3 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, yw_battle_sys_009.02 */
#define YW3_FLAG_ID_167470F5 0x167470f5u /* bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_182A5FED 0x182a5fedu /* bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1BA5DF5D 0x1ba5df5du /* octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1BB6B5F6 0x1bb6b5f6u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10 */
#define YW3_FLAG_ID_1D0822F7 0x1d0822f7u /* bit, lu 2 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, phase_set_c02_0.01 (+1) */
#define YW3_FLAG_ID_23129852 0x23129852u /* bit, lu 4 fois, écrit 0 fois ; scripts : EquipMenu_00313, ItemMenu_001u */
#define YW3_FLAG_ID_2436D95C 0x2436d95cu /* octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_4DBF8DC0 0x4dbf8dc0u /* bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9260 (+1) */
#define YW3_FLAG_ID_63036BF8 0x63036bf8u /* bit, lu 2 fois, écrit 2 fois ; scripts : ev76_0400, ev76_0500, ev98_1940 */
#define YW3_FLAG_ID_6354A8EF 0x6354a8efu /* bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001u, phase_set_c02a_0.01 */
#define YW3_FLAG_ID_66B60907 0x66b60907u /* bit, lu 4 fois, écrit 0 fois ; scripts : prog_map_t103d51, prog_map_t103d52, prog_map_t103d53 (+1) */
#define YW3_FLAG_ID_68D4D21C 0x68d4d21cu /* bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9240 (+1) */
#define YW3_FLAG_ID_6BDC4179 0x6bdc4179u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10 */
#define YW3_FLAG_ID_6C0ABB1F 0x6c0abb1fu /* bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9240, ev26_9260 (+1) */
#define YW3_FLAG_ID_6C75EE4C 0x6c75ee4cu /* octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7106C5ED 0x7106c5edu /* bit, lu 3 fois, écrit 1 fois ; scripts : CapsuleMenu_00348, MainMenu_0.07.07, c03b_trigger_0.01 (+1) */
#define YW3_FLAG_ID_772D55FC 0x772d55fcu /* octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_794B1F0D 0x794b1f0du /* bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_796CF99E 0x796cf99eu /* bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7EC12A4A 0x7ec12a4au /* octet, lu 1 fois, écrit 3 fois ; scripts : ev76_0610 */
#define YW3_FLAG_ID_85D22055 0x85d22055u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10 */
#define YW3_FLAG_ID_976AAA4D 0x976aaa4du /* bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_99F5488C 0x99f5488cu /* octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_9AE02D5E 0x9ae02d5eu /* bit, lu 0 fois, écrit 4 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_A938C2D5 0xa938c2d5u /* octet, lu 1 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940 */
#define YW3_FLAG_ID_AA0A83FD 0xaa0a83fdu /* bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_AB6255F0 0xab6255f0u /* octet, lu 2 fois, écrit 2 fois ; scripts : ev75_0420, ev75_0430 */
#define YW3_FLAG_ID_AF32A1FE 0xaf32a1feu /* bit, lu 2 fois, écrit 2 fois ; scripts : ev76_0100, ev76_0400, ev76_0700 */
#define YW3_FLAG_ID_B29365A2 0xb29365a2u /* bit, lu 1 fois, écrit 3 fois ; scripts : phase_set_c02_0.01, phase_set_c02a_0.01, phase_set_c02b_0.01 */
#define YW3_FLAG_ID_B3E9494F 0xb3e9494fu /* octet, lu 3 fois, écrit 1 fois */
#define YW3_FLAG_ID_C44C8DA3 0xc44c8da3u /* bit, lu 4 fois, écrit 0 fois ; scripts : HackslashMatchingMenu, RuinsSelectMenu_5.00.10 */
#define YW3_FLAG_ID_CC00FDCC 0xcc00fdccu /* octet, lu 2 fois, écrit 2 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_CE469171 0xce469171u /* bit, lu 4 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_D05D1E41 0xd05d1e41u /* bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_D068B579 0xd068b579u /* bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9240 (+1) */
#define YW3_FLAG_ID_D0CAD09D 0xd0cad09du /* bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_D551982C 0xd551982cu /* bit, lu 1 fois, écrit 3 fois ; scripts : c05b_trigger_0.01, ev05_9400 */
#define YW3_FLAG_ID_E2B828E5 0xe2b828e5u /* bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1) */
#define YW3_FLAG_ID_E7B6454B 0xe7b6454bu /* bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9220, ev26_9240, ev26_9260 (+1) */
#define YW3_FLAG_ID_EAE46282 0xeae46282u /* octet, lu 2 fois, écrit 2 fois ; scripts : ev75_0460, ev75_0470 */
#define YW3_FLAG_ID_F2D510C3 0xf2d510c3u /* bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10 */
#define YW3_FLAG_ID_F47C9134 0xf47c9134u /* bit, lu 1 fois, écrit 3 fois ; scripts : c02_trigger_0.01, phase_set_c98_0.01 */
#define YW3_FLAG_ID_FB24CBF6 0xfb24cbf6u /* bit, lu 3 fois, écrit 1 fois ; scripts : WantedMenu_001, ev76_0500 */
#define YW3_FLAG_ID_0CC4EC4E 0x0cc4ec4eu /* bit, lu 2 fois, écrit 1 fois ; scripts : phase_set_c98_0.01 */
#define YW3_FLAG_ID_10D06EA0 0x10d06ea0u /* bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u */
#define YW3_FLAG_ID_110D2013 0x110d2013u /* octet, lu 1 fois, écrit 2 fois ; scripts : ev75_0230, ev75_0310 */
#define YW3_FLAG_ID_13EDA145 0x13eda145u /* bit, lu 1 fois, écrit 2 fois ; scripts : c03a_trigger_0.01, phase_set_c03a_0.01 */
#define YW3_FLAG_ID_1BC743AD 0x1bc743adu /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_1CAA87B4 0x1caa87b4u /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_1E40B827 0x1e40b827u /* bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1EF9C219 0x1ef9c219u /* octet, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_21E5213A 0x21e5213au /* bit, lu 3 fois, écrit 0 fois */
#define YW3_FLAG_ID_224B9B46 0x224b9b46u /* bit, lu 2 fois, écrit 1 fois ; scripts : c06_trigger_0.01, ev06_2350 */
#define YW3_FLAG_ID_22BEF6EF 0x22bef6efu /* bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u */
#define YW3_FLAG_ID_24E3BCBC 0x24e3bcbcu /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_25BD6200 0x25bd6200u /* octet, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_28BDB64B 0x28bdb64bu /* octet, lu 0 fois, écrit 3 fois ; scripts : c03_trigger_0.01, c04_trigger_0.01 */
#define YW3_FLAG_ID_294693FB 0x294693fbu /* octet, lu 3 fois, écrit 0 fois ; scripts : prog_map_t103g00, prog_map_t403g00 */
#define YW3_FLAG_ID_329C4B6E 0x329c4b6eu /* octet, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_37C13C1D 0x37c13c1du /* bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500 */
#define YW3_FLAG_ID_3EA7029A 0x3ea7029au /* octet, lu 1 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_3EF31061 0x3ef31061u /* bit, lu 1 fois, écrit 2 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_40C60C8B 0x40c60c8bu /* bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500 */
#define YW3_FLAG_ID_410231D1 0x410231d1u /* bit, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_4DBB6FD4 0x4dbb6fd4u /* bit, lu 1 fois, écrit 2 fois ; scripts : MemberMenuMain_00323, phase_set_c03_0.01, phase_set_c03a_0.01 */
#define YW3_FLAG_ID_4DFB21E5 0x4dfb21e5u /* bit, lu 3 fois, écrit 0 fois ; scripts : prog_common_0.07.10, prog_common_00338, prog_common_00348 */
#define YW3_FLAG_ID_55640DCF 0x55640dcfu /* bit, lu 2 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_58AF7CE8 0x58af7ce8u /* octet, lu 1 fois, écrit 2 fois ; scripts : WatchAnalyze_Common_00903, c06_trigger_0.01 */
#define YW3_FLAG_ID_5B9AFA16 0x5b9afa16u /* bit, lu 3 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_ID_5CAB924C 0x5cab924cu /* octet, lu 2 fois, écrit 1 fois ; scripts : prog_map_t103g00, prog_map_t403g00 */
#define YW3_FLAG_ID_5EDE5FB0 0x5ede5fb0u /* bit, lu 2 fois, écrit 1 fois ; scripts : MatchingMenu_00904, phase_set_c03a_0.01 */
#define YW3_FLAG_ID_60850F27 0x60850f27u /* bit, lu 3 fois, écrit 0 fois ; scripts : prog_map_t103d41, prog_map_t103d48 */
#define YW3_FLAG_ID_6826BCB0 0x6826bcb0u /* bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u */
#define YW3_FLAG_ID_6BADB722 0x6badb722u /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_6CC0733B 0x6cc0733bu /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_7DCBD758 0x7dcbd758u /* bit, lu 1 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01 */
#define YW3_FLAG_ID_7F2211BC 0x7f2211bcu /* bit, lu 2 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, phase_set_c02_0.01 */
#define YW3_FLAG_ID_82CE1217 0x82ce1217u /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_84929A1A 0x84929a1au /* bit, lu 1 fois, écrit 2 fois ; scripts : c01_trigger_0.01, phase_set_c01_0.01 */
#define YW3_FLAG_ID_8B785E3C 0x8b785e3cu /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_9230E44C 0x9230e44cu /* bit, lu 0 fois, écrit 3 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_951E0EE3 0x951e0ee3u /* bit, lu 0 fois, écrit 3 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_A0C8FC9D 0xa0c8fc9du /* octet, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01, ev75_0220 */
#define YW3_FLAG_ID_A0EB81EA 0xa0eb81eau /* bit, lu 0 fois, écrit 3 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_A4F31422 0xa4f31422u /* bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_AB951AD4 0xab951ad4u /* octet, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_BB42CAFC 0xbb42cafcu /* bit, lu 2 fois, écrit 1 fois ; scripts : c06_trigger_0.01, ev06_2350 */
#define YW3_FLAG_ID_C0C29015 0xc0c29015u /* bit, lu 0 fois, écrit 3 fois ; scripts : c04a_trigger_0.01, phase_set_c04a_0.01 */
#define YW3_FLAG_ID_C27065E9 0xc27065e9u /* bit, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_C5DA053D 0xc5da053du /* octet, lu 1 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C6497FC0 0xc6497fc0u /* bit, lu 1 fois, écrit 2 fois */
#define YW3_FLAG_ID_C8014E00 0xc8014e00u /* bit, lu 1 fois, écrit 2 fois ; scripts : MissionTopMenu */
#define YW3_FLAG_ID_CDF413EB 0xcdf413ebu /* octet, lu 1 fois, écrit 2 fois ; scripts : prog_common_0.07.10 */
#define YW3_FLAG_ID_D9CF5D31 0xd9cf5d31u /* bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500 */
#define YW3_FLAG_ID_DA23D924 0xda23d924u /* bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u */
#define YW3_FLAG_ID_DA29F86D 0xda29f86du /* bit, lu 3 fois, écrit 0 fois ; scripts : prog_common_0.07.10, prog_common_00338, prog_common_00348 */
#define YW3_FLAG_ID_DAB31166 0xdab31166u /* octet, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_EB822ABC 0xeb822abcu /* bit, lu 2 fois, écrit 1 fois */
#define YW3_FLAG_ID_ED09BBCC 0xed09bbccu /* bit, lu 1 fois, écrit 2 fois ; scripts : ev05_0310, phase_set_c05a_0.01 */
#define YW3_FLAG_ID_F5C92281 0xf5c92281u /* bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00 */
#define YW3_FLAG_ID_F874059B 0xf874059bu /* bit, lu 0 fois, écrit 3 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_F8BB3C06 0xf8bb3c06u /* octet, lu 1 fois, écrit 2 fois ; scripts : ev51_0100 */
#define YW3_FLAG_ID_F9613797 0xf9613797u /* bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_00C1584D 0x00c1584du /* octet, lu 2 fois, écrit 0 fois ; scripts : ev98_0220, prog_map_t001d06 */
#define YW3_FLAG_ID_03F07200 0x03f07200u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01, ev51_0300 */
#define YW3_FLAG_ID_040C2241 0x040c2241u /* bit, lu 2 fois, écrit 0 fois */
#define YW3_FLAG_ID_049B2FA2 0x049b2fa2u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8420, ev41_8430 */
#define YW3_FLAG_ID_04FA47F4 0x04fa47f4u /* bit, lu 1 fois, écrit 1 fois ; scripts : MovieAppMenu */
#define YW3_FLAG_ID_06C26CB1 0x06c26cb1u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_0904665D 0x0904665du /* bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i23 */
#define YW3_FLAG_ID_0961A019 0x0961a019u /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c11_0.01, prog_common_0.07.10 */
#define YW3_FLAG_ID_0C353F6D 0x0c353f6du /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7410, ev22_7430 */
#define YW3_FLAG_ID_0C65BA25 0x0c65ba25u /* bit, lu 1 fois, écrit 1 fois ; scripts : FriendMenu_001t */
#define YW3_FLAG_ID_0CE98A12 0x0ce98a12u /* octet, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101g00, prog_map_t401g00 */
#define YW3_FLAG_ID_11113C32 0x11113c32u /* bit, lu 1 fois, écrit 1 fois ; scripts : c04a_trigger_0.01, ev51_4600 */
#define YW3_FLAG_ID_1351BAE6 0x1351bae6u /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01, prog_common_0.07.10 */
#define YW3_FLAG_ID_15FACE47 0x15face47u /* bit, lu 1 fois, écrit 1 fois ; scripts : DreamLinkItemTopMenu, phase_set_c06_0.01 */
#define YW3_FLAG_ID_1600AB7C 0x1600ab7cu /* bit, lu 1 fois, écrit 1 fois ; scripts : YSpotMenu_001 */
#define YW3_FLAG_ID_18CACF54 0x18cacf54u /* octet, lu 2 fois, écrit 0 fois ; scripts : WeatherMenu_001a */
#define YW3_FLAG_ID_1BF0EC29 0x1bf0ec29u /* bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_23511FAD 0x23511fadu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8200, ev22_8300 */
#define YW3_FLAG_ID_23710843 0x23710843u /* bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_28F8A94F 0x28f8a94fu /* bit, lu 0 fois, écrit 2 fois ; scripts : c05a_trigger_0.01, c05b_trigger_0.01 */
#define YW3_FLAG_ID_293499E5 0x293499e5u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_2C4FFBF1 0x2c4ffbf1u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6300, ev44_6400 */
#define YW3_FLAG_ID_2CA7447A 0x2ca7447au /* bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600 */
#define YW3_FLAG_ID_2E595DFC 0x2e595dfcu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_30B958C9 0x30b958c9u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_32436334 0x32436334u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9320, ev21_9330 */
#define YW3_FLAG_ID_32CC8652 0x32cc8652u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev40_2200, ev40_2400 */
#define YW3_FLAG_ID_33F7918D 0x33f7918du /* bit, lu 1 fois, écrit 1 fois ; scripts : NameMenu_001r */
#define YW3_FLAG_ID_3444F8ED 0x3444f8edu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_9100 */
#define YW3_FLAG_ID_3446CA7B 0x3446ca7bu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_34BFBD94 0x34bfbd94u /* bit, lu 1 fois, écrit 1 fois ; scripts : TreasureMenu_0.03.50 */
#define YW3_FLAG_ID_351C04FF 0x351c04ffu /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_382C00B8 0x382c00b8u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev98_1630 */
#define YW3_FLAG_ID_3B5A580B 0x3b5a580bu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t103d50, prog_map_t103d51 */
#define YW3_FLAG_ID_3FD90DE6 0x3fd90de6u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_4341FAED 0x4341faedu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_4631101A 0x4631101au /* bit, lu 1 fois, écrit 1 fois ; scripts : TradeMatchingMenu_001t */
#define YW3_FLAG_ID_469690E5 0x469690e5u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_4706B5C5 0x4706b5c5u /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_482C8429 0x482c8429u /* bit, lu 2 fois, écrit 0 fois ; scripts : BattleMenu_001, BattleMenu_001a */
#define YW3_FLAG_ID_4890D357 0x4890d357u /* bit, lu 1 fois, écrit 1 fois ; scripts : MainMenu_001u, c01_trigger_0.01 */
#define YW3_FLAG_ID_4A120170 0x4a120170u /* bit, lu 1 fois, écrit 1 fois ; scripts : MatchingMenu_00904 */
#define YW3_FLAG_ID_4C284967 0x4c284967u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_4CEC744E 0x4cec744eu /* bit, lu 2 fois, écrit 0 fois */
#define YW3_FLAG_ID_4FF4F23F 0x4ff4f23fu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev50_btl0010, ev50_btl0110 */
#define YW3_FLAG_ID_54562F3B 0x54562f3bu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8200, ev22_8400 */
#define YW3_FLAG_ID_582F0393 0x582f0393u /* bit, lu 0 fois, écrit 2 fois ; scripts : ev75_5840, ev75_5850 */
#define YW3_FLAG_ID_595E6D6A 0x595e6d6au /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_5E33A973 0x5e33a973u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_5E801F3B 0x5e801f3bu /* bit, lu 0 fois, écrit 2 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_62D2B8A6 0x62d2b8a6u /* bit, lu 1 fois, écrit 1 fois ; scripts : WantedMenu_001 */
#define YW3_FLAG_ID_63FDCF39 0x63fdcf39u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_644A9210 0x644a9210u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0480 */
#define YW3_FLAG_ID_686CA92E 0x686ca92eu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_6C3ED679 0x6c3ed679u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01 */
#define YW3_FLAG_ID_6E11300A 0x6e11300au /* bit, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_6E676F2B 0x6e676f2bu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev42_4310, ev42_4330 */
#define YW3_FLAG_ID_6F281CF3 0x6f281cf3u /* bit, lu 2 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a */
#define YW3_FLAG_ID_70A6C058 0x70a6c058u /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_71C55C27 0x71c55c27u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_72A2E209 0x72a2e209u /* octet, lu 0 fois, écrit 2 fois ; scripts : ev75_3900, ev75_3920 */
#define YW3_FLAG_ID_74CAA867 0x74caa867u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev51_0300 */
#define YW3_FLAG_ID_75E319E4 0x75e319e4u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9300, ev22_9400 */
#define YW3_FLAG_ID_7659A559 0x7659a559u /* octet, lu 2 fois, écrit 0 fois ; scripts : ev98_1700 */
#define YW3_FLAG_ID_77390382 0x77390382u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_78002D2E 0x78002d2eu /* octet, lu 1 fois, écrit 1 fois ; scripts : ev51_0400 */
#define YW3_FLAG_ID_7B320FFB 0x7b320ffbu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7410, ev22_7420 */
#define YW3_FLAG_ID_7B97F16C 0x7b97f16cu /* bit, lu 2 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a */
#define YW3_FLAG_ID_7D24EA33 0x7d24ea33u /* bit, lu 1 fois, écrit 1 fois ; scripts : WatchmapMenu_002n, ev20_3100 */
#define YW3_FLAG_ID_7D2EC7B5 0x7d2ec7b5u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i31, prog_map_t402g00 */
#define YW3_FLAG_ID_7D7E3337 0x7d7e3337u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0440 */
#define YW3_FLAG_ID_7DFC0A9B 0x7dfc0a9bu /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_7FA66054 0x7fa66054u /* bit, lu 1 fois, écrit 1 fois ; scripts : MusicAppMenu_001 */
#define YW3_FLAG_ID_810F0C1B 0x810f0c1bu /* bit, lu 0 fois, écrit 2 fois ; scripts : EcommerceMenu_00341 */
#define YW3_FLAG_ID_83769BDD 0x83769bddu /* bit, lu 1 fois, écrit 1 fois ; scripts : c04a_trigger_0.01, ev51_4600 */
#define YW3_FLAG_ID_8C251D8E 0x8c251d8eu /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c08_0.01 */
#define YW3_FLAG_ID_8E8F175C 0x8e8f175cu /* octet, lu 1 fois, écrit 1 fois */
#define YW3_FLAG_ID_90D6104C 0x90d6104cu /* bit, lu 1 fois, écrit 1 fois ; scripts : HackslashMatchingMenu */
#define YW3_FLAG_ID_917146DC 0x917146dcu /* octet, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01, ev75_0310 */
#define YW3_FLAG_ID_953C6ED7 0x953c6ed7u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7420, ev22_7430 */
#define YW3_FLAG_ID_9B0A23F4 0x9b0a23f4u /* bit, lu 2 fois, écrit 0 fois */
#define YW3_FLAG_ID_9BED78C8 0x9bed78c8u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9200, ev22_9300 */
#define YW3_FLAG_ID_9C545B6C 0x9c545b6cu /* octet, lu 1 fois, écrit 1 fois ; scripts : prog_common_0.07.10 */
#define YW3_FLAG_ID_9D927E18 0x9d927e18u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8410, ev41_8430 */
#define YW3_FLAG_ID_9FCB3D0B 0x9fcb3d0bu /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_A092675D 0xa092675du /* bit, lu 1 fois, écrit 1 fois ; scripts : MainMenu_001u, phase_set_c01_0.01 */
#define YW3_FLAG_ID_A0FB20AD 0xa0fb20adu /* octet, lu 1 fois, écrit 1 fois ; scripts : ev98_0070 */
#define YW3_FLAG_ID_A5563E73 0xa5563e73u /* bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_A5CA6888 0xa5ca6888u /* octet, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101g00, prog_map_t401g00 */
#define YW3_FLAG_ID_AA225FD8 0xaa225fd8u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_AB4A328E 0xab4a328eu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9310, ev21_9330 */
#define YW3_FLAG_ID_ABCB4EE6 0xabcb4ee6u /* bit, lu 2 fois, écrit 0 fois */
#define YW3_FLAG_ID_AD4F9BC1 0xad4f9bc1u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_B03DC85F 0xb03dc85fu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_B0EA5597 0xb0ea5597u /* bit, lu 1 fois, écrit 1 fois */
#define YW3_FLAG_ID_B1560A05 0xb1560a05u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_B21DEC15 0xb21dec15u /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_B2C3D1D9 0xb2c3d1d9u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600 */
#define YW3_FLAG_ID_B546AA4B 0xb546aa4bu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6200, ev44_6400 */
#define YW3_FLAG_ID_B7500C46 0xb7500c46u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_B9AC327A 0xb9ac327au /* octet, lu 1 fois, écrit 1 fois ; scripts : CombineMenu_00348 */
#define YW3_FLAG_ID_BC3346B6 0xbc3346b6u /* bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_BC76E634 0xbc76e634u /* bit, lu 0 fois, écrit 2 fois */
#define YW3_FLAG_ID_BE91567A 0xbe91567au /* bit, lu 1 fois, écrit 1 fois ; scripts : ev98_0070 */
#define YW3_FLAG_ID_BEE6406D 0xbee6406du /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_C0573CD0 0xc0573cd0u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_C2419ADD 0xc2419addu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6200, ev44_6300 */
#define YW3_FLAG_ID_C3C194B4 0xc3c194b4u /* bit, lu 1 fois, écrit 1 fois */
#define YW3_FLAG_ID_C5C4E14F 0xc5c4e14fu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600 */
#define YW3_FLAG_ID_C5DB8BB5 0xc5db8bb5u /* octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C81DF40F 0xc81df40fu /* bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i51 */
#define YW3_FLAG_ID_C9E170FB 0xc9e170fbu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_C9F407B2 0xc9f407b2u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_CD5F7E81 0xcd5f7e81u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8300, ev22_8400 */
#define YW3_FLAG_ID_CE97DAE2 0xce97dae2u /* bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_D340810D 0xd340810du /* octet, lu 0 fois, écrit 2 fois ; scripts : ev75_3900, ev75_3920 */
#define YW3_FLAG_ID_D4EF7AD3 0xd4ef7ad3u /* octet, lu 1 fois, écrit 1 fois ; scripts : BattleMenu_007.10 */
#define YW3_FLAG_ID_D75EA854 0xd75ea854u /* bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i33 */
#define YW3_FLAG_ID_D7C5200E 0xd7c5200eu /* octet, lu 1 fois, écrit 1 fois ; scripts : ev75_0230 */
#define YW3_FLAG_ID_DA48AB57 0xda48ab57u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_DB41A85C 0xdb41a85cu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_DC4D0218 0xdc4d0218u /* bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9310, ev21_9320 */
#define YW3_FLAG_ID_DCF1E688 0xdcf1e688u /* octet, lu 2 fois, écrit 0 fois ; scripts : ev75_0410 */
#define YW3_FLAG_ID_DD256F4E 0xdd256f4eu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_DE21C988 0xde21c988u /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23 */
#define YW3_FLAG_ID_E32CCA14 0xe32cca14u /* bit, lu 1 fois, écrit 1 fois ; scripts : CreatureDictionaryMenu_001u */
#define YW3_FLAG_ID_E39F2A32 0xe39f2a32u /* bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_E5F2117D 0xe5f2117du /* bit, lu 2 fois, écrit 0 fois */
#define YW3_FLAG_ID_E678B4CF 0xe678b4cfu /* bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_EA954E8E 0xea954e8eu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8410, ev41_8420 */
#define YW3_FLAG_ID_EAACEABF 0xeaaceabfu /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0440 */
#define YW3_FLAG_ID_ECEA485E 0xecea485eu /* bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9200, ev22_9400 */
#define YW3_FLAG_ID_EE5E8CA9 0xee5e8ca9u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_EEC255FB 0xeec255fbu /* bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_F2B2DE44 0xf2b2de44u /* octet, lu 1 fois, écrit 1 fois ; scripts : CapsuleMenu_00348 */
#define YW3_FLAG_ID_F3730D78 0xf3730d78u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_F3984B98 0xf3984b98u /* bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0480 */
#define YW3_FLAG_ID_F5D3FA1F 0xf5d3fa1fu /* bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t001b12, prog_map_t001d06 */
#define YW3_FLAG_ID_F9A74330 0xf9a74330u /* bit, lu 1 fois, écrit 1 fois ; scripts : YokaiCircleMenu_001s */
#define YW3_FLAG_ID_F9B60461 0xf9b60461u /* octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000 */
#define YW3_FLAG_ID_00CC34D7 0x00cc34d7u /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_0207D8BD 0x0207d8bdu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_020FD6C1 0x020fd6c1u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_021EEDD4 0x021eedd4u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0420 */
#define YW3_FLAG_ID_0242FABE 0x0242fabeu /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_04E8E079 0x04e8e079u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_056212D8 0x056212d8u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_057387C8 0x057387c8u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_06C03313 0x06c03313u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_075DE8E9 0x075de8e9u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t201d23 */
#define YW3_FLAG_ID_07A1F0CE 0x07a1f0ceu /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_085F2942 0x085f2942u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev12_1500 */
#define YW3_FLAG_ID_08E45193 0x08e45193u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s12 */
#define YW3_FLAG_ID_0932C38E 0x0932c38eu /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_09454D88 0x09454d88u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_09757A3D 0x09757a3du /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_09A4B1F4 0x09a4b1f4u /* bit, lu 0 fois, écrit 1 fois ; scripts : TreasureMenu_0.03.50 */
#define YW3_FLAG_ID_0BB99AEA 0x0bb99aeau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_0C175F59 0x0c175f59u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_0CBF19DA 0x0cbf19dau /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_0CF17A93 0x0cf17a93u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_0E7E7F84 0x0e7e7f84u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_0F89958A 0x0f89958au /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s16 */
#define YW3_FLAG_ID_0FCD5E4A 0x0fcd5e4au /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_11FF60D2 0x11ff60d2u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s02 */
#define YW3_FLAG_ID_12A2ABAB 0x12a2ababu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_13223ACE 0x13223aceu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01 */
#define YW3_FLAG_ID_13340B9A 0x13340b9au /* octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10 */
#define YW3_FLAG_ID_14A2E263 0x14a2e263u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev40_3300 */
#define YW3_FLAG_ID_14E1E22B 0x14e1e22bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev41_9700 */
#define YW3_FLAG_ID_162F5544 0x162f5544u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_166A2C94 0x166a2c94u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1692A4CB 0x1692a4cbu /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s06 */
#define YW3_FLAG_ID_18065DA1 0x18065da1u /* bit, lu 0 fois, écrit 1 fois */
#define YW3_FLAG_ID_19605FBD 0x19605fbdu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev42_4310 */
#define YW3_FLAG_ID_1B14E780 0x1b14e780u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_1B1CE9FC 0x1b1ce9fcu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1B876C60 0x1b876c60u /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1C792399 0x1c792399u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_1D5E864B 0x1d5e864bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04a_0.01 */
#define YW3_FLAG_ID_1D78F1A4 0x1d78f1a4u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_1DD878BF 0x1dd878bfu /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_1F91229B 0x1f91229bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_2094C929 0x2094c929u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_235241D1 0x235241d1u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_243F85C8 0x243f85c8u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_2450EE16 0x2450ee16u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_257A4A3A 0x257a4a3au /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_25928421 0x25928421u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02_0.01 */
#define YW3_FLAG_ID_260B2B40 0x260b2b40u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_260EA0BA 0x260ea0bau /* bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_ID_2616504F 0x2616504fu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_28274588 0x28274588u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_29228502 0x29228502u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_292A8B7E 0x292a8b7eu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_2A239215 0x2a239215u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_2AE40DFA 0x2ae40dfau /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_2CC219CE 0x2cc219ceu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_2CEC9DE6 0x2cec9de6u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_2DB0C9DC 0x2db0c9dcu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_2E4F411B 0x2e4f411bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_2E93786F 0x2e93786fu /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_2EC7160C 0x2ec7160cu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_2FB5F9B8 0x2fb5f9b8u /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_3031BA3F 0x3031ba3fu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_3039B443 0x3039b443u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_320B9764 0x320b9764u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_3754705A 0x3754705au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_398FF868 0x398ff868u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_39CD65C5 0x39cd65c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04b_0.01 */
#define YW3_FLAG_ID_3A1AEE45 0x3a1aee45u /* octet, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_3CE6A049 0x3ce6a049u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d43 */
#define YW3_FLAG_ID_3D4BDF57 0x3d4bdf57u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_3DDE318A 0x3dde318au /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_3E77B620 0x3e77b620u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_3F0D610E 0x3f0d610eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_412973F6 0x412973f6u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_43E0B1FC 0x43e0b1fcu /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_1200 */
#define YW3_FLAG_ID_4463988F 0x4463988fu /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_45031239 0x45031239u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev28_3100 */
#define YW3_FLAG_ID_451BE1F2 0x451be1f2u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_45F8B732 0x45f8b732u /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_4712F0B9 0x4712f0b9u /* bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903 */
#define YW3_FLAG_ID_473E84D5 0x473e84d5u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_47EADFA9 0x47eadfa9u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01 */
#define YW3_FLAG_ID_4904976B 0x4904976bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04a_0.01 */
#define YW3_FLAG_ID_497DA933 0x497da933u /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_4A342DED 0x4a342dedu /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_4BEE4916 0x4bee4916u /* octet, lu 1 fois, écrit 0 fois ; scripts : ev75_0230 */
#define YW3_FLAG_ID_4CE86506 0x4ce86506u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_4E0C6AED 0x4e0c6aedu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8420 */
#define YW3_FLAG_ID_4E88C8FE 0x4e88c8feu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_4EF18959 0x4ef18959u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0410 */
#define YW3_FLAG_ID_5338B55E 0x5338b55eu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_54557147 0x54557147u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_54CF9E1A 0x54cf9e1au /* bit, lu 0 fois, écrit 1 fois ; scripts : c05a_trigger_0.01 */
#define YW3_FLAG_ID_54FBB2FF 0x54fbb2ffu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_5510BEB5 0x5510beb5u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_55130DBD 0x55130dbdu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_573FAE5C 0x573fae5cu /* bit, lu 1 fois, écrit 0 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_5793F9BF 0x5793f9bfu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_5948718D 0x5948718du /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_599448F9 0x599448f9u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_5AB1D63E 0x5ab1d63eu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01 */
#define YW3_FLAG_ID_5B9C36FE 0x5b9c36feu /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_5BBDD171 0x5bbdd171u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_5E25B594 0x5e25b594u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_5E2D816F 0x5e2d816fu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_5EEECB46 0x5eeecb46u /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_5EF98CE0 0x5ef98ce0u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_6195945D 0x6195945du /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s07 */
#define YW3_FLAG_ID_61B26DBC 0x61b26dbcu /* octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0110 */
#define YW3_FLAG_ID_63E6D2BD 0x63e6d2bdu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev41_9700 */
#define YW3_FLAG_ID_640273DE 0x640273deu /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_6404FE11 0x6404fe11u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_65A59B3D 0x65a59b3du /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_666B1DB9 0x666b1db9u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_66F85044 0x66f85044u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s03 */
#define YW3_FLAG_ID_67C8528E 0x67c8528eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_ID_67EAC0D3 0x67eac0d3u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_6AD6B861 0x6ad6b861u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0460 */
#define YW3_FLAG_ID_6B673531 0x6b673531u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8220 */
#define YW3_FLAG_ID_6B7E130F 0x6b7e130fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_6C13D716 0x6c13d716u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_6CC8B62D 0x6cc8b62du /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_6DC0A69D 0x6dc0a69du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_6DE9325E 0x6de9325eu /* octet, lu 1 fois, écrit 0 fois ; scripts : ev75_0450 */
#define YW3_FLAG_ID_6F422013 0x6f422013u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev20_5300 */
#define YW3_FLAG_ID_6F7D22E6 0x6f7d22e6u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7013A2B0 0x7013a2b0u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_7265224E 0x7265224eu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_7470CA4E 0x7470ca4eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_ID_7508E657 0x7508e657u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_7545CA28 0x7545ca28u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_758AAEEF 0x758aaeefu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_768A8E93 0x768a8e93u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_76F4EDA1 0x76f4eda1u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_77C3DC8F 0x77c3dc8fu /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_788EA51C 0x788ea51cu /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s17 */
#define YW3_FLAG_ID_7B406491 0x7b406491u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01 */
#define YW3_FLAG_ID_7CBEAA7C 0x7cbeaa7cu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_7E148B0B 0x7e148b0bu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7EC3A734 0x7ec3a734u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d41 */
#define YW3_FLAG_ID_7F702CF8 0x7f702cf8u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_7FE36105 0x7fe36105u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s13 */
#define YW3_FLAG_ID_8064E85B 0x8064e85bu /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_80E6FB7B 0x80e6fb7bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_821DB63A 0x821db63au /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_84DB8922 0x84db8922u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_85707223 0x85707223u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_862DB95A 0x862db95au /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s09 */
#define YW3_FLAG_ID_86CBD145 0x86cbd145u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_88B01DB8 0x88b01db8u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_88F63168 0x88f63168u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s01 */
#define YW3_FLAG_ID_8918456A 0x8918456au /* bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42 */
#define YW3_FLAG_ID_8927CB2D 0x8927cb2du /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_8978D9DE 0x8978d9deu /* bit, lu 0 fois, écrit 1 fois ; scripts : ev20_9000 */
#define YW3_FLAG_ID_8AA31F43 0x8aa31f43u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_8DAAB79F 0x8daab79fu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_8E2E63F1 0x8e2e63f1u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_8EB770F2 0x8eb770f2u /* bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a */
#define YW3_FLAG_ID_8F954D85 0x8f954d85u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01 */
#define YW3_FLAG_ID_8F9BF571 0x8f9bf571u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s05 */
#define YW3_FLAG_ID_8FEC09C6 0x8fec09c6u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_90081002 0x90081002u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_90091C2B 0x90091c2bu /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_901AEA27 0x901aea27u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_91B5F6A1 0x91b5f6a1u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_91ED0029 0x91ed0029u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s11 */
#define YW3_FLAG_ID_91FE905B 0x91fe905bu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_921A66F3 0x921a66f3u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_9315A1E6 0x9315a1e6u /* octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10 */
#define YW3_FLAG_ID_935E4FA0 0x935e4fa0u /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_947E7EAB 0x947e7eabu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_95CC345C 0x95cc345cu /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0420 */
#define YW3_FLAG_ID_9680C430 0x9680c430u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s15 */
#define YW3_FLAG_ID_9681FFA8 0x9681ffa8u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev51_4600 */
#define YW3_FLAG_ID_96DB972A 0x96db972au /* octet, lu 0 fois, écrit 1 fois */
#define YW3_FLAG_ID_96F73887 0x96f73887u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_97B46D86 0x97b46d86u /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_97F4804E 0x97f4804eu /* octet, lu 0 fois, écrit 1 fois ; scripts : ev75_3800 */
#define YW3_FLAG_ID_986B01DD 0x986b01ddu /* octet, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_99C5656D 0x99c5656du /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_99CC64B1 0x99cc64b1u /* bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a */
#define YW3_FLAG_ID_9A75ECDD 0x9a75ecddu /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_9A7EAB62 0x9a7eab62u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_9AEF6D93 0x9aef6d93u /* octet, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_9B06877B 0x9b06877bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_9C266F1D 0x9c266f1du /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_9C6B4362 0x9c6b4362u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_9EA8A174 0x9ea8a174u /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_9FC6CB55 0x9fc6cb55u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_9FF789D8 0x9ff789d8u /* octet, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01 */
#define YW3_FLAG_ID_9FFB255A 0x9ffb255au /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_A01C925D 0xa01c925du /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_A0415874 0xa0415874u /* bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a */
#define YW3_FLAG_ID_A0C4347F 0xa0c4347fu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04b_0.01 */
#define YW3_FLAG_ID_A33047EA 0xa33047eau /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_A3A08E99 0xa3a08e99u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_A5C496C1 0xa5c496c1u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_A81E30F8 0xa81e30f8u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_A83CA9FF 0xa83ca9ffu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01 */
#define YW3_FLAG_ID_A930E5F9 0xa930e5f9u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_AA976D73 0xaa976d73u /* bit, lu 0 fois, écrit 1 fois ; scripts : c08_trigger_0.01 */
#define YW3_FLAG_ID_AB79508A 0xab79508au /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_AE5D21E0 0xae5d21e0u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_AE97D0B4 0xae97d0b4u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05a_trigger_0.01 */
#define YW3_FLAG_ID_B02BD4B8 0xb02bd4b8u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_B0F7EDCC 0xb0f7edccu /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_B14CC857 0xb14cc857u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01 */
#define YW3_FLAG_ID_B17A8368 0xb17a8368u /* bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42 */
#define YW3_FLAG_ID_B24654E3 0xb24654e3u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_B32AC3AF 0xb32ac3afu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_B454AA80 0xb454aa80u /* bit, lu 0 fois, écrit 1 fois */
#define YW3_FLAG_ID_B46E7C16 0xb46e7c16u /* octet, lu 1 fois, écrit 0 fois ; scripts : crane_menu */
#define YW3_FLAG_ID_B4DE7495 0xb4de7495u /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t501i01 */
#define YW3_FLAG_ID_B6C85212 0xb6c85212u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_B74610A1 0xb74610a1u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_B83BCEE1 0xb83bcee1u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_B9CDBFB0 0xb9cdbfb0u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_BA359BAC 0xba359bacu /* octet, lu 0 fois, écrit 1 fois ; scripts : ev75_0210 */
#define YW3_FLAG_ID_BA5B106B 0xba5b106bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_BAD540B2 0xbad540b2u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_BB1EDF99 0xbb1edf99u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_BD36D472 0xbd36d472u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_BE7C5476 0xbe7c5476u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C0412037 0xc0412037u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_C09D1943 0xc09d1943u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_C2CAB58D 0xc2cab58du /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_C2EB2158 0xc2eb2158u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_C420E3B3 0xc420e3b3u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05_trigger_0.01 */
#define YW3_FLAG_ID_C42DF339 0xc42df339u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_C5E28984 0xc5e28984u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_C6665DEA 0xc6665deau /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_C72CE42E 0xc72ce42eu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_C7A437DD 0xc7a437ddu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_C7F0DD5A 0xc7f0dd5au /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_CA31E4E4 0xca31e4e4u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_CA9F275C 0xca9f275cu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_CC19EF0F 0xcc19ef0fu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_CC45FA6A 0xcc45fa6au /* bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01 */
#define YW3_FLAG_ID_CD5C20FD 0xcd5c20fdu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_CE758619 0xce758619u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_ID_CFB3C384 0xcfb3c384u /* octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10 */
#define YW3_FLAG_ID_D03ED610 0xd03ed610u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_D07F1A63 0xd07f1a63u /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_D09164E7 0xd09164e7u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02_0.01 */
#define YW3_FLAG_ID_D2B478E9 0xd2b478e9u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01 */
#define YW3_FLAG_ID_D7053B57 0xd7053b57u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8410 */
#define YW3_FLAG_ID_D874C477 0xd874c477u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01 */
#define YW3_FLAG_ID_D95A1176 0xd95a1176u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_DBF01019 0xdbf01019u /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_DCF9B8C5 0xdcf9b8c5u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_DD3BD2F2 0xdd3bd2f2u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_DE37D56F 0xde37d56fu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_E002768C 0xe002768cu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_E187F4A6 0xe187f4a6u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s14 */
#define YW3_FLAG_ID_E3EDAF3B 0xe3edaf3bu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01 */
#define YW3_FLAG_ID_E45B36FC 0xe45b36fcu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_E6B2C637 0xe6b2c637u /* bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01 */
#define YW3_FLAG_ID_E6EA30BF 0xe6ea30bfu /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s10 */
#define YW3_FLAG_ID_E8151E38 0xe8151e38u /* bit, lu 1 fois, écrit 0 fois */
#define YW3_FLAG_ID_E831B88D 0xe831b88du /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s18 */
#define YW3_FLAG_ID_E8FC15CC 0xe8fc15ccu /* bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01 */
#define YW3_FLAG_ID_E937AA64 0xe937aa64u /* bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01 */
#define YW3_FLAG_ID_E9B7D16F 0xe9b7d16fu /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_EA5722B0 0xea5722b0u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_EACFC400 0xeacfc400u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev40_4300 */
#define YW3_FLAG_ID_EAD61D3B 0xead61d3bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a */
#define YW3_FLAG_ID_EB6C73F4 0xeb6c73f4u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_EC01B7ED 0xec01b7edu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_EC4C9B92 0xec4c9b92u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */
#define YW3_FLAG_ID_EC89641E 0xec89641eu /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_ECAF7455 0xecaf7455u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_ED799BF4 0xed799bf4u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01 */
#define YW3_FLAG_ID_ED9113BE 0xed9113beu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01 */
#define YW3_FLAG_ID_EE64D86F 0xee64d86fu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01 */
#define YW3_FLAG_ID_EECFDA47 0xeecfda47u /* bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01 */
#define YW3_FLAG_ID_EF64A539 0xef64a539u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev20_3100 */
#define YW3_FLAG_ID_F0DD43DA 0xf0dd43dau /* bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01 */
#define YW3_FLAG_ID_F0DD63C2 0xf0dd63c2u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_F12A89CC 0xf12a89ccu /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s08 */
#define YW3_FLAG_ID_F26E648B 0xf26e648bu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8210 */
#define YW3_FLAG_ID_F27742B5 0xf27742b5u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_F4C0BCD4 0xf4c0bcd4u /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_F51A86AC 0xf51a86acu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250 */
#define YW3_FLAG_ID_F5709A89 0xf5709a89u /* bit, lu 0 fois, écrit 1 fois ; scripts : t001i62 */
#define YW3_FLAG_ID_F5AFA837 0xf5afa837u /* bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42 */
#define YW3_FLAG_ID_F642F7DE 0xf642f7deu /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0450 */
#define YW3_FLAG_ID_F65EA124 0xf65ea124u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01 */
#define YW3_FLAG_ID_F6855B16 0xf6855b16u /* octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_F76E3E91 0xf76e3e91u /* bit, lu 1 fois, écrit 0 fois ; scripts : ev42_4330 */
#define YW3_FLAG_ID_F7D4EB06 0xf7d4eb06u /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_F831790F 0xf831790fu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01 */
#define YW3_FLAG_ID_F89CC5E7 0xf89cc5e7u /* bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s04 */
#define YW3_FLAG_ID_FA89A9CE 0xfa89a9ceu /* bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d45 */
#define YW3_FLAG_ID_FC3A205A 0xfc3a205au /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_FC708C2F 0xfc708c2fu /* bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01 */
#define YW3_FLAG_ID_FD0461E9 0xfd0461e9u /* bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0460 */
#define YW3_FLAG_ID_FD82471E 0xfd82471eu /* bit, lu 1 fois, écrit 0 fois ; scripts : ev40_4500 */
#define YW3_FLAG_ID_FDA78697 0xfda78697u /* bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01 */
#define YW3_FLAG_ID_FEE39169 0xfee39169u /* bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01 */

#ifdef YW3_FLAGS_TABLE
typedef struct Yw3FlagInfo {
    uint32_t id;
    const char *name; /* « ev50_6100 », « ARGENT_MAX_999999 », ou NULL si inconnu */
    int byte;         /* 1 : drapeau octet, 0 : bit */
    const char *info; /* rôle ou utilisation */
} Yw3FlagInfo;
static const Yw3FlagInfo yw3_flag_table[] = {
    {0x07596c9eu, "ARGENT_MAX_999999", 0, "[lu] bit : plafond d'argent 999 999 au lieu de 300 000 ; bit, lu 51 fois, écrit 1 fois ; scripts : ConfigMenu_001a, MainMenu_0.07.07, MainMenu_002i (+3)"},
    {0x5eea3531u, "PERSONNAGE_IMPOSE", 0, "[lu] bit : le personnage joué est celui de YW3_FLAG_PERSONNAGE_CHOIX ; bit, lu 43 fois, écrit 0 fois ; scripts : ConfigMenu_001a, HackSlashMemberMenu_3.01.01, InspectionGameMenu_00509 (+16)"},
    {0xdf0b0383u, "EV_BRANCH_01", 1, "[lu] octet : nom trouvé dans le code (« ev_branch_01 »), choix d'un événement ; octet, lu 33 fois, écrit 5 fois ; scripts : MovieAppMenu, c02a_trigger_0.01, ev41_7200 (+8)"},
    {0x81b5a9fcu, "wanted_no", 1, "octet, lu 19 fois, écrit 6 fois ; scripts : ev76_0100, ev76_0200, ev76_0300 (+4)"},
    {0x43677dbau, "DONNEES_JOUEUR_AUTRES", 0, "[lu] bit : le jeu prend l'autre jeu de données du joueur (argent...) ; bit, lu 18 fois, écrit 2 fois ; scripts : prog_common_0.07.10, prog_common_002i, prog_common_00323 (+3)"},
    {0x2a329223u, "time_lock", 0, "bit, lu 8 fois, écrit 10 fois ; scripts : ev75_0230, phase_set_c03_0.01, phase_set_c04_0.01 (+9)"},
    {0x46025239u, "EV_BRANCH_02", 1, "[lu] octet : nom trouvé dans le code (« ev_branch_02 ») ; octet, lu 13 fois, écrit 1 fois ; scripts : MovieAppMenu, ev27_0100, ev27_0300 (+6)"},
    {0x20e01a08u, "watch_dream_release", 0, "bit, lu 4 fois, écrit 3 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+2)"},
    {0x310562afu, "EV_BRANCH_03", 1, "[lu] octet : nom trouvé dans le code (« ev_branch_03 ») ; octet, lu 2 fois, écrit 5 fois ; scripts : MovieAppMenu, c08_trigger_0.01"},
    {0xc9604633u, "ev03_7850", 0, "bit, lu 0 fois, écrit 6 fois ; scripts : c03b_trigger_0.01"},
    {0xed90c49bu, "watch_dream_release_f", 0, "bit, lu 4 fois, écrit 1 fois ; scripts : DictionaryMenu_00508, DictionaryMenu_00702, DictionaryMenu_5.00.39 (+1)"},
    {0x124b951cu, "ev03_5300", 0, "bit, lu 0 fois, écrit 4 fois ; scripts : c03b_trigger_0.01"},
    {0x65d5b885u, "exist_mitibiki_tbox", 0, "bit, lu 1 fois, écrit 3 fois ; scripts : ev98_0030, ev98_0070"},
    {0x0676d967u, "ev11_1950", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1900, ev11_1950"},
    {0x07b4b350u, "ev11_1850", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1800, ev11_1850"},
    {0x086588dfu, "ev11_1150", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1100, ev11_1150"},
    {0x0a233686u, "ev11_1250", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1200, ev11_1250"},
    {0x0be15cb1u, "ev11_1350", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1300, ev11_1350"},
    {0x0ce8f46du, "ev11_1750", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1700, ev11_1750"},
    {0x0d2a9e5au, "ev11_1650", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1600, ev11_1650"},
    {0x0eae4a34u, "ev11_1450", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1400, ev11_1450"},
    {0x0f6c2003u, "ev11_1550", 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev11_1500, ev11_1550"},
    {0x1c859770u, "ev98_1150", 0, "bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01"},
    {0xcd4f7f81u, "hlp_2090", 0, "bit, lu 1 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501"},
    {0xf05b443cu, "ev75_8100", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8100, ev75_8110"},
    {0xf21dfa65u, "ev75_8200", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8200, ev75_8210"},
    {0xf3df9052u, "ev75_8300", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8300, ev75_8310"},
    {0xf4d6388eu, "ev75_8700", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8700, ev75_8710"},
    {0xf51452b9u, "ev75_8600", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8600, ev75_8610"},
    {0xf69086d7u, "ev75_8400", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8400, ev75_8410"},
    {0xf752ece0u, "ev75_8500", 0, "bit, lu 2 fois, écrit 1 fois ; scripts : ev75_8500, ev75_8510"},
    {0x008b4635u, "good_boy_b_usa", 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350"},
    {0x01b1e881u, "ev07_1700", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x02353cefu, "ev07_1500", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x04549fbeu, "hlp_2110", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501"},
    {0x0b544d2eu, "ev51_1200_020", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x124f7c6fu, "ev51_1200_030", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x14fd84f5u, "warp_t103g00", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01"},
    {0x15423dc0u, "ev03_5700", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01, c03b_trigger_0.01"},
    {0x1d4faeffu, "hlp_2100", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_menu_00501"},
    {0x20791eedu, "ev51_1200_010", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x2e4d332eu, "ev02_1450", 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev25_5150, ev25_5300"},
    {0x37a8c4b3u, "ev98_1160", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x38a0459bu, "ev51_1200_100", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x40382213u, "ev50_4820", 0, "bit, lu 2 fois, écrit 0 fois ; scripts : c04b_trigger_0.01"},
    {0x4415dbe9u, "ev51_1200_050", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x472b3ce5u, "good_boy_a_usa", 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350"},
    {0x47a1581au, "warp_t106i11", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01"},
    {0x5aee92dfu, "ev08_3700", 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_4700"},
    {0x640182bdu, "ev04_6550", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c04b_trigger_0.01"},
    {0x7f42c8aau, "ev07_1550", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x80f13db5u, "ev06_btl0010", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01"},
    {0x87259a2fu, "ev04_1700", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c04a_trigger_0.01"},
    {0x8818bd3du, "ev07_5200", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x89dad70au, "ev07_5300", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x8a5e0364u, "ev07_5100", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x8b63554eu, "hlp_0920", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501"},
    {0x9278640fu, "hlp_0930", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, prog_menu_00501"},
    {0x92999d1du, "ev04_2300", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01"},
    {0x98ebac8au, "ev07_6100", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x9949eff9u, "bad_boy_b_usa", 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350"},
    {0x9aad12d3u, "ev07_6200", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x9ed422fcu, "orgeTimeMode", 1, "octet, lu 1 fois, écrit 1 fois ; scripts : c03_trigger_0.01, ev98_1030"},
    {0xa04e068du, "hlp_0910", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : prog_menu_00501"},
    {0xa92be93du, "ev98_1180", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0xac41e390u, "warp_t102g00", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01"},
    {0xae071533u, "ev04_btl0010", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c04_trigger_0.01"},
    {0xc3fc03f4u, "warp_t108g00", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01, phase_set_c05b_0.01"},
    {0xc739aa66u, "ev08_4700", 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev08_2800, ev08_3700"},
    {0xca6678fau, "ev03_btl0010", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c03_trigger_0.01, c03a_trigger_0.01"},
    {0xd0f6d917u, "red_box_open", 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0230"},
    {0xdee99529u, "bad_boy_a_usa", 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01, ev51_1350"},
    {0xe66b69c3u, "ev75_0290", 0, "bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0xe90eb287u, "ev08_2800", 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev08_3700, ev08_4700"},
    {0x00fe3af2u, "ev03_6300", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x013c50c5u, "ev03_6200", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x031b4a45u, "ev04_5800", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x040f2432u, "boss_x681000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01"},
    {0x05b12c77u, "ev03_6400", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x06087207u, "ev05_8020", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x0635f819u, "ev03_6600", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x077a2a6au, "ev07_1200", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x0aa991ebu, "warp_t401i02", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01"},
    {0x0cabd513u, "ev03_6800", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x11853600u, "boss_x661000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x14a897ebu, "hlp_0295", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348"},
    {0x18e7d676u, "boss_x632000_04", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c08_trigger_0.01"},
    {0x1c1be5dau, "ev11_2450", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2450"},
    {0x1fdc10cau, "ev03_5900", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x20da73abu, "ev03_0400", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x235ea7c5u, "ev03_0600", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01"},
    {0x24903f5au, "ev10_6500", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0x252cec92u, "climb_pole_lv_m", 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010"},
    {0x2552556du, "ev10_6400", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0x32c0e1a6u, "ev12_0750", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : mi001100"},
    {0x32df7396u, "warp_t001d21", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01"},
    {0x354064dau, "ev78_1700", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev78_1700"},
    {0x366bb8bdu, "ev75_0300", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x3a2d413du, "ev05_8800", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x3dcc6393u, "hlp_1120", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0x4686c059u, "ev02_2000", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x4bdfe95fu, "ev08_0500", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x4f94c79eu, "ev02_9990", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x50984738u, "hlp_5090", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x517c7932u, "ev02_1700", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x5291f726u, "ev05_9990", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05_trigger_0.01"},
    {0x58bd57a2u, "ev51_9610", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0x58fc13f4u, "warp_t501i01", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : WarpMenu_001c"},
    {0x59653864u, "boss_x631000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01"},
    {0x59a0a697u, "hlp_1160", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0x5a640058u, "warp_t101i02", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c11_0.01"},
    {0x5bc58ed6u, "ev09_btl0610", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01"},
    {0x5ca8dd9au, "ev10_6250", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0x5f48f264u, "ev09_btl0010", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01"},
    {0x616c119fu, "ev11_2400", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2400"},
    {0x621bd94du, "warp_t131d03", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01"},
    {0x6264b703u, "ev05_8060", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01"},
    {0x64c26364u, "hlp_0290", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : RaftCustomizeMenu_00348"},
    {0x65abe52au, "ev06_3000", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0x67a7d374u, "ev11_2100", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_2100"},
    {0x6ce829a5u, "hlp_3080", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x6d52c4e7u, "forecast_usa_w2_tornado", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev98_2100"},
    {0x705d6a1fu, "ev11_1600", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1600"},
    {0x70e8dd15u, "ev09_btl0620", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c09_trigger_0.01"},
    {0x719f0028u, "ev11_1700", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1700"},
    {0x721bd446u, "ev11_1500", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1500"},
    {0x728df554u, "hlp_1150", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0x73d9be71u, "ev11_1400", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1400"},
    {0x73fb3bd6u, "ev04_5250", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01"},
    {0x75127c9au, "ev11_1100", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1100"},
    {0x75e9d668u, "ev10_9900", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0x75f318e4u, "hlp_3090", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x7696a8f4u, "ev11_1300", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1300"},
    {0x7754c2c3u, "ev11_1200", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1200"},
    {0x7ac34715u, "ev11_1800", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1800"},
    {0x7b012d22u, "ev11_1900", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev11_1900"},
    {0x7c1b3812u, "hlp_0380", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : InspectionGameMenu_00509"},
    {0x7dd95225u, "hlp_0280", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : race_menu_002i"},
    {0x7fa77d4eu, "ev01_3400", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0x80989646u, "hlp_5100", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x80fc9578u, "ev01_btl0050", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0x83c94244u, "ev03_2800", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x84c8143bu, "ev03_9990", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x84cd2b32u, "warp_t131i01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01"},
    {0x852a46f0u, "ev04_btl0020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x86f4d098u, "hlp_0320", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0x885ba9a9u, "ev09_0800", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x8a49b50bu, "ev05_9500", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01"},
    {0x8dda13fcu, "ev03_2000", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x90be879du, "ev03_1900", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x90df2344u, "ev04_2000", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04a_trigger_0.01"},
    {0x917cedaau, "ev03_1800", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x95cf38fau, "boss_x621000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x9983a707u, "hlp_5110", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x99cd2483u, "ev04_9990", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x99e7a439u, "ev01_btl0040", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0x99ef4deeu, "PERSONNAGE_CHOIX", 1, "[lu] octet : personnage joué quand YW3_FLAG_PERSONNAGE_IMPOSE vaut 1 ; octet, lu 1 fois, écrit 0 fois"},
    {0x9a20aa97u, "ev03_1700", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x9c6b35b7u, "hlp_0130", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x9f0a31e3u, "boss_x651000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0x9fefe1d9u, "hlp_0330", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : MusicGameMenu_00325"},
    {0xa2823dc8u, "hlp_0045", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903"},
    {0xa7b577c3u, "hlp_3200", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : robotbattle_menu"},
    {0xabb5c585u, "hlp_5130", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xabdc6e76u, "ev06_btl0020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0xadd9835bu, "hlp_0310", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0xb2aef4c4u, "hlp_5120", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xb2c75f37u, "ev06_btl0030", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0xb2f4b6c2u, "ev04_btl5020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01"},
    {0xb2fe351au, "climb_pole_lv_f", 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0010"},
    {0xb5891c2bu, "wanted_phase", 1, "octet, lu 0 fois, écrit 1 fois ; scripts : ev98_1060"},
    {0xb8425d97u, "ev03_7300", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0xbfa26de6u, "day_wanted_found", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev98_1060"},
    {0xc06c69deu, "boss_x631000_02", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0xc0912bc4u, "boss_x701000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c10_trigger_0.01"},
    {0xc1eecf48u, "ev02_btl5020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0xca319231u, "hlp_0150", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xcbf3f806u, "hlp_0050", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903"},
    {0xcfbd03bfu, "ev01_btl0020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0xd0ae771eu, "hlp_0340", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : DinnerGameMenu_00338"},
    {0xd32aa370u, "hlp_0140", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xd480c36fu, "ev02_5900", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0xd6a632feu, "ev01_btl0030", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0xd6c231c0u, "hlp_5160", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xd7d6b395u, "ev50_6100", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t106d41"},
    {0xd8843ddfu, "hlp_3150", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xd8f5fe09u, "ev02_btl5030", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0xd9e72dffu, "warp_t404g00", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c07_0.01"},
    {0xdd1d6cb9u, "ev02_btl0010", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xdd2f369eu, "boss_x671000_01", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04b_trigger_0.01"},
    {0xdd39f2c8u, "hlp_0940", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_menu_00501"},
    {0xde40daa8u, "orgeTimeGoalId", 1, "octet, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0xe14b2b39u, "ev03_btl0020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0xe3bb86b9u, "ev04_2850", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0xe490507cu, "ev01_btl0010", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0xe4f45342u, "hlp_5140", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xe6fd3945u, "ev01_4200", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0xe8b5d423u, "ev25_4100", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02a_trigger_0.01"},
    {0xeab25f5du, "hlp_3170", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xeac39c8bu, "ev02_btl5010", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0xeb86a00eu, "ev02_0400", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xec74a220u, "ev03_8800", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0xeec9b68bu, "ev02_0300", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xef2b0e3bu, "ev02_btl0030", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xf1253063u, "ev08_1600", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xf26b042bu, "hlp_3060", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xf3a96e1cu, "hlp_3160", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xf5a512bbu, "t405d21_shortcut_01", 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t405d11"},
    {0xf6303f7au, "ev02_btl0020", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xfdb888c8u, "ev03_btl5010", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0xfdef6203u, "hlp_5150", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xfebeb601u, "ev03_2850", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0xff705882u, "ev75_0280", 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xc629e7f8u, NULL, 1, "octet, lu 309 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+11)"},
    {0x6e9a22cfu, NULL, 0, "bit, lu 120 fois, écrit 61 fois ; scripts : phase_set_c01_0.01, prog_common_001, prog_common_001b (+10)"},
    {0xa45a65ecu, NULL, 1, "octet, lu 38 fois, écrit 39 fois ; scripts : CapsuleMenu_00348, DartsMenu_00345, MainMenu_0.07.07 (+23)"},
    {0x053da610u, NULL, 0, "bit, lu 1 fois, écrit 52 fois ; scripts : c02_trigger_0.01, c03_trigger_0.01, c03a_trigger_0.01 (+26)"},
    {0xbe28c919u, NULL, 1, "octet, lu 42 fois, écrit 9 fois ; scripts : common_trigger_0.01, ev75_0230, prog_common_001 (+14)"},
    {0xacaa3d15u, NULL, 0, "bit, lu 1 fois, écrit 48 fois ; scripts : c03b_trigger_0.01, c04b_trigger_0.01, c05b_trigger_0.01 (+12)"},
    {0x7e34d611u, NULL, 0, "bit, lu 35 fois, écrit 13 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+14)"},
    {0xaff78d0cu, NULL, 0, "bit, lu 25 fois, écrit 22 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+17)"},
    {0x5af7b8d2u, NULL, 0, "bit, lu 38 fois, écrit 1 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+19)"},
    {0xb443aa77u, NULL, 0, "bit, lu 2 fois, écrit 35 fois ; scripts : c03b_trigger_0.01, c04b_trigger_0.01, c05b_trigger_0.01 (+9)"},
    {0x67c9d091u, NULL, 0, "bit, lu 3 fois, écrit 33 fois ; scripts : ev75_0410, ev75_0420, ev75_0430 (+14)"},
    {0x67b99c8eu, NULL, 0, "bit, lu 33 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+11)"},
    {0x0d6b2df9u, NULL, 1, "octet, lu 16 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0x6926965fu, NULL, 0, "bit, lu 30 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+9)"},
    {0x2f508d80u, NULL, 1, "octet, lu 14 fois, écrit 15 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0x9076e662u, NULL, 1, "octet, lu 10 fois, écrit 19 fois ; scripts : CapsuleMenu_00348, DartsMenu_00345, MainMenu_0.07.07 (+19)"},
    {0x8a81d006u, NULL, 0, "bit, lu 13 fois, écrit 12 fois ; scripts : DictionaryMenu_001, DictionaryMenu_001a, DictionaryMenu_001d (+9)"},
    {0x0b87db54u, NULL, 0, "bit, lu 24 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+5)"},
    {0x0baaabf7u, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x0cc76feeu, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x4e0c7007u, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x5fe6667au, NULL, 1, "octet, lu 18 fois, écrit 6 fois ; scripts : c01_trigger_0.01, ev01_4800, ev01_4900 (+1)"},
    {0x751bd74au, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x7cad9b61u, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x92a3fa4du, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x95ce3e54u, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xb4d0f387u, NULL, 0, "bit, lu 22 fois, écrit 2 fois ; scripts : BattleMenu_Ex_001, BattleMenu_Ex_001a, BattleMenu_Ex_001t (+12)"},
    {0xd70521bdu, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xe2c90ec2u, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xe5a4cadbu, NULL, 1, "octet, lu 12 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x61195a40u, NULL, 0, "bit, lu 1 fois, écrit 22 fois ; scripts : RecoverPointMenu_002f, c03b_trigger_0.01, c06_trigger_0.01 (+7)"},
    {0x487ce688u, NULL, 0, "bit, lu 20 fois, écrit 2 fois ; scripts : BattleMenu_001, BattleMenu_001a, BattleMenu_001p (+19)"},
    {0x64ea5265u, NULL, 1, "octet, lu 17 fois, écrit 5 fois ; scripts : ev75_7540, prog_common_0.07.10, prog_common_00338 (+1)"},
    {0xf3388bedu, NULL, 1, "octet, lu 17 fois, écrit 5 fois ; scripts : ev75_7540, prog_common_0.07.10, prog_common_00338 (+1)"},
    {0xb164a519u, NULL, 1, "octet, lu 21 fois, écrit 0 fois ; scripts : ev28_3250, ev28_3300, ev28_6220 (+3)"},
    {0xb42589b1u, NULL, 0, "bit, lu 20 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01, prog_common_001, prog_common_001b (+12)"},
    {0x3e1e067au, NULL, 0, "bit, lu 19 fois, écrit 1 fois ; scripts : BattleMenu_001w, BattleMenu_001y, BattleMenu_002d (+16)"},
    {0xada935d1u, NULL, 0, "bit, lu 19 fois, écrit 0 fois ; scripts : prog_common_002i, prog_common_00323, prog_common_00334 (+3)"},
    {0xd3cf30a4u, NULL, 1, "octet, lu 15 fois, écrit 3 fois ; scripts : c07_trigger_0.01, ev07_3150, ev07_3250 (+1)"},
    {0x073475ddu, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x0e8239f6u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x10f4ccaeu, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x169c1ea3u, NULL, 0, "bit+octet, lu 14 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+13)"},
    {0x179908b7u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x1be6116au, NULL, 0, "bit, lu 0 fois, écrit 16 fois ; scripts : ev75_0210, ev75_0220, prog_common_0.07.10 (+13)"},
    {0x609e3821u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x67f3fc38u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x7033454bu, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x79850960u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x7ee8cd79u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x89fd9d14u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x90e6ac55u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0x978b684cu, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0xe08c58dau, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0xe7e19cc3u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0xfefaad82u, NULL, 0, "bit, lu 15 fois, écrit 1 fois ; scripts : ev75_3600, ev75_3610, ev75_3620 (+12)"},
    {0xd97587dfu, NULL, 0, "bit, lu 0 fois, écrit 15 fois ; scripts : ev75_0410, prog_common_0.07.10, prog_common_001 (+12)"},
    {0x03b88ffdu, NULL, 1, "octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0x43ec8993u, NULL, 0, "bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0x7e3d8f19u, NULL, 0, "bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0x9ab1de47u, NULL, 1, "octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xa1a4a14du, NULL, 0, "bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xc2bd02e7u, NULL, 0, "bit, lu 6 fois, écrit 8 fois ; scripts : c03a_trigger_0.01, common_trigger_0.01, phase_set_c03a_0.01 (+4)"},
    {0xde3aec45u, NULL, 1, "octet, lu 6 fois, écrit 8 fois ; scripts : common_trigger_0.01"},
    {0xe261d9feu, NULL, 0, "bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xebb229abu, NULL, 1, "octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xefafa129u, NULL, 0, "bit, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xf84da5f1u, NULL, 1, "octet, lu 0 fois, écrit 14 fois ; scripts : prog_common_0.07.10, prog_common_001, prog_common_001b (+11)"},
    {0xad5c86b8u, NULL, 0, "bit, lu 0 fois, écrit 13 fois ; scripts : phase_set_c02b_0.01, phase_set_c03b_0.01, phase_set_c05b_0.01"},
    {0x0042d17eu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x072f1567u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x09a940c3u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x1437657eu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x1782680du, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x1dab1698u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+4)"},
    {0x1e342426u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x2389fe38u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x24e43a21u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x2a3fb213u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x34c96973u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x44b7e391u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x4750fa3du, NULL, 1, "octet, lu 0 fois, écrit 12 fois ; scripts : common_trigger_0.01"},
    {0x548eceaeu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x56024c7fu, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x5d388285u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x6085589bu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x61dcbc4du, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x693314b0u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x6e5ed0a9u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x712fafd2u, NULL, 1, "octet, lu 0 fois, écrit 12 fois ; scripts : c03b_trigger_0.01"},
    {0x736913a3u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x7745e1e8u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x8050b185u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x85e6663cu, NULL, 0, "bit, lu 5 fois, écrit 7 fois ; scripts : ev76_0200, ev76_0300, ev76_0610 (+3)"},
    {0x873d759cu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x91b9489cu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : phase_set_c01_0.01, phase_set_c07_0.01, phase_set_c98_0.01 (+4)"},
    {0x94eaabb5u, NULL, 0, "bit, lu 3 fois, écrit 9 fois ; scripts : c03b_trigger_0.01, phase_set_c03b_0.01"},
    {0x994b80c4u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xa5011b7eu, NULL, 0, "bit, lu 2 fois, écrit 10 fois ; scripts : c03b_trigger_0.01, phase_set_c01_0.01, phase_set_c02_0.01 (+1)"},
    {0xb2e1ef95u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xb3bb0432u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xba80af82u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xbded6b9bu, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xcaea5b0du, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xd16562a1u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xd960db28u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xee4cb052u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xeebe2b1au, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xef24e3e5u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xf03a450au, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xf7578113u, NULL, 0, "bit, lu 0 fois, écrit 12 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0xfc0b84f4u, NULL, 0, "bit, lu 12 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+9)"},
    {0x0646f45eu, NULL, 1, "octet, lu 10 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, prog_menu_00501"},
    {0x48b689e4u, NULL, 0, "bit, lu 7 fois, écrit 4 fois ; scripts : ev76_0400, ev98_1940, prog_common_0.07.10 (+1)"},
    {0x8446bebbu, NULL, 1, "octet, lu 7 fois, écrit 4 fois ; scripts : GymMenuBuildupExe_001a, GymMenu_001a, ev98_1200 (+3)"},
    {0x8e0e672cu, NULL, 0, "bit, lu 10 fois, écrit 1 fois ; scripts : ev20_4200, ev20_9450, phase_set_c98_0.01 (+8)"},
    {0x2b660368u, NULL, 1, "octet, lu 5 fois, écrit 5 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+2)"},
    {0x40ba71a2u, NULL, 0, "bit, lu 5 fois, écrit 5 fois ; scripts : FriendBookFriendListMenu_00330, FriendBookMenu_00330, FriendBookRankingMenu_00330 (+5)"},
    {0x4ae86950u, NULL, 0, "bit, lu 5 fois, écrit 5 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+2)"},
    {0x76fc474fu, NULL, 0, "bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d32"},
    {0x7f4a0b64u, NULL, 0, "bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d32"},
    {0x906afb40u, NULL, 0, "bit, lu 3 fois, écrit 7 fois ; scripts : ev75_0450, ev75_0460, ev75_0470 (+1)"},
    {0xb6575688u, NULL, 0, "bit, lu 7 fois, écrit 3 fois ; scripts : prog_map_t102d31"},
    {0xfe232b46u, NULL, 0, "bit, lu 8 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, phase_set_c98_0.01, prog_common_001 (+7)"},
    {0x032ea1a4u, NULL, 0, "bit, lu 1 fois, écrit 8 fois ; scripts : ev75_0230, phase_set_c03_0.01, phase_set_c04_0.01 (+1)"},
    {0x035b3f5cu, NULL, 0, "bit, lu 6 fois, écrit 3 fois ; scripts : MainMenu_0.07.07, MainMenu_002i, c02b_trigger_0.01 (+4)"},
    {0x176f56bbu, NULL, 0, "bit, lu 8 fois, écrit 1 fois ; scripts : SaveLoadMenu_001, c10_trigger_0.01, ev10_7000 (+3)"},
    {0x1c366312u, NULL, 0, "bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0410, ev75_0420 (+4)"},
    {0x25614349u, NULL, 0, "bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0450, ev75_0460 (+4)"},
    {0x42a66af6u, NULL, 1, "octet, lu 9 fois, écrit 0 fois ; scripts : ev76_0100, ev76_0700"},
    {0x52042509u, NULL, 1, "octet, lu 7 fois, écrit 2 fois ; scripts : ElevatorMenu_0.03.44, prog_map_t001d51, prog_menu_00501"},
    {0x533256d6u, NULL, 0, "bit, lu 1 fois, écrit 8 fois ; scripts : phase_set_c07_0.01, phase_set_c08_0.01, phase_set_c10_0.01 (+1)"},
    {0x8be4ba9au, NULL, 0, "bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0410, ev75_0420 (+4)"},
    {0x9d7e7649u, NULL, 0, "bit, lu 3 fois, écrit 6 fois ; scripts : CapsuleMenu_00348, c02a_trigger_0.01, c03b_trigger_0.01 (+1)"},
    {0xb2b39ac1u, NULL, 0, "bit, lu 3 fois, écrit 6 fois ; scripts : common_trigger_0.01, ev75_0450, ev75_0460 (+4)"},
    {0x5841a738u, NULL, 0, "bit, lu 1 fois, écrit 7 fois ; scripts : phase_set_c04a_0.01, phase_set_c05a_0.01, phase_set_c07_0.01 (+1)"},
    {0x5f4d2e4du, NULL, 0, "bit, lu 2 fois, écrit 6 fois ; scripts : common_trigger_0.01, prog_map_t101i31, prog_map_t402g00"},
    {0x6c260eccu, NULL, 0, "bit, lu 1 fois, écrit 7 fois ; scripts : AuraReleaseMenu_003.08, prog_common_0.07.10, prog_common_002i (+4)"},
    {0x7dd2686du, NULL, 0, "bit, lu 6 fois, écrit 2 fois ; scripts : c03a_trigger_0.01, phase_set_c03a_0.01, prog_common_0.07.10 (+3)"},
    {0xa70e53dcu, NULL, 1, "octet, lu 6 fois, écrit 2 fois ; scripts : phase_set_c01_0.01, prog_common_002i, prog_common_00323 (+4)"},
    {0xab5b9e4eu, NULL, 0, "bit, lu 6 fois, écrit 2 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+3)"},
    {0xeb671121u, NULL, 0, "bit, lu 4 fois, écrit 4 fois ; scripts : c01_trigger_0.01"},
    {0xf19e0a16u, NULL, 1, "octet, lu 5 fois, écrit 3 fois ; scripts : prog_map_t101i31, prog_map_t402g00"},
    {0xf1b0ed54u, NULL, 0, "bit, lu 2 fois, écrit 6 fois ; scripts : c07_trigger_0.01, ev07_2200, ev07_2400"},
    {0x0030a6b0u, NULL, 0, "bit, lu 5 fois, écrit 2 fois ; scripts : MainMenu_0.07.07, MainMenu_001, MainMenu_001a (+4)"},
    {0x4a9754f9u, NULL, 0, "bit, lu 2 fois, écrit 5 fois ; scripts : phase_set_c01_0.01, prog_map_t102d31, prog_map_t102d32"},
    {0xb16cfb41u, NULL, 0, "bit, lu 7 fois, écrit 0 fois ; scripts : prog_common_001, prog_common_001b, prog_common_001d (+4)"},
    {0x01ed6a71u, NULL, 0, "bit, lu 1 fois, écrit 5 fois ; scripts : phase_set_c01_0.01, prog_map_t102d31, prog_map_t102d32"},
    {0x07e61b09u, NULL, 0, "bit, lu 5 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, prog_common_0.07.10, prog_common_00323 (+3)"},
    {0x1288236du, NULL, 0, "bit, lu 5 fois, écrit 1 fois ; scripts : ZombieSelectMenu_003.23, ev98_1700"},
    {0x138c2632u, NULL, 0, "bit, lu 0 fois, écrit 6 fois ; scripts : ev42_3600"},
    {0x3abc5212u, NULL, 1, "octet, lu 3 fois, écrit 3 fois ; scripts : ScratchMenu_001, common_trigger_0.01"},
    {0x3cdb0d89u, NULL, 0, "bit, lu 6 fois, écrit 0 fois ; scripts : ev98_0100, prog_map_t103g00, prog_map_t403g00"},
    {0x41bcee10u, NULL, 0, "bit, lu 2 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x79a2abebu, NULL, 0, "bit, lu 5 fois, écrit 1 fois ; scripts : GekigaSwitchMenu, ev51_1200, prog_common_0.07.10"},
    {0x97580970u, NULL, 1, "octet, lu 3 fois, écrit 3 fois ; scripts : phase_set_c03_0.01"},
    {0xde415994u, NULL, 1, "octet, lu 4 fois, écrit 2 fois ; scripts : CapsuleMenu_00348"},
    {0xeb87e5abu, NULL, 0, "bit, lu 4 fois, écrit 2 fois ; scripts : FriendBookEditTopMenu_001a, prog_map_t103g00, prog_map_t403g00"},
    {0xec5a92f8u, NULL, 1, "octet, lu 3 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940"},
    {0x187d3371u, NULL, 0, "bit, lu 5 fois, écrit 0 fois"},
    {0x21efc7c8u, NULL, 0, "bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0x232c6951u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : c02_trigger_0.01, phase_set_c01_0.01, phase_set_c98_0.01"},
    {0x285bfbdbu, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01, phase_set_c10_0.01, prog_common_0.07.10"},
    {0x5ba074ecu, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2)"},
    {0x5cb6e872u, NULL, 0, "bit, lu 3 fois, écrit 2 fois ; scripts : ElevatorMenu_0.03.44, prog_map_t001d51, prog_menu_00501"},
    {0x6d258626u, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : c04b_trigger_0.01"},
    {0x76ea5ae7u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x781dcd97u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x78db4509u, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01"},
    {0x7f5c16ccu, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x8e8d5e84u, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : prog_map_t103g00, prog_map_t403g00"},
    {0x8f67b9f8u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x9058ce31u, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2)"},
    {0x915277e0u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0x9b933272u, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : phase_set_c98_0.01, prog_common_001u, prog_common_002c (+2)"},
    {0xa3219494u, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : c02b_trigger_0.01"},
    {0xa68aef18u, NULL, 0, "bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0xafb28f3cu, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0xb5ae15c0u, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2)"},
    {0xc067226cu, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01"},
    {0xc2a92556u, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2)"},
    {0xd2d28d82u, NULL, 0, "bit, lu 0 fois, écrit 5 fois ; scripts : common_trigger_0.01"},
    {0xd8b5bfaau, NULL, 0, "bit, lu 1 fois, écrit 4 fois ; scripts : prog_map_t102d31, prog_map_t102d32"},
    {0xe434ffffu, NULL, 0, "bit, lu 3 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+2)"},
    {0xe4ed480eu, NULL, 1, "octet, lu 2 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940"},
    {0xe75ffea7u, NULL, 0, "bit, lu 5 fois, écrit 0 fois ; scripts : ev40_5310, ev40_5320, ev40_5330 (+2)"},
    {0xfae09004u, NULL, 0, "bit, lu 4 fois, écrit 1 fois ; scripts : CreatureDictionaryMenu_001u, ObserveMenu_00508, YSpotMenu_001 (+2)"},
    {0x059ccbe2u, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : c05a_trigger_0.01, c05b_trigger_0.01"},
    {0x066351c6u, NULL, 0, "bit, lu 2 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, c03_trigger_0.01 (+1)"},
    {0x098025c8u, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : phase_set_c01_0.01, yw_battle_sys_009.02"},
    {0x167470f5u, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0x182a5fedu, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01"},
    {0x1ba5df5du, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x1bb6b5f6u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10"},
    {0x1d0822f7u, NULL, 0, "bit, lu 2 fois, écrit 2 fois ; scripts : MainMenu_001, MainMenu_001a, phase_set_c02_0.01 (+1)"},
    {0x23129852u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : EquipMenu_00313, ItemMenu_001u"},
    {0x2436d95cu, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x4dbf8dc0u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9260 (+1)"},
    {0x63036bf8u, NULL, 0, "bit, lu 2 fois, écrit 2 fois ; scripts : ev76_0400, ev76_0500, ev98_1940"},
    {0x6354a8efu, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001u, phase_set_c02a_0.01"},
    {0x66b60907u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : prog_map_t103d51, prog_map_t103d52, prog_map_t103d53 (+1)"},
    {0x68d4d21cu, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9240 (+1)"},
    {0x6bdc4179u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10"},
    {0x6c0abb1fu, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9240, ev26_9260 (+1)"},
    {0x6c75ee4cu, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x7106c5edu, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : CapsuleMenu_00348, MainMenu_0.07.07, c03b_trigger_0.01 (+1)"},
    {0x772d55fcu, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x794b1f0du, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0x796cf99eu, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01"},
    {0x7ec12a4au, NULL, 1, "octet, lu 1 fois, écrit 3 fois ; scripts : ev76_0610"},
    {0x85d22055u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10"},
    {0x976aaa4du, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01"},
    {0x99f5488cu, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x9ae02d5eu, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : c03_trigger_0.01"},
    {0xa938c2d5u, NULL, 1, "octet, lu 1 fois, écrit 3 fois ; scripts : ev76_0400, ev98_1940"},
    {0xaa0a83fdu, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01"},
    {0xab6255f0u, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : ev75_0420, ev75_0430"},
    {0xaf32a1feu, NULL, 0, "bit, lu 2 fois, écrit 2 fois ; scripts : ev76_0100, ev76_0400, ev76_0700"},
    {0xb29365a2u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : phase_set_c02_0.01, phase_set_c02a_0.01, phase_set_c02b_0.01"},
    {0xb3e9494fu, NULL, 1, "octet, lu 3 fois, écrit 1 fois"},
    {0xc44c8da3u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : HackslashMatchingMenu, RuinsSelectMenu_5.00.10"},
    {0xcc00fdccu, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xce469171u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0xd05d1e41u, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0xd068b579u, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9210, ev26_9220, ev26_9240 (+1)"},
    {0xd0cad09du, NULL, 0, "bit, lu 0 fois, écrit 4 fois ; scripts : common_trigger_0.01"},
    {0xd551982cu, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : c05b_trigger_0.01, ev05_9400"},
    {0xe2b828e5u, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u (+1)"},
    {0xe7b6454bu, NULL, 0, "bit, lu 4 fois, écrit 0 fois ; scripts : ev26_9220, ev26_9240, ev26_9260 (+1)"},
    {0xeae46282u, NULL, 1, "octet, lu 2 fois, écrit 2 fois ; scripts : ev75_0460, ev75_0470"},
    {0xf2d510c3u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : ev75_0450, prog_common_0.07.10"},
    {0xf47c9134u, NULL, 0, "bit, lu 1 fois, écrit 3 fois ; scripts : c02_trigger_0.01, phase_set_c98_0.01"},
    {0xfb24cbf6u, NULL, 0, "bit, lu 3 fois, écrit 1 fois ; scripts : WantedMenu_001, ev76_0500"},
    {0x0cc4ec4eu, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : phase_set_c98_0.01"},
    {0x10d06ea0u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u"},
    {0x110d2013u, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : ev75_0230, ev75_0310"},
    {0x13eda145u, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : c03a_trigger_0.01, phase_set_c03a_0.01"},
    {0x1bc743adu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x1caa87b4u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x1e40b827u, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01"},
    {0x1ef9c219u, NULL, 1, "octet, lu 1 fois, écrit 2 fois"},
    {0x21e5213au, NULL, 0, "bit, lu 3 fois, écrit 0 fois"},
    {0x224b9b46u, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : c06_trigger_0.01, ev06_2350"},
    {0x22bef6efu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u"},
    {0x24e3bcbcu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x25bd6200u, NULL, 1, "octet, lu 1 fois, écrit 2 fois"},
    {0x28bdb64bu, NULL, 1, "octet, lu 0 fois, écrit 3 fois ; scripts : c03_trigger_0.01, c04_trigger_0.01"},
    {0x294693fbu, NULL, 1, "octet, lu 3 fois, écrit 0 fois ; scripts : prog_map_t103g00, prog_map_t403g00"},
    {0x329c4b6eu, NULL, 1, "octet, lu 1 fois, écrit 2 fois"},
    {0x37c13c1du, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500"},
    {0x3ea7029au, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0x3ef31061u, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : c01_trigger_0.01"},
    {0x40c60c8bu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500"},
    {0x410231d1u, NULL, 0, "bit, lu 1 fois, écrit 2 fois"},
    {0x4dbb6fd4u, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : MemberMenuMain_00323, phase_set_c03_0.01, phase_set_c03a_0.01"},
    {0x4dfb21e5u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : prog_common_0.07.10, prog_common_00338, prog_common_00348"},
    {0x55640dcfu, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0x58af7ce8u, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : WatchAnalyze_Common_00903, c06_trigger_0.01"},
    {0x5b9afa16u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903"},
    {0x5cab924cu, NULL, 1, "octet, lu 2 fois, écrit 1 fois ; scripts : prog_map_t103g00, prog_map_t403g00"},
    {0x5ede5fb0u, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : MatchingMenu_00904, phase_set_c03a_0.01"},
    {0x60850f27u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : prog_map_t103d41, prog_map_t103d48"},
    {0x6826bcb0u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u"},
    {0x6badb722u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x6cc0733bu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x7dcbd758u, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01"},
    {0x7f2211bcu, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : MainMenu_001, MainMenu_001a, phase_set_c02_0.01"},
    {0x82ce1217u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x84929a1au, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : c01_trigger_0.01, phase_set_c01_0.01"},
    {0x8b785e3cu, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0x9230e44cu, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : c01_trigger_0.01"},
    {0x951e0ee3u, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : c01_trigger_0.01"},
    {0xa0c8fc9du, NULL, 1, "octet, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01, ev75_0220"},
    {0xa0eb81eau, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : c02b_trigger_0.01"},
    {0xa4f31422u, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01"},
    {0xab951ad4u, NULL, 1, "octet, lu 1 fois, écrit 2 fois"},
    {0xbb42cafcu, NULL, 0, "bit, lu 2 fois, écrit 1 fois ; scripts : c06_trigger_0.01, ev06_2350"},
    {0xc0c29015u, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : c04a_trigger_0.01, phase_set_c04a_0.01"},
    {0xc27065e9u, NULL, 0, "bit, lu 1 fois, écrit 2 fois"},
    {0xc5da053du, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0xc6497fc0u, NULL, 0, "bit, lu 1 fois, écrit 2 fois"},
    {0xc8014e00u, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : MissionTopMenu"},
    {0xcdf413ebu, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : prog_common_0.07.10"},
    {0xd9cf5d31u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : ev40_6300, ev40_6400, ev40_6500"},
    {0xda23d924u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a, MainMenu_001u"},
    {0xda29f86du, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : prog_common_0.07.10, prog_common_00338, prog_common_00348"},
    {0xdab31166u, NULL, 1, "octet, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01"},
    {0xeb822abcu, NULL, 0, "bit, lu 2 fois, écrit 1 fois"},
    {0xed09bbccu, NULL, 0, "bit, lu 1 fois, écrit 2 fois ; scripts : ev05_0310, phase_set_c05a_0.01"},
    {0xf5c92281u, NULL, 0, "bit, lu 3 fois, écrit 0 fois ; scripts : MapScroll_001, RuinsSelectMenu_5.00.10, prog_map_t501g00"},
    {0xf874059bu, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : phase_set_c04_0.01"},
    {0xf8bb3c06u, NULL, 1, "octet, lu 1 fois, écrit 2 fois ; scripts : ev51_0100"},
    {0xf9613797u, NULL, 0, "bit, lu 0 fois, écrit 3 fois ; scripts : common_trigger_0.01"},
    {0x00c1584du, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : ev98_0220, prog_map_t001d06"},
    {0x03f07200u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01, ev51_0300"},
    {0x040c2241u, NULL, 0, "bit, lu 2 fois, écrit 0 fois"},
    {0x049b2fa2u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8420, ev41_8430"},
    {0x04fa47f4u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : MovieAppMenu"},
    {0x06c26cb1u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x0904665du, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i23"},
    {0x0961a019u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c11_0.01, prog_common_0.07.10"},
    {0x0c353f6du, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7410, ev22_7430"},
    {0x0c65ba25u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : FriendMenu_001t"},
    {0x0ce98a12u, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101g00, prog_map_t401g00"},
    {0x11113c32u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : c04a_trigger_0.01, ev51_4600"},
    {0x1351bae6u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01, prog_common_0.07.10"},
    {0x15face47u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : DreamLinkItemTopMenu, phase_set_c06_0.01"},
    {0x1600ab7cu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : YSpotMenu_001"},
    {0x18cacf54u, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : WeatherMenu_001a"},
    {0x1bf0ec29u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01"},
    {0x23511fadu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8200, ev22_8300"},
    {0x23710843u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01"},
    {0x28f8a94fu, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c05a_trigger_0.01, c05b_trigger_0.01"},
    {0x293499e5u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x2c4ffbf1u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6300, ev44_6400"},
    {0x2ca7447au, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600"},
    {0x2e595dfcu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x30b958c9u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x32436334u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9320, ev21_9330"},
    {0x32cc8652u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev40_2200, ev40_2400"},
    {0x33f7918du, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : NameMenu_001r"},
    {0x3444f8edu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_9100"},
    {0x3446ca7bu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x34bfbd94u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : TreasureMenu_0.03.50"},
    {0x351c04ffu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0x382c00b8u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev98_1630"},
    {0x3b5a580bu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t103d50, prog_map_t103d51"},
    {0x3fd90de6u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0x4341faedu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x4631101au, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : TradeMatchingMenu_001t"},
    {0x469690e5u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x4706b5c5u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x482c8429u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : BattleMenu_001, BattleMenu_001a"},
    {0x4890d357u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : MainMenu_001u, c01_trigger_0.01"},
    {0x4a120170u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : MatchingMenu_00904"},
    {0x4c284967u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x4cec744eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois"},
    {0x4ff4f23fu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev50_btl0010, ev50_btl0110"},
    {0x54562f3bu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8200, ev22_8400"},
    {0x582f0393u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : ev75_5840, ev75_5850"},
    {0x595e6d6au, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x5e33a973u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x5e801f3bu, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c01_trigger_0.01"},
    {0x62d2b8a6u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : WantedMenu_001"},
    {0x63fdcf39u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0x644a9210u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0480"},
    {0x686ca92eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0x6c3ed679u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c04b_0.01"},
    {0x6e11300au, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x6e676f2bu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev42_4310, ev42_4330"},
    {0x6f281cf3u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a"},
    {0x70a6c058u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0x71c55c27u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x72a2e209u, NULL, 1, "octet, lu 0 fois, écrit 2 fois ; scripts : ev75_3900, ev75_3920"},
    {0x74caa867u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev51_0300"},
    {0x75e319e4u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9300, ev22_9400"},
    {0x7659a559u, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : ev98_1700"},
    {0x77390382u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0x78002d2eu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev51_0400"},
    {0x7b320ffbu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7410, ev22_7420"},
    {0x7b97f16cu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : MainMenu_001, MainMenu_001a"},
    {0x7d24ea33u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : WatchmapMenu_002n, ev20_3100"},
    {0x7d2ec7b5u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i31, prog_map_t402g00"},
    {0x7d7e3337u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0440"},
    {0x7dfc0a9bu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0x7fa66054u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : MusicAppMenu_001"},
    {0x810f0c1bu, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : EcommerceMenu_00341"},
    {0x83769bddu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : c04a_trigger_0.01, ev51_4600"},
    {0x8c251d8eu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c08_0.01"},
    {0x8e8f175cu, NULL, 1, "octet, lu 1 fois, écrit 1 fois"},
    {0x90d6104cu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : HackslashMatchingMenu"},
    {0x917146dcu, NULL, 1, "octet, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01, ev75_0310"},
    {0x953c6ed7u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_7420, ev22_7430"},
    {0x9b0a23f4u, NULL, 0, "bit, lu 2 fois, écrit 0 fois"},
    {0x9bed78c8u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9200, ev22_9300"},
    {0x9c545b6cu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : prog_common_0.07.10"},
    {0x9d927e18u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8410, ev41_8430"},
    {0x9fcb3d0bu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xa092675du, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : MainMenu_001u, phase_set_c01_0.01"},
    {0xa0fb20adu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev98_0070"},
    {0xa5563e73u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : common_trigger_0.01"},
    {0xa5ca6888u, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101g00, prog_map_t401g00"},
    {0xaa225fd8u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xab4a328eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9310, ev21_9330"},
    {0xabcb4ee6u, NULL, 0, "bit, lu 2 fois, écrit 0 fois"},
    {0xad4f9bc1u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xb03dc85fu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xb0ea5597u, NULL, 0, "bit, lu 1 fois, écrit 1 fois"},
    {0xb1560a05u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0xb21dec15u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xb2c3d1d9u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600"},
    {0xb546aa4bu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6200, ev44_6400"},
    {0xb7500c46u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xb9ac327au, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : CombineMenu_00348"},
    {0xbc3346b6u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : phase_set_c03_0.01"},
    {0xbc76e634u, NULL, 0, "bit, lu 0 fois, écrit 2 fois"},
    {0xbe91567au, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev98_0070"},
    {0xbee6406du, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xc0573cd0u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xc2419addu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev44_6200, ev44_6300"},
    {0xc3c194b4u, NULL, 0, "bit, lu 1 fois, écrit 1 fois"},
    {0xc5c4e14fu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev42_3600"},
    {0xc5db8bb5u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xc81df40fu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i51"},
    {0xc9e170fbu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xc9f407b2u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0xcd5f7e81u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_8300, ev22_8400"},
    {0xce97dae2u, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c02b_trigger_0.01"},
    {0xd340810du, NULL, 1, "octet, lu 0 fois, écrit 2 fois ; scripts : ev75_3900, ev75_3920"},
    {0xd4ef7ad3u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : BattleMenu_007.10"},
    {0xd75ea854u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : prog_map_t103i33"},
    {0xd7c5200eu, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev75_0230"},
    {0xda48ab57u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xdb41a85cu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0xdc4d0218u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev21_9310, ev21_9320"},
    {0xdcf1e688u, NULL, 1, "octet, lu 2 fois, écrit 0 fois ; scripts : ev75_0410"},
    {0xdd256f4eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xde21c988u, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t101i29, prog_map_t401i23"},
    {0xe32cca14u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : CreatureDictionaryMenu_001u"},
    {0xe39f2a32u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xe5f2117du, NULL, 0, "bit, lu 2 fois, écrit 0 fois"},
    {0xe678b4cfu, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c06_trigger_0.01"},
    {0xea954e8eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev41_8410, ev41_8420"},
    {0xeaaceabfu, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0440"},
    {0xecea485eu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : ev22_9200, ev22_9400"},
    {0xee5e8ca9u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev51_1200"},
    {0xeec255fbu, NULL, 0, "bit, lu 0 fois, écrit 2 fois ; scripts : c07_trigger_0.01"},
    {0xf2b2de44u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : CapsuleMenu_00348"},
    {0xf3730d78u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0xf3984b98u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : ev75_0480"},
    {0xf5d3fa1fu, NULL, 0, "bit, lu 2 fois, écrit 0 fois ; scripts : prog_map_t001b12, prog_map_t001d06"},
    {0xf9a74330u, NULL, 0, "bit, lu 1 fois, écrit 1 fois ; scripts : YokaiCircleMenu_001s"},
    {0xf9b60461u, NULL, 1, "octet, lu 1 fois, écrit 1 fois ; scripts : ev71_2000"},
    {0x00cc34d7u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x0207d8bdu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x020fd6c1u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x021eedd4u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0420"},
    {0x0242fabeu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x04e8e079u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x056212d8u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x057387c8u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x06c03313u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x075de8e9u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t201d23"},
    {0x07a1f0ceu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x085f2942u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev12_1500"},
    {0x08e45193u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s12"},
    {0x0932c38eu, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x09454d88u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x09757a3du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x09a4b1f4u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : TreasureMenu_0.03.50"},
    {0x0bb99aeau, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x0c175f59u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0x0cbf19dau, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0x0cf17a93u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x0e7e7f84u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x0f89958au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s16"},
    {0x0fcd5e4au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x11ff60d2u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s02"},
    {0x12a2ababu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x13223aceu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01"},
    {0x13340b9au, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10"},
    {0x14a2e263u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev40_3300"},
    {0x14e1e22bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev41_9700"},
    {0x162f5544u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x166a2c94u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x1692a4cbu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s06"},
    {0x18065da1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois"},
    {0x19605fbdu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev42_4310"},
    {0x1b14e780u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x1b1ce9fcu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x1b876c60u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x1c792399u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x1d5e864bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04a_0.01"},
    {0x1d78f1a4u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x1dd878bfu, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x1f91229bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x2094c929u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x235241d1u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x243f85c8u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x2450ee16u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x257a4a3au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x25928421u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02_0.01"},
    {0x260b2b40u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0x260ea0bau, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01"},
    {0x2616504fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x28274588u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x29228502u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x292a8b7eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x2a239215u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x2ae40dfau, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x2cc219ceu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x2cec9de6u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x2db0c9dcu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x2e4f411bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x2e93786fu, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x2ec7160cu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x2fb5f9b8u, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x3031ba3fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x3039b443u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x320b9764u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x3754705au, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x398ff868u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x39cd65c5u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04b_0.01"},
    {0x3a1aee45u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0x3ce6a049u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d43"},
    {0x3d4bdf57u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x3dde318au, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x3e77b620u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x3f0d610eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x412973f6u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0x43e0b1fcu, NULL, 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev51_1200"},
    {0x4463988fu, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x45031239u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev28_3100"},
    {0x451be1f2u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x45f8b732u, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x4712f0b9u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : WatchAnalyze_Common_00903"},
    {0x473e84d5u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x47eadfa9u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02b_trigger_0.01"},
    {0x4904976bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04a_0.01"},
    {0x497da933u, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x4a342dedu, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x4bee4916u, NULL, 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev75_0230"},
    {0x4ce86506u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0x4e0c6aedu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8420"},
    {0x4e88c8feu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x4ef18959u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0410"},
    {0x5338b55eu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x54557147u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x54cf9e1au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05a_trigger_0.01"},
    {0x54fbb2ffu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x5510beb5u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x55130dbdu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0x573fae5cu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : phase_set_c06_0.01"},
    {0x5793f9bfu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x5948718du, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x599448f9u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x5ab1d63eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01"},
    {0x5b9c36feu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x5bbdd171u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x5e25b594u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x5e2d816fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x5eeecb46u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x5ef98ce0u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x6195945du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s07"},
    {0x61b26dbcu, NULL, 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev51_0110"},
    {0x63e6d2bdu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev41_9700"},
    {0x640273deu, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x6404fe11u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x65a59b3du, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x666b1db9u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x66f85044u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s03"},
    {0x67c8528eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01"},
    {0x67eac0d3u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x6ad6b861u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0460"},
    {0x6b673531u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8220"},
    {0x6b7e130fu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x6c13d716u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x6cc8b62du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x6dc0a69du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x6de9325eu, NULL, 1, "octet, lu 1 fois, écrit 0 fois ; scripts : ev75_0450"},
    {0x6f422013u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev20_5300"},
    {0x6f7d22e6u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x7013a2b0u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x7265224eu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x7470ca4eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01"},
    {0x7508e657u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x7545ca28u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x758aaeefu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x768a8e93u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0x76f4eda1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x77c3dc8fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x788ea51cu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s17"},
    {0x7b406491u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01"},
    {0x7cbeaa7cu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x7e148b0bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x7ec3a734u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d41"},
    {0x7f702cf8u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x7fe36105u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s13"},
    {0x8064e85bu, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x80e6fb7bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0x821db63au, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x84db8922u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x85707223u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x862db95au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s09"},
    {0x86cbd145u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x88b01db8u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x88f63168u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s01"},
    {0x8918456au, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42"},
    {0x8927cb2du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x8978d9deu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev20_9000"},
    {0x8aa31f43u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x8daab79fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x8e2e63f1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x8eb770f2u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a"},
    {0x8f954d85u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01"},
    {0x8f9bf571u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s05"},
    {0x8fec09c6u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x90081002u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x90091c2bu, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x901aea27u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x91b5f6a1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0x91ed0029u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s11"},
    {0x91fe905bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0x921a66f3u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x9315a1e6u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10"},
    {0x935e4fa0u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x947e7eabu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x95cc345cu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0420"},
    {0x9680c430u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s15"},
    {0x9681ffa8u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev51_4600"},
    {0x96db972au, NULL, 1, "octet, lu 0 fois, écrit 1 fois"},
    {0x96f73887u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0x97b46d86u, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x97f4804eu, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : ev75_3800"},
    {0x986b01ddu, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0x99c5656du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x99cc64b1u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a"},
    {0x9a75ecddu, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x9a7eab62u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0x9aef6d93u, NULL, 1, "octet, lu 1 fois, écrit 0 fois"},
    {0x9b06877bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x9c266f1du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0x9c6b4362u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0x9ea8a174u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0x9fc6cb55u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0x9ff789d8u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : c03a_trigger_0.01"},
    {0x9ffb255au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0xa01c925du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01"},
    {0xa0415874u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a"},
    {0xa0c4347fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04b_0.01"},
    {0xa33047eau, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xa3a08e99u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xa5c496c1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xa81e30f8u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01"},
    {0xa83ca9ffu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01"},
    {0xa930e5f9u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xaa976d73u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c08_trigger_0.01"},
    {0xab79508au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xae5d21e0u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xae97d0b4u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05a_trigger_0.01"},
    {0xb02bd4b8u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xb0f7edccu, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0xb14cc857u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02a_0.01"},
    {0xb17a8368u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42"},
    {0xb24654e3u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0xb32ac3afu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xb454aa80u, NULL, 0, "bit, lu 0 fois, écrit 1 fois"},
    {0xb46e7c16u, NULL, 1, "octet, lu 1 fois, écrit 0 fois ; scripts : crane_menu"},
    {0xb4de7495u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t501i01"},
    {0xb6c85212u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xb74610a1u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xb83bcee1u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xb9cdbfb0u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0xba359bacu, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : ev75_0210"},
    {0xba5b106bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xbad540b2u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0xbb1edf99u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xbd36d472u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xbe7c5476u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xc0412037u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xc09d1943u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0xc2cab58du, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xc2eb2158u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xc420e3b3u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05_trigger_0.01"},
    {0xc42df339u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xc5e28984u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xc6665deau, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xc72ce42eu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xc7a437ddu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xc7f0dd5au, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0xca31e4e4u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xca9f275cu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xcc19ef0fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xcc45fa6au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c06_trigger_0.01"},
    {0xcd5c20fdu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xce758619u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01"},
    {0xcfb3c384u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : prog_common_0.07.10"},
    {0xd03ed610u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0xd07f1a63u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xd09164e7u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02_0.01"},
    {0xd2b478e9u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c01_0.01"},
    {0xd7053b57u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8410"},
    {0xd874c477u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c04_0.01"},
    {0xd95a1176u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xdbf01019u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xdcf9b8c5u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0xdd3bd2f2u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xde37d56fu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xe002768cu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xe187f4a6u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s14"},
    {0xe3edaf3bu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03b_0.01"},
    {0xe45b36fcu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xe6b2c637u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c01_trigger_0.01"},
    {0xe6ea30bfu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s10"},
    {0xe8151e38u, NULL, 0, "bit, lu 1 fois, écrit 0 fois"},
    {0xe831b88du, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s18"},
    {0xe8fc15ccu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c07_trigger_0.01"},
    {0xe937aa64u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c05b_trigger_0.01"},
    {0xe9b7d16fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xea5722b0u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xeacfc400u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev40_4300"},
    {0xead61d3bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ConfigMenu_001a"},
    {0xeb6c73f4u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xec01b7edu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xec4c9b92u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
    {0xec89641eu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xecaf7455u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xed799bf4u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03b_trigger_0.01"},
    {0xed9113beu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c05b_0.01"},
    {0xee64d86fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c06_0.01"},
    {0xeecfda47u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c03_trigger_0.01"},
    {0xef64a539u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev20_3100"},
    {0xf0dd43dau, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c02_trigger_0.01"},
    {0xf0dd63c2u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xf12a89ccu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s08"},
    {0xf26e648bu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_8210"},
    {0xf27742b5u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xf4c0bcd4u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xf51a86acu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev44_3250"},
    {0xf5709a89u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : t001i62"},
    {0xf5afa837u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : DrillMenu_0.03.42"},
    {0xf642f7deu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0450"},
    {0xf65ea124u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c02b_0.01"},
    {0xf6855b16u, NULL, 1, "octet, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xf76e3e91u, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev42_4330"},
    {0xf7d4eb06u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xf831790fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03_0.01"},
    {0xf89cc5e7u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : prog_map_t100s04"},
    {0xfa89a9ceu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : prog_map_t103d45"},
    {0xfc3a205au, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xfc708c2fu, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : phase_set_c03a_0.01"},
    {0xfd0461e9u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : ev75_0460"},
    {0xfd82471eu, NULL, 0, "bit, lu 1 fois, écrit 0 fois ; scripts : ev40_4500"},
    {0xfda78697u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : common_trigger_0.01"},
    {0xfee39169u, NULL, 0, "bit, lu 0 fois, écrit 1 fois ; scripts : c04_trigger_0.01"},
};
#define YW3_FLAG_TABLE_COUNT ((int)(sizeof yw3_flag_table / sizeof yw3_flag_table[0]))
#endif /* YW3_FLAGS_TABLE */

#endif /* YW3_FLAGS_H */
