/* Fonctions surveillées par cherche_warp. Généré par analyse statique de code.bin :
 * appelants (jusqu'à 2 ou 3 niveaux) des fonctions de carte connues, plus les fonctions qui
 * chargent la ressource 137 (data/res/map/warp_config_0.01b.cfg.bin).
 * CAND(numéro, adresse ARM, origine, appelants directs connus) */
#define YW3_WARP_CANDIDATES(CAND) \
    CAND(0, 0x0028019cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(1, 0x00280244u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(2, 0x00280524u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(3, 0x00358d10u, "charge la ressource 137 (warp_config)", 1) \
    CAND(4, 0x0036cbc4u, "dechargement de carte (YW3_MAP_UNLOAD), niveau 1", 0) \
    CAND(5, 0x0036cd38u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(6, 0x0036d8a0u, "dechargement de carte (YW3_MAP_UNLOAD), niveau 0", 1) \
    CAND(7, 0x003722d0u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(8, 0x00374728u, "recherche d'emplacement de carte (0x007ea430), niveau 2", 1) \
    CAND(9, 0x00376ec0u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(10, 0x00377ee4u, "recherche d'emplacement de carte (0x007ea430), niveau 1", 2) \
    CAND(11, 0x0037b668u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(12, 0x0037cc6cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(13, 0x00393660u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(14, 0x00394668u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(15, 0x00395b70u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(16, 0x00396808u, "recherche d'emplacement de carte (0x007ea430), niveau 2", 1) \
    CAND(17, 0x0039818cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(18, 0x003aa48cu, "recherche d'emplacement de carte (0x007ea430), niveau 1", 0) \
    CAND(19, 0x003abb18u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(20, 0x003ac710u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(21, 0x003b0800u, "recherche d'emplacement de carte (0x007ea430), niveau 2", 0) \
    CAND(22, 0x003b649cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(23, 0x003b6a14u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(24, 0x003ef134u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 32) \
    CAND(25, 0x003f051cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 28) \
    CAND(26, 0x003f0674u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 2) \
    CAND(27, 0x003f1198u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 8) \
    CAND(28, 0x003f1718u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 1) \
    CAND(29, 0x003f21bcu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 3) \
    CAND(30, 0x003f3710u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 17) \
    CAND(31, 0x003f3878u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 1) \
    CAND(32, 0x003f4b2cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 2) \
    CAND(33, 0x003f5224u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(34, 0x003f56fcu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 2) \
    CAND(35, 0x003f6728u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(36, 0x003fa34cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 5) \
    CAND(37, 0x00400bb8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 3) \
    CAND(38, 0x00400c18u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 0) \
    CAND(39, 0x00406b7cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(40, 0x0040a000u, "recherche d'emplacement de carte (0x007ea430), niveau 1", 3) \
    CAND(41, 0x0040a154u, "appelee avec 137 par f_006f589c", 93) \
    CAND(42, 0x0040a52cu, "recherche d'emplacement de carte (0x007ea430), niveau 2", 3) \
    CAND(43, 0x0040afc8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(44, 0x0040b1dcu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(45, 0x0040f170u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 6) \
    CAND(46, 0x00413a14u, "recherche d'emplacement de carte (0x007ea430), niveau 1", 5) \
    CAND(47, 0x00432aecu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(48, 0x00433550u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 1) \
    CAND(49, 0x00433f08u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(50, 0x00434bb4u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(51, 0x004350fcu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(52, 0x00435290u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(53, 0x00435344u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(54, 0x00437f0cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 3) \
    CAND(55, 0x00437f10u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(56, 0x0043b8c4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(57, 0x0043bf88u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 5) \
    CAND(58, 0x0043fa1cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(59, 0x00440064u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(60, 0x00440078u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(61, 0x0046f978u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(62, 0x00471fc0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(63, 0x004743a4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(64, 0x00485ed8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(65, 0x00486784u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(66, 0x00488960u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(67, 0x0048b3e0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(68, 0x0048f1a0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(69, 0x004c8678u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(70, 0x004c96d4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(71, 0x004ce568u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(72, 0x004d80e8u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(73, 0x004d99b8u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 2) \
    CAND(74, 0x004e85f0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(75, 0x004e87e0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(76, 0x00512ea4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(77, 0x0052bc98u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 0) \
    CAND(78, 0x005330bcu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 2) \
    CAND(79, 0x00535014u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(80, 0x00543eb0u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(81, 0x0054f10cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 1) \
    CAND(82, 0x0055fafcu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(83, 0x00561194u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(84, 0x00561db8u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(85, 0x005628a4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(86, 0x00563724u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(87, 0x00566da0u, "recherche d'emplacement de carte (0x007ea430), niveau 2", 0) \
    CAND(88, 0x00575f84u, "recherche d'emplacement de carte (0x007ea430), niveau 2", 0) \
    CAND(89, 0x00577e58u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(90, 0x0057807cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(91, 0x005a6a68u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(92, 0x005a89c8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(93, 0x005a8b24u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(94, 0x005ab2e4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(95, 0x005accacu, "recherche d'emplacement de carte (0x007ea430), niveau 1", 0) \
    CAND(96, 0x005cb09cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(97, 0x005ccd54u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 1", 0) \
    CAND(98, 0x005e1c08u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(99, 0x005e2470u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(100, 0x005e45d4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(101, 0x006265b4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(102, 0x0063f420u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(103, 0x0064b5b8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(104, 0x00653d98u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(105, 0x0065e854u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(106, 0x006e47a8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 3) \
    CAND(107, 0x006ed13cu, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(108, 0x006ef3e8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(109, 0x006efb04u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(110, 0x006f0074u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(111, 0x006f0f10u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(112, 0x006f1facu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(113, 0x006f4010u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(114, 0x006f4738u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(115, 0x006f589cu, "charge la ressource 137 (warp_config)", 0) \
    CAND(116, 0x006f8d70u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(117, 0x006f90e0u, "recherche d'emplacement de carte (0x007ea430), niveau 1", 0) \
    CAND(118, 0x006fa050u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(119, 0x006fb2d4u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(120, 0x006fbd1cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(121, 0x006fbf0cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(122, 0x006fc7f8u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(123, 0x006fec5cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(124, 0x00701620u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(125, 0x007017b0u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(126, 0x0070205cu, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(127, 0x00702d30u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(128, 0x00703244u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 0) \
    CAND(129, 0x00704f14u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 9) \
    CAND(130, 0x0070a2d0u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 1", 0) \
    CAND(131, 0x00724198u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 2) \
    CAND(132, 0x00766458u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 2", 1) \
    CAND(133, 0x007aaf40u, "recherche de config de carte (YW3_MAP_CONFIG_FIND), niveau 0", 14) \
    CAND(134, 0x007ea300u, "ressource de la carte en cours (YW3_MAP_CURRENT_RES), niveau 0", 42) \
    CAND(135, 0x007ea430u, "recherche d'emplacement de carte (0x007ea430), niveau 0", 11) \

#define YW3_WARP_CANDIDATE_COUNT 136
