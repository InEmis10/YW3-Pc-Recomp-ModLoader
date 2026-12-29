// Généré par data/scripts/gen_maps.py depuis la ROM du jeu : ne pas modifier à la main.
//
// Cartes du jeu : valeur = CRC32 de l'identifiant (ce que renvoient api->map_id() et
// api->event_value() sur YW3_EVENT_MAP_CHANGED, et ce qu'attend api->map_name()).
//   if (api->map_id() == YW3_MAP_FR_LES_HAUTS_DE_GRANVAL) ...
//   api->map_name(YW3_MAP_T101G00)  ->  "t101g00"
// Noms affichés : FR (français). Seules les langues présentes dans la ROM lue sont là.
// Plusieurs cartes ont le même nom affiché (étages, intérieurs) : leur macro finit alors par
// l'identifiant, ex. YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_101_T103I60.
#ifndef YW3_MAPS_H
#define YW3_MAPS_H

// ==============================================================================================
// Par identifiant : 909 cartes (dossiers data/map/ de la ROM)
// ==============================================================================================
#define YW3_MAP_E100G002   0xc36d2d22u
#define YW3_MAP_E101G005   0x60699131u
#define YW3_MAP_E200G001   0x6b8c6605u
#define YW3_MAP_E200G002   0xf28537bfu
#define YW3_MAP_E200G003   0x85820729u
#define YW3_MAP_E200G004   0x1be6928au
#define YW3_MAP_E205G001   0xa36ce975u
#define YW3_MAP_E260G009   0xb30e0d2au
#define YW3_MAP_E260G010   0xd3c984cfu
#define YW3_MAP_E300G001   0xcdfb6db1u
#define YW3_MAP_E300G002   0x54f23c0bu
#define YW3_MAP_E300G003   0x23f50c9du
#define YW3_MAP_E300G004   0xbd91993eu
#define YW3_MAP_E300G005   0xca96a9a8u
#define YW3_MAP_E300G006   0x539ff812u
#define YW3_MAP_E300G011   0xd4e05cf0u
#define YW3_MAP_E300G012   0x4de90d4au
#define YW3_MAP_E300G013   0x3aee3ddcu
#define YW3_MAP_E300G014   0xa48aa87fu
#define YW3_MAP_E300G920   0x871b042au
#define YW3_MAP_E301G011   0xe9807540u
#define YW3_MAP_E301G012   0x708924fau
#define YW3_MAP_E301G013   0x078e146cu
#define YW3_MAP_E301G021   0xc2ad2683u
#define YW3_MAP_E301G022   0x5ba47739u
#define YW3_MAP_E301G023   0x2ca347afu
#define YW3_MAP_E301G030   0xacb12754u
#define YW3_MAP_E301G150   0xfb29eae5u
#define YW3_MAP_E301G180   0x4e8794a8u
#define YW3_MAP_E301G280   0x4cc12af1u
#define YW3_MAP_E301G310   0x9cc1fb8fu
#define YW3_MAP_E301G990   0x598ff451u
#define YW3_MAP_E302G060   0x9666a9c1u
#define YW3_MAP_E302G720   0xf7457a40u
#define YW3_MAP_E302G950   0xb29ac18du
#define YW3_MAP_E303G230   0xd5f5a05au
#define YW3_MAP_E303G250   0x83af07dcu
#define YW3_MAP_E303G430   0xd178dce8u
#define YW3_MAP_E303G630   0xd2fc0886u
#define YW3_MAP_E303G860   0xa515d1c9u
#define YW3_MAP_E304G200   0x4cf82f89u
#define YW3_MAP_E304G510   0x50ac084du
#define YW3_MAP_E305G480   0xbdccf083u
#define YW3_MAP_E305G482   0x53c291afu
#define YW3_MAP_E305G910   0x64d6d899u
#define YW3_MAP_E305G950   0x00ba1d9du
#define YW3_MAP_E306G020   0x078aca05u
#define YW3_MAP_E306G050   0x48cb5cc2u
#define YW3_MAP_E306G300   0x37fa16deu
#define YW3_MAP_E306G610   0x282ae574u
#define YW3_MAP_E307G660   0x5a0b5a03u
#define YW3_MAP_E309G170   0xf96fc3a6u
#define YW3_MAP_E309G780   0x7a7aa3dbu
#define YW3_MAP_E310G150   0x0d1510f0u
#define YW3_MAP_E310G650   0x085a0675u
#define YW3_MAP_E310G660   0x237755b6u
#define YW3_MAP_E310G670   0x3a6c64f7u
#define YW3_MAP_E310G710   0x6df4a946u
#define YW3_MAP_E311G500   0x4a0b65d9u
#define YW3_MAP_E312G080   0xc3b957eau // Ruines mystérieuses
#define YW3_MAP_E360G001   0x1ba28eacu
#define YW3_MAP_E360G002   0x82abdf16u
#define YW3_MAP_E360G003   0xf5acef80u
#define YW3_MAP_E360G004   0x6bc87a23u
#define YW3_MAP_E360G005   0x1ccf4ab5u
#define YW3_MAP_E360G006   0x85c61b0fu
#define YW3_MAP_E360G007   0xf2c12b99u
#define YW3_MAP_E360G008   0x627e3608u
#define YW3_MAP_E360G011   0x02b9bfedu
#define YW3_MAP_E360G012   0x9bb0ee57u
#define YW3_MAP_E360G013   0xecb7dec1u
#define YW3_MAP_E360G014   0x72d34b62u
#define YW3_MAP_E360G017   0xebda1ad8u
#define YW3_MAP_E360G018   0x7b650749u
#define YW3_MAP_E360G019   0x0c6237dfu
#define YW3_MAP_E360G360   0x38b9a7e5u
#define YW3_MAP_E370G010   0xbee25cdeu
#define YW3_MAP_E370G310   0xbca4e287u
#define YW3_MAP_T001B01    0xad4c222eu
#define YW3_MAP_T001B02    0x34457394u
#define YW3_MAP_T001B03    0x43424302u
#define YW3_MAP_T001B11    0xb457136fu
#define YW3_MAP_T001B12    0x2d5e42d5u
#define YW3_MAP_T001B13    0x5a597243u
#define YW3_MAP_T001B15    0xb33ad776u
#define YW3_MAP_T001B21    0x9f7a40acu
#define YW3_MAP_T001B23    0x71742180u
#define YW3_MAP_T001B31    0x866171edu
#define YW3_MAP_T001B32    0x1f682057u
#define YW3_MAP_T001B33    0x686f10c1u
#define YW3_MAP_T001B35    0x810cb5f4u
#define YW3_MAP_T001B37    0x6f02d4d8u
#define YW3_MAP_T001B39    0x88baf9dfu
#define YW3_MAP_T001B41    0xc920e72au
#define YW3_MAP_T001B43    0x272e8606u
#define YW3_MAP_T001B51    0xd03bd66bu
#define YW3_MAP_T001B53    0x3e35b747u
#define YW3_MAP_T001B55    0xd7561272u
#define YW3_MAP_T001B57    0x3958735eu
#define YW3_MAP_T001B59    0xdee05e59u
#define YW3_MAP_T001B61    0xfb1685a8u
#define YW3_MAP_T001B71    0xe20db4e9u
#define YW3_MAP_T001B73    0x0c03d5c5u
#define YW3_MAP_T001B75    0xe56070f0u
#define YW3_MAP_T001B76    0x7c69214au
#define YW3_MAP_T001B77    0x0b6e11dcu
#define YW3_MAP_T001B78    0x9bd10c4du
#define YW3_MAP_T001B79    0xecd63cdbu
#define YW3_MAP_T001B80    0x129298b0u
#define YW3_MAP_T001B81    0x6595a826u
#define YW3_MAP_T001D01    0xa9c15e9cu
#define YW3_MAP_T001D02    0x30c80f26u
#define YW3_MAP_T001D03    0x47cf3fb0u
#define YW3_MAP_T001D05    0xaeac9a85u
#define YW3_MAP_T001D06    0x37a5cb3fu
#define YW3_MAP_T001D07    0x40a2fba9u
#define YW3_MAP_T001D08    0xd01de638u
#define YW3_MAP_T001D09    0xa71ad6aeu
#define YW3_MAP_T001D21    0x9bf73c1eu // Siège de Yopple - jardin
#define YW3_MAP_T001D23    0x75f95d32u // Siège de Yopple - accueil
#define YW3_MAP_T001D25    0x9c9af807u // Siège de Yopple - bureau du PDG
#define YW3_MAP_T001D27    0x7294992bu // Siège de Yopple - galerie Yo-kai Watch
#define YW3_MAP_T001D29    0x952cb42cu // Siège de Yopple - salle de réunion
#define YW3_MAP_T001D31    0x82ec0d5fu // Siège de Yopple - labo
#define YW3_MAP_T001D33    0x6ce26c73u // Siège de Yopple - chaîne d'assemblage
#define YW3_MAP_T001D35    0x8581c946u // Siège de Yopple - arène
#define YW3_MAP_T001D37    0x6b8fa86au // Siège de Yopple - cafétéria
#define YW3_MAP_T001D39    0x8c37856du // Siège de Yopple - aquarium
#define YW3_MAP_T001D41    0xcdad9b98u // Pavillon de l'ambroisie - entrée
#define YW3_MAP_T001D42    0x54a4ca22u // Yo-kai World - Antichambre
#define YW3_MAP_T001D43    0x23a3fab4u
#define YW3_MAP_T001D44    0xbdc76f17u
#define YW3_MAP_T001D45    0xcac05f81u
#define YW3_MAP_T001D46    0x53c90e3bu // Pavillon de l'ambroisie
#define YW3_MAP_T001D49    0xc37613aau // Navire aux trésors 7 dieux de la fortune
#define YW3_MAP_T001D51    0xd4b6aad9u // Tour Morleone - accueil
#define YW3_MAP_T001D53    0x3ab8cbf5u // Tour Morleone - ascenseur
#define YW3_MAP_T001D55    0xd3db6ec0u // Étage dangereux
#define YW3_MAP_T001D57    0x3dd50fecu // Étage onirique - lune
#define YW3_MAP_T001D59    0xda6d22ebu // Étage onirique - feu
#define YW3_MAP_T001D61    0xff9bf91au // Étage onirique - eau
#define YW3_MAP_T001D63    0x11959836u // Étage onirique - bois
#define YW3_MAP_T001D64    0x8ff10d95u // Étage onirique - bois
#define YW3_MAP_T001D65    0xf8f63d03u // Étage onirique - or
#define YW3_MAP_T001D66    0x61ff6cb9u // Étage onirique - or
#define YW3_MAP_T001D67    0x16f85c2fu // Étage onirique - terre
#define YW3_MAP_T001D69    0xf1407128u // Étage onirique - soleil
#define YW3_MAP_T001D71    0xe680c85bu // Bureau de Don Morleone
#define YW3_MAP_T001D73    0x088ea977u // Intérieur de l'OVNI
#define YW3_MAP_T001G00    0xdc80d053u // New Yorkai
#define YW3_MAP_T001I51    0xdc6e398au // Club Koma
#define YW3_MAP_T001I53    0x326058a6u // Villa Enma
#define YW3_MAP_T001I55    0xdb03fd93u // Yopple Store
#define YW3_MAP_T001I57    0x350d9cbfu // Sushi du Phénix
#define YW3_MAP_T001I59    0xd2b5b1b8u // Tempura de la sérénité
#define YW3_MAP_T001I60    0x80445adfu // Maison Blasters - 1er ss
#define YW3_MAP_T001I61    0xf7436a49u // Maison Blasters
#define YW3_MAP_T001I71    0xee585b08u // Sanctuaire Sukiyaki
#define YW3_MAP_T001S00    0xc7afdbffu
#define YW3_MAP_T001S01    0xb0a8eb69u
#define YW3_MAP_T001S02    0x29a1bad3u
#define YW3_MAP_T001S03    0x5ea68a45u
#define YW3_MAP_T001T01    0xb5e7fdecu
#define YW3_MAP_T001T03    0x5be99cc0u
#define YW3_MAP_T001T04    0xc58d0963u
#define YW3_MAP_T001W011   0x386009f7u
#define YW3_MAP_T001W021   0x134d5a34u
#define YW3_MAP_T002B01    0xbff98dc0u
#define YW3_MAP_T002S00    0xd51a7411u
#define YW3_MAP_T002S01    0xa21d4487u
#define YW3_MAP_T002T03    0x495c332eu
#define YW3_MAP_T002T04    0xd738a68du
#define YW3_MAP_T100B01    0xdeac96eeu
#define YW3_MAP_T100B02    0x47a5c754u
#define YW3_MAP_T100B03    0x30a2f7c2u
#define YW3_MAP_T100B04    0xaec66261u
#define YW3_MAP_T100B05    0xd9c152f7u
#define YW3_MAP_T100B06    0x40c8034du
#define YW3_MAP_T100B07    0x37cf33dbu
#define YW3_MAP_T100B21    0xec9af46cu
#define YW3_MAP_T100B22    0x7593a5d6u
#define YW3_MAP_T100B23    0x02949540u
#define YW3_MAP_T100B24    0x9cf000e3u
#define YW3_MAP_T100B27    0x05f95159u
#define YW3_MAP_T100B29    0xe2417c5eu
#define YW3_MAP_T100B41    0xbac053eau
#define YW3_MAP_T100B51    0xa3db62abu
#define YW3_MAP_T100B52    0x3ad23311u
#define YW3_MAP_T100B53    0x4dd50387u
#define YW3_MAP_T100B55    0xa4b6a6b2u
#define YW3_MAP_T100B57    0x4ab8c79eu
#define YW3_MAP_T100B59    0xad00ea99u
#define YW3_MAP_T100B61    0x88f63168u
#define YW3_MAP_T100B62    0x11ff60d2u
#define YW3_MAP_T100B63    0x66f85044u
#define YW3_MAP_T100B64    0xf89cc5e7u
#define YW3_MAP_T100B65    0x8f9bf571u
#define YW3_MAP_T100B66    0x1692a4cbu
#define YW3_MAP_T100B67    0x6195945du
#define YW3_MAP_T100B68    0xf12a89ccu
#define YW3_MAP_T100B69    0x862db95au
#define YW3_MAP_T100B70    0xe6ea30bfu
#define YW3_MAP_T100B71    0x91ed0029u
#define YW3_MAP_T100B72    0x08e45193u
#define YW3_MAP_T100B73    0x7fe36105u
#define YW3_MAP_T100B74    0xe187f4a6u
#define YW3_MAP_T100B75    0x9680c430u
#define YW3_MAP_T100B76    0x0f89958au
#define YW3_MAP_T100B77    0x788ea51cu
#define YW3_MAP_T100B78    0xe831b88du
#define YW3_MAP_T100B79    0x9f36881bu
#define YW3_MAP_T100B80    0x61722c70u
#define YW3_MAP_T100B81    0x16751ce6u
#define YW3_MAP_T100B82    0x8f7c4d5cu
#define YW3_MAP_T100D00    0xad26dacau
#define YW3_MAP_T100D01    0xda21ea5cu // Égouts de Granval - allée de la souris
#define YW3_MAP_T100D02    0x4328bbe6u // Égouts de Granval - lieu secret
#define YW3_MAP_T100D03    0x342f8b70u // Égouts de Granval - place du chat
#define YW3_MAP_T100D04    0xaa4b1ed3u // Égouts de Granval - ville des néons
#define YW3_MAP_T100D05    0xdd4c2e45u // Égouts de Granval - rue principale
#define YW3_MAP_T100D06    0x44457fffu // Égouts de Granval - chemin de l'école
#define YW3_MAP_T100D07    0x33424f69u // Égouts de Granval - fresque des esprits
#define YW3_MAP_T100D08    0xa3fd52f8u // Égouts de Granval - sentier vivifiant
#define YW3_MAP_T100D09    0xd4fa626eu // Égouts Granv. - raccordement Corniche
#define YW3_MAP_T100D10    0xb43deb8bu // Égouts Granval - taverne d'Entraînette
#define YW3_MAP_T100D11    0xc33adb1du // Égouts d'Électropol. - point de rencontre
#define YW3_MAP_T100D12    0x5a338aa7u // Égouts de Granval - fresque des Yo-kai
#define YW3_MAP_T100D13    0x2d34ba31u // Égouts de Granval - ouest du centre-ville
#define YW3_MAP_T100G00    0xaf606493u
#define YW3_MAP_T100I01    0xd2f9790fu
#define YW3_MAP_T100I02    0x4bf028b5u
#define YW3_MAP_T100I03    0x3cf71823u
#define YW3_MAP_T100I04    0xa2938d80u
#define YW3_MAP_T100I05    0xd594bd16u
#define YW3_MAP_T100I06    0x4c9decacu
#define YW3_MAP_T100I07    0x3b9adc3au
#define YW3_MAP_T100I08    0xab25c1abu
#define YW3_MAP_T100I09    0xdc22f13du
#define YW3_MAP_T100I10    0xbce578d8u
#define YW3_MAP_T100I11    0xcbe2484eu
#define YW3_MAP_T100I12    0x52eb19f4u
#define YW3_MAP_T100I13    0x25ec2962u
#define YW3_MAP_T100I14    0xbb88bcc1u
#define YW3_MAP_T100I15    0xcc8f8c57u
#define YW3_MAP_T100I16    0x5586ddedu
#define YW3_MAP_T100I17    0x2281ed7bu
#define YW3_MAP_T100I21    0xe0cf1b8du // Miroir de vérité
#define YW3_MAP_T100I23    0x0ec17aa1u // ???
#define YW3_MAP_T100I25    0xe7a2df94u // ???
#define YW3_MAP_T100S00    0xb44f6f3fu
#define YW3_MAP_T100S01    0xc3485fa9u // Gare centrale de Granval
#define YW3_MAP_T100S02    0x5a410e13u // R. brindille - Électrop.
#define YW3_MAP_T100S03    0x2d463e85u // Collines de l'alouette
#define YW3_MAP_T100S04    0xb322ab26u // Pic fleuri
#define YW3_MAP_T100S05    0xc4259bb0u // Gare des Fabriques
#define YW3_MAP_T100S06    0x5d2cca0au // Doux-carré
#define YW3_MAP_T100S07    0x2a2bfa9cu // Place de la Fortune
#define YW3_MAP_T100S08    0xba94e70du // Pont Azur
#define YW3_MAP_T100S09    0xcd93d79bu // Pré aux songes
#define YW3_MAP_T100S10    0xad545e7eu // Poincrête
#define YW3_MAP_T100S11    0xda536ee8u // La Crique
#define YW3_MAP_T100S12    0x435a3f52u // San Fantastico
#define YW3_MAP_T100S13    0x345d0fc4u // Verteplaines
#define YW3_MAP_T100S14    0xaa399a67u // Parc du temple
#define YW3_MAP_T100S15    0xdd3eaaf1u // Chutes indigo
#define YW3_MAP_T100S16    0x4437fb4bu // Ourcival
#define YW3_MAP_T100S17    0x3330cbddu // Gare du Printemps
#define YW3_MAP_T100S18    0xa38fd64cu // Gare du Soleil
#define YW3_MAP_T100S19    0xd488e6dau // Doux refuge
#define YW3_MAP_T100S20    0x86790dbdu // Val glouton
#define YW3_MAP_T100S21    0xf17e3d2bu // Mont cerise
#define YW3_MAP_T100S22    0x68776c91u // Vallée du mystère
#define YW3_MAP_T100T00    0xb10079bau
#define YW3_MAP_T100T01    0xc607492cu
#define YW3_MAP_T100T02    0x5f0e1896u
#define YW3_MAP_T100T03    0x28092800u
#define YW3_MAP_T100T04    0xb66dbda3u
#define YW3_MAP_T100T05    0xc16a8d35u
#define YW3_MAP_T100T06    0x5863dc8fu
#define YW3_MAP_T100T07    0x2f64ec19u
#define YW3_MAP_T100W011   0xa3772bf3u
#define YW3_MAP_T100W012   0x3a7e7a49u
#define YW3_MAP_T100W021   0x885a7830u
#define YW3_MAP_T100W031   0x91414971u
#define YW3_MAP_T100W041   0xde00dfb6u
#define YW3_MAP_T100W051   0xc71beef7u
#define YW3_MAP_T100W061   0xec36bd34u
#define YW3_MAP_T100W071   0xf52d8c75u
#define YW3_MAP_T100W081   0x72b590bau
#define YW3_MAP_T100W091   0x6baea1fbu
#define YW3_MAP_T100W101   0xbbae7085u
#define YW3_MAP_T100W111   0xa2b541c4u
#define YW3_MAP_T100W121   0x89981207u
#define YW3_MAP_T100W131   0x90832346u
#define YW3_MAP_T100W141   0xdfc2b581u
#define YW3_MAP_T100W151   0xc6d984c0u
#define YW3_MAP_T100W161   0xedf4d703u
#define YW3_MAP_T100W171   0xf4efe642u
#define YW3_MAP_T100W181   0x7377fa8du
#define YW3_MAP_T100W191   0x6a6ccbccu
#define YW3_MAP_T100W201   0xb9e8cedcu
#define YW3_MAP_T100W211   0xa0f3ff9du
#define YW3_MAP_T101B01    0x6610f18bu
#define YW3_MAP_T101B02    0xff19a031u
#define YW3_MAP_T101B03    0x881e90a7u
#define YW3_MAP_T101B21    0x54269309u
#define YW3_MAP_T101B23    0xba28f225u
#define YW3_MAP_T101B25    0x534b5710u
#define YW3_MAP_T101B27    0xbd45363cu
#define YW3_MAP_T101B28    0x2dfa2badu
#define YW3_MAP_T101B31    0x4d3da248u
#define YW3_MAP_T101B32    0xd434f3f2u
#define YW3_MAP_T101D01    0x629d8d39u // Ruelle obscure
#define YW3_MAP_T101D02    0xfb94dc83u // Canal isolé
#define YW3_MAP_T101D03    0x8c93ec15u // Passage des Matous
#define YW3_MAP_T101D05    0x65f04920u // Allée sinistre
#define YW3_MAP_T101G00    0x17dc03f6u // Les Hauts de Granval
#define YW3_MAP_T101I01    0x6a451e6au // Maison des Adams - rdc
#define YW3_MAP_T101I02    0xf34c4fd0u // Maison des Adams - 1er
#define YW3_MAP_T101I03    0x844b7f46u // Maison des Forester - rdc
#define YW3_MAP_T101I04    0x1a2feae5u // Maison des Forester - 1er
#define YW3_MAP_T101I10    0x04591fbdu // Maison de Ronan
#define YW3_MAP_T101I21    0x58737ce8u // Boulangerie La Malice
#define YW3_MAP_T101I23    0xb67d1dc4u // Tout pour tous des Hauts
#define YW3_MAP_T101I25    0x5f1eb8f1u // Centre associatif de Granval
#define YW3_MAP_T101I27    0xb110d9ddu // Banque Cent pourceaux
#define YW3_MAP_T101I29    0x56a8f4dau // Bureau de poste d'Agnel
#define YW3_MAP_T101I31    0x41684da9u // Troc safari
#define YW3_MAP_T101I35    0x460589b0u // Mémoires en bazar
#define YW3_MAP_T101I51    0x1732ea2fu // École élém. Granval - rdc sud
#define YW3_MAP_T101I52    0x8e3bbb95u // École élém. Granval - rdc nord
#define YW3_MAP_T101I53    0xf93c8b03u // École élém. Granval - 1er
#define YW3_MAP_T101I55    0x105f2e36u // École élém. Granval - 2e
#define YW3_MAP_T101I58    0x6eee528bu // Toit de l'école élémentaire
#define YW3_MAP_T101I59    0x19e9621du // Gymnase de l'école élémentaire
#define YW3_MAP_T102B01    0x74a55e65u
#define YW3_MAP_T102B02    0xedac0fdfu
#define YW3_MAP_T102B03    0x9aab3f49u
#define YW3_MAP_T102B11    0x6dbe6f24u
#define YW3_MAP_T102B21    0x46933ce7u
#define YW3_MAP_T102B23    0xa89d5dcbu
#define YW3_MAP_T102D01    0x702822d7u // Sentier de rando - mont Sylv.
#define YW3_MAP_T102D02    0xe921736du // Sommet du mont Sylvestre
#define YW3_MAP_T102D03    0x9e2643fbu // Méga toboggan
#define YW3_MAP_T102D31    0x5b057114u // Tunnel abandonné - ouest
#define YW3_MAP_T102D32    0xc20c20aeu // Tunnel abandonné - est
#define YW3_MAP_T102G00    0x0569ac18u // Mont Sylvestre
#define YW3_MAP_T102I01    0x78f0b184u // Maison abandonnée
#define YW3_MAP_T102I02    0xe1f9e03eu // Maison abandonnée
#define YW3_MAP_T102I21    0x4ac6d306u // Sanctuaire derrière la cascade
#define YW3_MAP_T102W011   0xd9b77893u
#define YW3_MAP_T103B01    0xcc193900u
#define YW3_MAP_T103B03    0x2217582cu
#define YW3_MAP_T103B05    0xcb74fd19u
#define YW3_MAP_T103B07    0x257a9c35u
#define YW3_MAP_T103B09    0xc2c2b132u
#define YW3_MAP_T103B21    0xfe2f5b82u
#define YW3_MAP_T103B23    0x10213aaeu
#define YW3_MAP_T103B31    0xe7346ac3u
#define YW3_MAP_T103B33    0x093a0befu
#define YW3_MAP_T103B35    0xe059aedau
#define YW3_MAP_T103B37    0x0e57cff6u
#define YW3_MAP_T103B39    0xe9efe2f1u
#define YW3_MAP_T103D01    0xc89445b2u // Terrain vague
#define YW3_MAP_T103D03    0x269a249eu // Petite rue cachée
#define YW3_MAP_T103D11    0xd18f74f3u // Chemin secret
#define YW3_MAP_T103D31    0xe3b91671u // Vieux manoir - demeure
#define YW3_MAP_T103D33    0x0db7775du // Vieux manoir - dépendance
#define YW3_MAP_T103D35    0xe4d4d268u // Vieux manoir - grenier demeure
#define YW3_MAP_T103D36    0x7ddd83d2u // Vieux manoir - grenier dépendance
#define YW3_MAP_T103D41    0xacf880b6u
#define YW3_MAP_T103D42    0x35f1d10cu
#define YW3_MAP_T103D43    0x42f6e19au
#define YW3_MAP_T103D44    0xdc927439u
#define YW3_MAP_T103D45    0xab9544afu
#define YW3_MAP_T103D46    0x329c1515u
#define YW3_MAP_T103D47    0x459b2583u
#define YW3_MAP_T103D48    0xd5243812u
#define YW3_MAP_T103D49    0xa2230884u
#define YW3_MAP_T103D50    0xc2e48161u
#define YW3_MAP_T103D51    0xb5e3b1f7u
#define YW3_MAP_T103D52    0x2ceae04du
#define YW3_MAP_T103D53    0x5bedd0dbu
#define YW3_MAP_T103D54    0xc5894578u
#define YW3_MAP_T103D55    0xb28e75eeu
#define YW3_MAP_T103D56    0x2b872454u
#define YW3_MAP_T103G00    0xbdd5cb7du // Coteau fleuri
#define YW3_MAP_T103I01    0xc04cd6e1u // Maison des Blaise - rdc
#define YW3_MAP_T103I02    0x5945875bu // Maison des Blaise - 1er
#define YW3_MAP_T103I03    0x2e42b7cdu // Maison des Blaise - 2e
#define YW3_MAP_T103I10    0xae50d736u // Maison de Vérane
#define YW3_MAP_T103I21    0xf27ab463u // Au Phil du temps
#define YW3_MAP_T103I23    0x1c74d54fu // La bonbonnière
#define YW3_MAP_T103I25    0xf517707au // Tout pour tous du Coteau
#define YW3_MAP_T103I27    0x1b191156u
#define YW3_MAP_T103I28    0x8ba60cc7u
#define YW3_MAP_T103I31    0xeb618522u // Temple de la Voie
#define YW3_MAP_T103I33    0x056fe40eu // Tunnel de la Butte aux prières
#define YW3_MAP_T103I35    0xec0c413bu // Chlorophyto
#define YW3_MAP_T103I37    0x02022017u // Sources ch. de Granval - accueil
#define YW3_MAP_T103I38    0x92bd3d86u // Sources ch. Granval - Hommes
#define YW3_MAP_T103I39    0xe5ba0d10u // Sources ch. Granval - Femmes
#define YW3_MAP_T103I51    0xbd3b22a4u // Maison M. Loiseau - pièce princ.
#define YW3_MAP_T103I53    0x53354388u // Maison M. Loiseau - pièce secr.
#define YW3_MAP_T103I60    0xe11141f1u // Auberge des voyageurs - 101
#define YW3_MAP_T103I61    0x96167167u // Auberge des voyageurs - 102
#define YW3_MAP_T103I62    0x0f1f20ddu // Auberge des voyageurs - 103
#define YW3_MAP_T103I63    0x7818104bu // Auberge des voyageurs - 104
#define YW3_MAP_T103I64    0xe67c85e8u // Auberge des voyageurs - 105
#define YW3_MAP_T103I65    0x917bb57eu // Auberge des voyageurs - 201
#define YW3_MAP_T103I66    0x0872e4c4u // Auberge des voyageurs - 202
#define YW3_MAP_T103I67    0x7f75d452u // Auberge des voyageurs - 203
#define YW3_MAP_T103I68    0xefcac9c3u // Auberge des voyageurs - 204
#define YW3_MAP_T103I69    0x98cdf955u // Auberge des voyageurs - Suite
#define YW3_MAP_T103O01    0xc4c1aa53u
#define YW3_MAP_T104B01    0x51ce01b9u
#define YW3_MAP_T104B03    0xbfc06095u
#define YW3_MAP_T104B21    0x63f8633bu
#define YW3_MAP_T104B23    0x8df60217u
#define YW3_MAP_T104B25    0x6495a722u
#define YW3_MAP_T104B27    0x8a9bc60eu
#define YW3_MAP_T104B29    0x6d23eb09u
#define YW3_MAP_T104B31    0x7ae3527au
#define YW3_MAP_T104B33    0x94ed3356u
#define YW3_MAP_T104B35    0x7d8e9663u
#define YW3_MAP_T104B37    0x9380f74fu
#define YW3_MAP_T104D01    0x55437d0bu // Raccourci vers l'Académie
#define YW3_MAP_T104D03    0xbb4d1c27u // Arrière-cour du Vent d'hiver
#define YW3_MAP_T104D05    0x522eb912u // Aire de livraison
#define YW3_MAP_T104D07    0xbc20d83eu // Parking souterrain de Granval
#define YW3_MAP_T104D11    0x4c584c4au // Tour de commerce Granval - 3e
#define YW3_MAP_T104D13    0xa2562d66u // Tour de commerce de Granval - 13e
#define YW3_MAP_T104D15    0x4b358853u // Tour de commerce Granval - escalier est
#define YW3_MAP_T104D17    0xa53be97fu // Tour commerce Granval - escalier ouest
#define YW3_MAP_T104D21    0x67751f89u // Tour commerce Granval - bureau PDG
#define YW3_MAP_T104D31    0x7e6e2ec8u
#define YW3_MAP_T104D32    0xe7677f72u
#define YW3_MAP_T104D33    0x90604fe4u
#define YW3_MAP_T104G00    0x2002f3c4u // Centre-ville de Granval
#define YW3_MAP_T104I10    0x3387ef8fu // Galerie souterraine de Granval
#define YW3_MAP_T104I21    0x6fad8cdau // Tunnel des Abysses
#define YW3_MAP_T104I23    0x81a3edf6u // Au Vent d'hiver
#define YW3_MAP_T104I25    0x68c048c3u // Arcadia
#define YW3_MAP_T104I27    0x86ce29efu // Miam Burger
#define YW3_MAP_T104I29    0x617604e8u // Clinique Bonne-Nouvelle - rdc
#define YW3_MAP_T104I30    0x01b18d0du // Clinique Bonne-Nouvelle - 1er
#define YW3_MAP_T104I31    0x76b6bd9bu // Académie du Saint-Bernard
#define YW3_MAP_T104I33    0x98b8dcb7u // Tout pour tous du centre-ville
#define YW3_MAP_T104I35    0x71db7982u // Café des Arts
#define YW3_MAP_T104I37    0x9fd518aeu // Centre sportif de Granval - rdc
#define YW3_MAP_T104I38    0x0f6a053fu // Centre sportif de Granval - 1er
#define YW3_MAP_T104I39    0x786d35a9u // Centre sportif de Granval - 2e
#define YW3_MAP_T104I41    0x39f72b5cu // Curry gourmand
#define YW3_MAP_T104I43    0xd7f94a70u // Tortue photographie
#define YW3_MAP_T104I45    0x3e9aef45u // Galerie du couchant - 1er ss
#define YW3_MAP_T104I47    0xd0948e69u // Galerie du couchant - rdc
#define YW3_MAP_T104I49    0x372ca36eu // Galerie du couchant - Café du dauphin
#define YW3_MAP_T104I51    0x20ec1a1du // Tour de commerce Granval - rdc
#define YW3_MAP_T104I53    0xcee27b31u // Tour de commerce Granval - 6e
#define YW3_MAP_T104I55    0x2781de04u // Sukiyaki somptueux
#define YW3_MAP_T104I61    0x0bc149deu // Gare centrale de Granval
#define YW3_MAP_T105B01    0xe97266dcu
#define YW3_MAP_T105B03    0x077c07f0u
#define YW3_MAP_T105B21    0xdb44045eu
#define YW3_MAP_T105B23    0x354a6572u
#define YW3_MAP_T105B25    0xdc29c047u
#define YW3_MAP_T105D01    0xedff1a6eu // Contre-allées rue commerçante
#define YW3_MAP_T105D11    0xf4e42b2fu // Résidence Sérénité - A 102
#define YW3_MAP_T105D12    0x6ded7a95u // Résidence Sérénité - A 104
#define YW3_MAP_T105D13    0x1aea4a03u // Résidence Sérénité - A 201
#define YW3_MAP_T105D14    0x848edfa0u // Résidence Sérénité - A 303
#define YW3_MAP_T105D15    0xf389ef36u // Résidence Sérénité - B 202
#define YW3_MAP_T105D16    0x6a80be8cu // Résidence Sérénité - B 204
#define YW3_MAP_T105D17    0x1d878e1au // Résidence Sérénité - B 301
#define YW3_MAP_T105D18    0x8d38938bu // Résidence Sérénité - B 302
#define YW3_MAP_T105D19    0xfa3fa31du // Résidence Sérénité - C 102
#define YW3_MAP_T105D20    0xa8ce487au // Résidence Sérénité - B 102
#define YW3_MAP_T105D21    0xdfc978ecu // Résidence Sérénité - B 101
#define YW3_MAP_T105D22    0x46c02956u // Résidence Sérénité - C 104
#define YW3_MAP_T105D23    0x31c719c0u // Résidence Sérénité - A 202
#define YW3_MAP_T105D24    0xafa38c63u // Résidence Sérénité - A 204
#define YW3_MAP_T105D25    0xd8a4bcf5u // Résidence Sérénité - A 103
#define YW3_MAP_T105D26    0x41aded4fu // Résidence Sérénité - C 201
#define YW3_MAP_T105D27    0x36aaddd9u // Résidence Sérénité - A 302
#define YW3_MAP_T105D28    0xa615c048u // Résidence Sérénité - B 303
#define YW3_MAP_T105D29    0xd112f0deu // Résidence Sérénité - C 203
#define YW3_MAP_T105D30    0xb1d5793bu // Résidence Sérénité - C 204
#define YW3_MAP_T105D31    0xc6d249adu // Résidence Sérénité - C 301
#define YW3_MAP_T105D32    0x5fdb1817u // Résidence Sérénité - C 302
#define YW3_MAP_T105D33    0x28dc2881u // Résidence Sérénité - B 301 (Passé)
#define YW3_MAP_T105D34    0xb6b8bd22u // Résidence Sérénité - B 302 (Passé)
#define YW3_MAP_T105D35    0xc1bf8db4u // Résidence Sérénité - B 303 (Passé)
#define YW3_MAP_T105D36    0x58b6dc0eu // Résidence Sérénité - B 304 (Passé)
#define YW3_MAP_T105D41    0x8993df6au // Clinique du Crépuscule - rdc
#define YW3_MAP_T105D43    0x679dbe46u // Clinique du Crépuscule - 1er
#define YW3_MAP_T105D45    0x8efe1b73u // Clinique du Crépuscule - 2e
#define YW3_MAP_T105D47    0x60f07a5fu // Clinique - Sous-sol
#define YW3_MAP_T105D48    0xf04f67ceu // Clinique - Laboratoire souterrain
#define YW3_MAP_T105G00    0x98be94a1u // Quartier des boutiques
#define YW3_MAP_T105I20    0xa016db29u // Rue des Fleurs de Granval
#define YW3_MAP_T105I21    0xd711ebbfu // Librairie Plume
#define YW3_MAP_T105I23    0x391f8a93u // Ramen Bise du Nord
#define YW3_MAP_T105I25    0xd07c2fa6u // Tout pour tous du quart. des bout.
#define YW3_MAP_T105I27    0x3e724e8au // Pavillon du Soleil
#define YW3_MAP_T105I29    0xd9ca638du // Nos Amis les Jouets
#define YW3_MAP_T105I31    0xce0adafeu // Laverie La Pièce en poche
#define YW3_MAP_T105I33    0x2004bbd2u // Top spot
#define YW3_MAP_T105I35    0xc9671ee7u // Bric-et-broc
#define YW3_MAP_T105I37    0x27697fcbu // Sushi Granval
#define YW3_MAP_T105I39    0xc0d152ccu // Tempête Tempura
#define YW3_MAP_T106B01    0xfbc7c932u
#define YW3_MAP_T106B21    0xc9f1abb0u
#define YW3_MAP_T106B23    0x27ffca9cu
#define YW3_MAP_T106B33    0x3ee4fbddu
#define YW3_MAP_T106D11    0xe65184c1u // Chemin de traverse
#define YW3_MAP_T106D31    0xd467e643u // Musée lac des Coloquintes - rdc
#define YW3_MAP_T106D32    0x4d6eb7f9u // Musée lac des Coloquintes - 1er
#define YW3_MAP_T106D33    0x3a69876fu // Musée lac des Coloq. - ch. forte
#define YW3_MAP_T106D41    0x9b267084u
#define YW3_MAP_T106D43    0x752811a8u
#define YW3_MAP_T106D45    0x9c4bb49du
#define YW3_MAP_T106D46    0x0542e527u
#define YW3_MAP_T106D47    0x7245d5b1u
#define YW3_MAP_T106D48    0xe2fac820u
#define YW3_MAP_T106D49    0x95fdf8b6u
#define YW3_MAP_T106D51    0x823d41c5u
#define YW3_MAP_T106D52    0x1b34107fu
#define YW3_MAP_T106D53    0x6c3320e9u
#define YW3_MAP_T106D54    0xf257b54au
#define YW3_MAP_T106D56    0x1c59d466u
#define YW3_MAP_T106D57    0x6b5ee4f0u
#define YW3_MAP_T106D58    0xfbe1f961u
#define YW3_MAP_T106D59    0x8ce6c9f7u
#define YW3_MAP_T106D61    0xa9101206u
#define YW3_MAP_T106D62    0x301943bcu
#define YW3_MAP_T106D63    0x471e732au
#define YW3_MAP_T106D64    0xd97ae689u
#define YW3_MAP_T106G00    0x8a0b3b4fu // La Corniche
#define YW3_MAP_T106I01    0xf79226d3u // Maison des Descartes - rdc
#define YW3_MAP_T106I02    0x6e9b7769u // Maison des Descartes - 1er
#define YW3_MAP_T106I05    0xf0ffe2cau // Maison des Roch
#define YW3_MAP_T106I07    0x1ef183e6u // Maison d'Amélie - rdc
#define YW3_MAP_T106I09    0xf949aee1u // Maison d'Amélie - 1er
#define YW3_MAP_T106I10    0x998e2704u // Maison de Line
#define YW3_MAP_T106I11    0xee891792u // Maison des Célestin
#define YW3_MAP_T106I13    0x008776beu // Résidence de la Corniche - entrée
#define YW3_MAP_T106I15    0xe9e4d38bu // Résidence de la Corniche - 6e
#define YW3_MAP_T106I21    0xc5a44451u // Tout pour tous de la Corniche
#define YW3_MAP_T106I23    0x2baa257du // Salle des trophées
#define YW3_MAP_T106I51    0x8ae5d296u // Parking du Jardin des Lys
#define YW3_MAP_T106I52    0x13ec832cu // Entrée du Jardin des Lys
#define YW3_MAP_T106I55    0x8d88168fu // Maison des Rochebois
#define YW3_MAP_T107B01    0x437bae57u
#define YW3_MAP_T107B03    0xad75cf7bu
#define YW3_MAP_T107G00    0x32b75c2au // Tour Excellence
#define YW3_MAP_T107I01    0x4f2e41b6u // Tour Excellence - hall d'accueil
#define YW3_MAP_T107I02    0xd627100cu // Tour Excellence - ascenseur
#define YW3_MAP_T107I03    0xa120209au // Tour Excellence - point d'observation
#define YW3_MAP_T107I80    0xf0f0fb28u
#define YW3_MAP_T107W011   0x1157f7e3u
#define YW3_MAP_T107W021   0x3a7aa420u
#define YW3_MAP_T108B01    0x1b18be01u
#define YW3_MAP_T108B03    0xf516df2du
#define YW3_MAP_T108B09    0x15c33633u
#define YW3_MAP_T108D01    0x1f95c2b3u // Parking louche
#define YW3_MAP_T108D03    0xf19ba39fu // Allée de la brocante
#define YW3_MAP_T108G00    0x6ad44c7cu // Électropolis
#define YW3_MAP_T108I01    0x174d51e0u // Salle concert Next HarMIAOUny - entrée
#define YW3_MAP_T108I02    0x8e44005au // Salle concert Next HarMIAOUny - scène
#define YW3_MAP_T108I05    0x102095f9u // MangAmitié
#define YW3_MAP_T108I07    0xfe2ef4d5u // Cosplay café
#define YW3_MAP_T108I09    0x1996d9d2u // Tout pour tous d'Électropolis
#define YW3_MAP_T108I11    0x0e5660a1u // Agence 
#define YW3_MAP_T108I13    0xe058018du // L'instant Soba
#define YW3_MAP_T109B01    0xa3a4d964u
#define YW3_MAP_T109B21    0x9192bbe6u
#define YW3_MAP_T109D01    0xa729a5d6u // Chemin brumeux
#define YW3_MAP_T109D11    0xbe329497u // Manoir brumeux
#define YW3_MAP_T109D13    0x503cf5bbu // Manoir brumeux
#define YW3_MAP_T109D15    0xb95f508eu // Lac du lotus
#define YW3_MAP_T109D17    0x575131a2u // Cap du Crépuscule
#define YW3_MAP_T109D19    0xb0e91ca5u // Cascades de l'autre monde
#define YW3_MAP_T109D21    0x951fc754u // Salle de classe
#define YW3_MAP_T109D23    0x7b11a678u // Impasse
#define YW3_MAP_T109D25    0x9272034du // Rive du requiem
#define YW3_MAP_T109D30    0xfb03c683u
#define YW3_MAP_T109G00    0xd2682b19u // Gare de Verteplaines
#define YW3_MAP_T120G00    0xd5a037f3u
#define YW3_MAP_T120I01    0xa8392a6fu
#define YW3_MAP_T121B01    0x1cd0a2ebu
#define YW3_MAP_T121B03    0xf2dec3c7u
#define YW3_MAP_T121B05    0x1bbd66f2u
#define YW3_MAP_T121B21    0x2ee6c069u
#define YW3_MAP_T121B23    0xc0e8a145u
#define YW3_MAP_T121B31    0x37fdf128u
#define YW3_MAP_T121B33    0xd9f39004u
#define YW3_MAP_T121B35    0x30903531u
#define YW3_MAP_T121B37    0xde9e541du
#define YW3_MAP_T121B39    0x3926791au
#define YW3_MAP_T121D01    0x185dde59u // Grotte saline
#define YW3_MAP_T121D03    0xf653bf75u // L'Atelier dérobé
#define YW3_MAP_T121D05    0x1f301a40u
#define YW3_MAP_T121D11    0x0146ef18u // Grotte du littoral
#define YW3_MAP_T121D13    0xef488e34u // Coteau du Dragon
#define YW3_MAP_T121D21    0x2a6bbcdbu
#define YW3_MAP_T121D23    0xc465ddf7u
#define YW3_MAP_T121D25    0x2d0678c2u
#define YW3_MAP_T121D27    0xc30819eeu
#define YW3_MAP_T121D29    0x24b034e9u
#define YW3_MAP_T121D31    0x33708d9au
#define YW3_MAP_T121D33    0xdd7eecb6u
#define YW3_MAP_T121D35    0x341d4983u
#define YW3_MAP_T121D41    0x7c311b5du
#define YW3_MAP_T121G00    0x6d1c5096u // San Fantastico
#define YW3_MAP_T121I01    0x10854d0au // Salle de réunion des Flots bleus
#define YW3_MAP_T121I03    0xfe8b2c26u // L'Écaille rouillée
#define YW3_MAP_T121I10    0x7e994cddu // Maison abandonnée
#define YW3_MAP_T121I20    0x55b41f1eu // Océan
#define YW3_MAP_T130G00    0xe8c01e43u
#define YW3_MAP_T131B01    0x21b08b5bu
#define YW3_MAP_T131B21    0x1386e9d9u
#define YW3_MAP_T131B23    0xfd8888f5u
#define YW3_MAP_T131B33    0xe493b9b4u
#define YW3_MAP_T131D01    0x253df7e9u // Chemin des rizières
#define YW3_MAP_T131D02    0xbc34a653u
#define YW3_MAP_T131D03    0xcb3396c5u // Rocher de face
#define YW3_MAP_T131D04    0x55570366u // Canyon de la cigale
#define YW3_MAP_T131D05    0x225033f0u // Sommet du mont de l'Ours
#define YW3_MAP_T131D20    0x600ca5fdu
#define YW3_MAP_T131D31    0x0e10a42au
#define YW3_MAP_T131D32    0x9719f590u
#define YW3_MAP_T131D33    0xe01ec506u
#define YW3_MAP_T131D34    0x7e7a50a5u
#define YW3_MAP_T131D35    0x097d6033u
#define YW3_MAP_T131D36    0x90743189u
#define YW3_MAP_T131G00    0x507c7926u // Ourcival
#define YW3_MAP_T131I01    0x2de564bau // Maison de Grand-mère
#define YW3_MAP_T131I03    0xc3eb0596u // École d'Ourcival
#define YW3_MAP_T131I05    0x2a88a0a3u // Comptoir montagnard
#define YW3_MAP_T131W011   0x188370edu
#define YW3_MAP_T132B01    0x330524b5u
#define YW3_MAP_T132B03    0xdd0b4599u
#define YW3_MAP_T132D01    0x37885807u // Ruelle près de la gare
#define YW3_MAP_T132G00    0x42c9d6c8u // Parvis de la gare - Ourcival
#define YW3_MAP_T200B01    0x5838e440u
#define YW3_MAP_T200B02    0xc131b5fau
#define YW3_MAP_T200B41    0x3c542144u
#define YW3_MAP_T200D00    0x2bb2a864u
#define YW3_MAP_T200G00    0x29f4163du
#define YW3_MAP_T200W011   0x929f316eu
#define YW3_MAP_T200W021   0xb9b262adu
#define YW3_MAP_T200W031   0xa0a953ecu
#define YW3_MAP_T200W061   0xdddea7a9u
#define YW3_MAP_T200W121   0xb870089au
#define YW3_MAP_T200W131   0xa16b39dbu
#define YW3_MAP_T200W151   0xf7319e5du
#define YW3_MAP_T200W161   0xdc1ccd9eu
#define YW3_MAP_T200W191   0x5b84d151u
#define YW3_MAP_T200W201   0x8800d441u
#define YW3_MAP_T201B01    0xe0848325u
#define YW3_MAP_T201B02    0x798dd29fu
#define YW3_MAP_T201B03    0x0e8ae209u
#define YW3_MAP_T201B21    0xd2b2e1a7u
#define YW3_MAP_T201B31    0xcba9d0e6u
#define YW3_MAP_T201B33    0x25a7b1cau
#define YW3_MAP_T201B35    0xccc414ffu
#define YW3_MAP_T201D01    0xe409ff97u
#define YW3_MAP_T201D03    0x0a079ebbu
#define YW3_MAP_T201D11    0xfd12ced6u
#define YW3_MAP_T201D21    0xd63f9d15u
#define YW3_MAP_T201D23    0x3831fc39u
#define YW3_MAP_T201G00    0x91487158u
#define YW3_MAP_T201I01    0xecd16cc4u // Temple de la Voie
#define YW3_MAP_T201I03    0x02df0de8u // Au Phil du temps
#define YW3_MAP_T201I10    0x82cd6d13u // Boulevard Bourgeon
#define YW3_MAP_T201I20    0xa9e03ed0u // Tunnel de la Butte aux prières
#define YW3_MAP_T202B01    0xf2312ccbu
#define YW3_MAP_T202G00    0x83fddeb6u
#define YW3_MAP_T206G00    0x0c9f49e1u
#define YW3_MAP_T230G00    0x6e546cedu
#define YW3_MAP_T231B01    0xa724f9f5u
#define YW3_MAP_T231B21    0x95129b77u
#define YW3_MAP_T231B23    0x7b1cfa5bu
#define YW3_MAP_T231D01    0xa3a98547u
#define YW3_MAP_T231D03    0x4da7e46bu
#define YW3_MAP_T231D04    0xd3c371c8u
#define YW3_MAP_T231D05    0xa4c4415eu
#define YW3_MAP_T231G00    0xd6e80b88u
#define YW3_MAP_T231I01    0xab711614u // Forêt furtive
#define YW3_MAP_T231I03    0x457f7738u // Base secrète
#define YW3_MAP_T231I05    0xac1cd20du // Maison à l'ancienne
#define YW3_MAP_T232B01    0xb591561bu
#define YW3_MAP_T232G00    0xc45da466u
#define YW3_MAP_T400B01    0x8e61075du
#define YW3_MAP_T400B02    0x176856e7u
#define YW3_MAP_T400D01    0x8aec7befu // Affluent de la Macadamia
#define YW3_MAP_T400D11    0x93f74aaeu // Relique reculée
#define YW3_MAP_T400D13    0x7df92b82u // Grotte du grincheux - entrée
#define YW3_MAP_T400D15    0x949a8eb7u // Sanctuaire solitaire
#define YW3_MAP_T400D17    0x7a94ef9bu // Îlot boisé
#define YW3_MAP_T400D19    0x9d2cc29cu // Caverne secrète
#define YW3_MAP_T400G00    0xffadf520u
#define YW3_MAP_T400W011   0xf14f0454u
#define YW3_MAP_T400W021   0xda625797u
#define YW3_MAP_T400W031   0xc37966d6u
#define YW3_MAP_T400W041   0x8c38f011u
#define YW3_MAP_T400W042   0x1531a1abu
#define YW3_MAP_T400W051   0x9523c150u
#define YW3_MAP_T400W061   0xbe0e9293u
#define YW3_MAP_T400W071   0xa715a3d2u
#define YW3_MAP_T400W081   0x208dbf1du
#define YW3_MAP_T400W082   0xb984eea7u
#define YW3_MAP_T400W091   0x39968e5cu
#define YW3_MAP_T400W101   0xe9965f22u
#define YW3_MAP_T400W111   0xf08d6e63u
#define YW3_MAP_T401B01    0x36dd6038u
#define YW3_MAP_T401B03    0xd8d30114u
#define YW3_MAP_T401B05    0x31b0a421u
#define YW3_MAP_T401B07    0xdfbec50du
#define YW3_MAP_T401B11    0x2fc65179u
#define YW3_MAP_T401B21    0x04eb02bau
#define YW3_MAP_T401B23    0xeae56396u
#define YW3_MAP_T401B99    0xe9c45343u
#define YW3_MAP_T401D01    0x32501c8au // Aire de barbecue
#define YW3_MAP_T401D03    0xdc5e7da6u // Garage de Chuck
#define YW3_MAP_T401D11    0x2b4b2dcbu
#define YW3_MAP_T401D21    0x00667e08u // Casse
#define YW3_MAP_T401D97    0x0af102f6u
#define YW3_MAP_T401D98    0x9a4e1f67u
#define YW3_MAP_T401D99    0xed492ff1u
#define YW3_MAP_T401G00    0x47119245u // Cajoun
#define YW3_MAP_T401I01    0x3a888fd9u // USA - maison des Adams - rdc
#define YW3_MAP_T401I02    0xa381de63u // USA - maison des Adams - 1er
#define YW3_MAP_T401I03    0xd486eef5u // Pièce suspecte
#define YW3_MAP_T401I07    0xd3eb2aecu // USA - Maison des Forester - rdc
#define YW3_MAP_T401I08    0x4354377du // USA - Maison des Forester - 1er
#define YW3_MAP_T401I11    0x2393be98u // L'épicerie de Violette
#define YW3_MAP_T401I13    0xcd9ddfb4u // Maison des Boyte
#define YW3_MAP_T401I21    0x08beed5bu // Banque Grenier
#define YW3_MAP_T401I23    0xe6b08c77u // Poste de l'hirondelle
#define YW3_MAP_T401I51    0x47ff7b9cu // École de Cajoun
#define YW3_MAP_T401I52    0xdef62a26u // École de Cajoun - aile ouest
#define YW3_MAP_T401I53    0xa9f11ab0u // École de Cajoun - aile est
#define YW3_MAP_T401I55    0x4092bf85u // École de Cajoun - cafétéria
#define YW3_MAP_T401W011   0xcc2f2de4u
#define YW3_MAP_T402B01    0x2468cfd6u
#define YW3_MAP_T402B03    0xca66aefau
#define YW3_MAP_T402B05    0x23050bcfu
#define YW3_MAP_T402B07    0xcd0b6ae3u
#define YW3_MAP_T402B09    0x2ab347e4u
#define YW3_MAP_T402B21    0x165ead54u
#define YW3_MAP_T402D01    0x20e5b364u // Allée du hip-hop
#define YW3_MAP_T402D03    0xceebd248u // Hangar n° 2
#define YW3_MAP_T402D21    0x12d3d1e6u // Dimension mystère
#define YW3_MAP_T402D26    0x8cb74445u // Magasin mystère - 1re salle
#define YW3_MAP_T402D27    0xfbb074d3u // Magasin mystère - 2e salle
#define YW3_MAP_T402D28    0x6b0f6942u // Magasin mystère - 3e salle
#define YW3_MAP_T402D31    0x0bc8e0a7u // Travail mystère - 1re pièce
#define YW3_MAP_T402D32    0x92c1b11du // Travail mystère - 2e pièce
#define YW3_MAP_T402D33    0xe5c6818bu // Travail mystère - 3e pièce
#define YW3_MAP_T402D34    0x7ba21428u
#define YW3_MAP_T402D36    0x95ac7504u // Quiz mystère - 1re pièce
#define YW3_MAP_T402D37    0xe2ab4592u // Quiz mystère - 2e pièce
#define YW3_MAP_T402D38    0x72145803u // Quiz mystère - 3e pièce
#define YW3_MAP_T402D39    0x05136895u // Quiz mystère - salle de correction
#define YW3_MAP_T402D41    0x44897660u // Percée mystère - 1re pièce
#define YW3_MAP_T402D42    0xdd8027dau // Percée mystère - 2e pièce
#define YW3_MAP_T402D43    0xaa87174cu // Percée mystère - 3e pièce
#define YW3_MAP_T402D44    0x34e382efu // Percée mystère - 4e pièce
#define YW3_MAP_T402G00    0x55a43dabu // Betel
#define YW3_MAP_T402I01    0x283d2037u // Tout pour tous de Betel
#define YW3_MAP_T402I03    0xc633411bu // Comptoir de Granval - bureau Pistach.
#define YW3_MAP_T402I05    0x2f50e42eu // L'esquif sans écueil
#define YW3_MAP_T402I07    0xc15e8502u // Cirque miracle
#define YW3_MAP_T402I09    0x26e6a805u // Star Burger
#define YW3_MAP_T402I11    0x31261176u // Joujoux à gogo
#define YW3_MAP_T402I13    0xdf28705au // Sushi du soleil levant
#define YW3_MAP_T402I15    0x364bd56fu // Amore Pizza
#define YW3_MAP_T402I21    0x1a0b42b5u // Marché du hangar n° 3
#define YW3_MAP_T402I31    0x031073f4u // Mairie - rdc
#define YW3_MAP_T402I32    0x9a19224eu // Mairie - 1er
#define YW3_MAP_T402I33    0xed1e12d8u // Mairie - toit
#define YW3_MAP_T403B01    0x9cd4a8b3u
#define YW3_MAP_T403B03    0x72dac99fu
#define YW3_MAP_T403B21    0xaee2ca31u
#define YW3_MAP_T403B23    0x40ecab1du
#define YW3_MAP_T403B25    0xa98f0e28u
#define YW3_MAP_T403D01    0x9859d401u // Hôtel - porte arrière
#define YW3_MAP_T403D11    0x8142e540u // Esprits-unic
#define YW3_MAP_T403D13    0x6f4c846cu // Esprits-unic - réserve
#define YW3_MAP_T403G00    0xed185aceu // Cawet
#define YW3_MAP_T403I01    0x90814752u // Église de Cawet
#define YW3_MAP_T403I03    0x7e8f267eu // Tocantes de Todd
#define YW3_MAP_T403I05    0x97ec834bu // Aux steaks de Cawet
#define YW3_MAP_T403I07    0x79e2e267u // Vieille maison
#define YW3_MAP_T403I13    0x6794173fu // Un temps à tempura
#define YW3_MAP_T403I15    0x8ef7b20au // Au Sukiyaki Sublime
#define YW3_MAP_T403I60    0xb1dcd042u // Auberge des voyageurs - 101
#define YW3_MAP_T403I61    0xc6dbe0d4u // Auberge des voyageurs - 102
#define YW3_MAP_T403I62    0x5fd2b16eu // Auberge des voyageurs - 103
#define YW3_MAP_T403I63    0x28d581f8u // Auberge des voyageurs - 104
#define YW3_MAP_T403I64    0xb6b1145bu // Auberge des voyageurs - 105
#define YW3_MAP_T403I65    0xc1b624cdu // Auberge des voyageurs - 201
#define YW3_MAP_T403I66    0x58bf7577u // Auberge des voyageurs - 202
#define YW3_MAP_T403I67    0x2fb845e1u // Auberge des voyageurs - 203
#define YW3_MAP_T403I68    0xbf075870u // Auberge des voyageurs - 204
#define YW3_MAP_T403I69    0xc80068e6u // Auberge des voyageurs - 205
#define YW3_MAP_T404B01    0x0103900au
#define YW3_MAP_T404B03    0xef0df126u
#define YW3_MAP_T404B05    0x066e5413u
#define YW3_MAP_T404B07    0xe860353fu
#define YW3_MAP_T404D01    0x058eecb8u // Manoir des Cardamom - sous-sol
#define YW3_MAP_T404D03    0xeb808d94u // Manoir des Cardamom - hall d'entrée
#define YW3_MAP_T404D05    0x02e328a1u // Manoir des Cardamom - couloir du rdc
#define YW3_MAP_T404D07    0xeced498du // Manoir des Cardamom - salle à manger
#define YW3_MAP_T404D09    0x0b55648au // Manoir Cardamom - hall du jugement
#define YW3_MAP_T404D11    0x1c95ddf9u // Manoir des Cardamom - cuisines
#define YW3_MAP_T404D13    0xf29bbcd5u // Manoir des Cardamom - salle de bain
#define YW3_MAP_T404D15    0x1bf819e0u // Manoir des Cardamom - couloir du 1er
#define YW3_MAP_T404D17    0xf5f678ccu // Manoir des Cardamom - bibliothèque
#define YW3_MAP_T404D19    0x124e55cbu // Manoir des Cardamom
#define YW3_MAP_T404G00    0x70cf6277u // Manoir des Cardamom
#define YW3_MAP_T405B21    0x8b8995edu
#define YW3_MAP_T405B23    0x6587f4c1u
#define YW3_MAP_T405B25    0x8ce451f4u
#define YW3_MAP_T405D11    0xa429ba9cu // Forêt de Mortebranche
#define YW3_MAP_T405D13    0x4a27dbb0u // Parc du champignon
#define YW3_MAP_T405D21    0x8f04e95fu // Grotte du grincheux
#define YW3_MAP_T405D23    0x610a8873u // Grotte du grincheux
#define YW3_MAP_T405G00    0xc8730512u // Base secrète de la forêt
#define YW3_MAP_T405I01    0xb5ea188eu // Base secrète
#define YW3_MAP_T406B01    0xab0a5881u
#define YW3_MAP_T406D21    0x9db146b1u // Ferme des blés
#define YW3_MAP_T406G00    0xdac6aafcu // Ferme des blés
#define YW3_MAP_T407G00    0x627acd99u
#define YW3_MAP_T411B01    0x0bbd4988u
#define YW3_MAP_T411B21    0x398b2b0au
#define YW3_MAP_T411B31    0x20901a4bu
#define YW3_MAP_T411B32    0xb9994bf1u
#define YW3_MAP_T411B33    0xce9e7b67u
#define YW3_MAP_T411B34    0x50faeec4u
#define YW3_MAP_T411B35    0x27fdde52u
#define YW3_MAP_T411B36    0xbef48fe8u
#define YW3_MAP_T411B37    0xc9f3bf7eu
#define YW3_MAP_T411B38    0x594ca2efu
#define YW3_MAP_T411B39    0x2e4b9279u
#define YW3_MAP_T411B40    0x18d6bc1au
#define YW3_MAP_T411D00    0x783705acu // Vallée du rodéo
#define YW3_MAP_T411D10    0x612c34edu // Vallée du rodéo - canyon du condor
#define YW3_MAP_T411D21    0x3d0657b8u // Tour du Karmagister - 1re épreuve
#define YW3_MAP_T411D22    0xa40f0602u // Tour du Karmagister - 2e épreuve
#define YW3_MAP_T411D23    0xd3083694u // Tour du Karmagister - 3e épreuve
#define YW3_MAP_T411D24    0x4d6ca337u // Tour du Karmagister - 4e épreuve
#define YW3_MAP_T411D25    0x3a6b93a1u // Tour du Karmagister - 5e épreuve
#define YW3_MAP_T411D26    0xa362c21bu // Tour du Karmagister - 6e épreuve
#define YW3_MAP_T411D27    0xd465f28du // Tour du Karmagister - 7e épreuve
#define YW3_MAP_T411D28    0x44daef1cu // Tour du Karmagister - 8e épreuve
#define YW3_MAP_T411D29    0x33dddf8au // Tour du Karmagister - 9e épreuve
#define YW3_MAP_T411D30    0x531a566fu // Tour du Karmagister - dernière épreuve
#define YW3_MAP_T411D41    0x6b5cf03eu // Terre de la révélation
#define YW3_MAP_T411G00    0x7a71bbf5u // Dukeville
#define YW3_MAP_T411I01    0x07e8a669u // Hôtel des hors-la-loi
#define YW3_MAP_T411I03    0xe9e6c745u // Bureau du shérif
#define YW3_MAP_T411I05    0x00856270u // Relais des chasseurs
#define YW3_MAP_T412B01    0x1908e666u
#define YW3_MAP_T412G00    0x68c4141bu // Port de Pacane
#define YW3_MAP_T413G00    0xd078737eu
#define YW3_MAP_T490D01    0x87fc199eu // Pièce suspecte
#define YW3_MAP_T491D01    0x3f407efbu
#define YW3_MAP_T491O01    0x3315911au
#define YW3_MAP_T501D01    0xf90ccf2fu // Salle de réception
#define YW3_MAP_T501G00    0x8c4d41e0u // Continent Permu
#define YW3_MAP_T501I01    0xf1d45c7cu // Continent Permu - bivouac des Blasters
#define YW3_MAP_T581D01    0xc97c84eeu // Verrou Permu - entrée
#define YW3_MAP_T581D02    0x5075d554u // Tombe du roi Pharamu - entrée
#define YW3_MAP_T581D03    0x2772e5c2u // Temple de Musiris - entrée
#define YW3_MAP_T581D04    0xb9167061u // Statue d'Amubis - entrée
#define YW3_MAP_T581D05    0xce1140f7u // Pyramude - entrée
#define YW3_MAP_T581D06    0x5718114du // Mont Mulympe - entrée
#define YW3_MAP_T581D07    0x201f21dbu // Musphinx - entrée
#define YW3_MAP_T581D08    0xb0a03c4au // Tour de Muise - entrée
#define YW3_MAP_T581D09    0xc7a70cdcu // Palais Enma - entrée
#define YW3_MAP_T581D12    0x496ee415u // Jardin suspendu - entrée
#define YW3_MAP_T591D01    0xf41cad5eu
#define YW3_MAP_T591O01    0xf84942bfu
#define YW3_MAP_T591O02    0x61401305u
#define YW3_MAP_T592D01    0xe6a902b0u
#define YW3_MAP_T592D02    0x7fa0530au
#define YW3_MAP_T592D03    0x08a7639cu
#define YW3_MAP_T592D04    0x96c3f63fu
#define YW3_MAP_T592D05    0xe1c4c6a9u
#define YW3_MAP_T592D06    0x78cd9713u
#define YW3_MAP_T592D07    0x0fcaa785u
#define YW3_MAP_T592D08    0x9f75ba14u
#define YW3_MAP_T592D10    0x88b50367u
#define YW3_MAP_T592D11    0xffb233f1u
#define YW3_MAP_T592D12    0x66bb624bu
#define YW3_MAP_T592O01    0xeafced51u
#define YW3_MAP_T592O02    0x73f5bcebu
#define YW3_MAP_T592O03    0x04f28c7du
#define YW3_MAP_T592O04    0x9a9619deu
#define YW3_MAP_T592O05    0xed912948u
#define YW3_MAP_T592O06    0x749878f2u
#define YW3_MAP_T592O07    0x039f4864u
#define YW3_MAP_T592O08    0x932055f5u
#define YW3_MAP_T592O09    0xe4276563u
#define YW3_MAP_T592O10    0x84e0ec86u // Palais Enma
#define YW3_MAP_T592O11    0xf3e7dc10u
#define YW3_MAP_T592O12    0x6aee8daau

// ==============================================================================================
// Noms français : 409 cartes nommées sur 909
// ==============================================================================================
#define YW3_MAP_FR_ACADEMIE_DU_SAINT_BERNARD YW3_MAP_T104I31
#define YW3_MAP_FR_AFFLUENT_DE_LA_MACADAMIA YW3_MAP_T400D01
#define YW3_MAP_FR_AGENCE YW3_MAP_T108I11
#define YW3_MAP_FR_AIRE_DE_BARBECUE YW3_MAP_T401D01
#define YW3_MAP_FR_AIRE_DE_LIVRAISON YW3_MAP_T104D05
#define YW3_MAP_FR_ALLEE_DE_LA_BROCANTE YW3_MAP_T108D03
#define YW3_MAP_FR_ALLEE_DU_HIP_HOP YW3_MAP_T402D01
#define YW3_MAP_FR_ALLEE_SINISTRE YW3_MAP_T101D05
#define YW3_MAP_FR_AMORE_PIZZA YW3_MAP_T402I15
#define YW3_MAP_FR_ARCADIA YW3_MAP_T104I25
#define YW3_MAP_FR_ARRIERE_COUR_DU_VENT_D_HIVER YW3_MAP_T104D03
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_101_T103I60 YW3_MAP_T103I60
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_101_T403I60 YW3_MAP_T403I60
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_102_T103I61 YW3_MAP_T103I61
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_102_T403I61 YW3_MAP_T403I61
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_103_T103I62 YW3_MAP_T103I62
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_103_T403I62 YW3_MAP_T403I62
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_104_T103I63 YW3_MAP_T103I63
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_104_T403I63 YW3_MAP_T403I63
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_105_T103I64 YW3_MAP_T103I64
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_105_T403I64 YW3_MAP_T403I64
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_201_T103I65 YW3_MAP_T103I65
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_201_T403I65 YW3_MAP_T403I65
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_202_T103I66 YW3_MAP_T103I66
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_202_T403I66 YW3_MAP_T403I66
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_203_T103I67 YW3_MAP_T103I67
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_203_T403I67 YW3_MAP_T403I67
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_204_T103I68 YW3_MAP_T103I68
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_204_T403I68 YW3_MAP_T403I68
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_205 YW3_MAP_T403I69
#define YW3_MAP_FR_AUBERGE_DES_VOYAGEURS_SUITE YW3_MAP_T103I69
#define YW3_MAP_FR_AUX_STEAKS_DE_CAWET YW3_MAP_T403I05
#define YW3_MAP_FR_AU_PHIL_DU_TEMPS_T103I21 YW3_MAP_T103I21
#define YW3_MAP_FR_AU_PHIL_DU_TEMPS_T201I03 YW3_MAP_T201I03
#define YW3_MAP_FR_AU_SUKIYAKI_SUBLIME YW3_MAP_T403I15
#define YW3_MAP_FR_AU_VENT_D_HIVER YW3_MAP_T104I23
#define YW3_MAP_FR_BANQUE_CENT_POURCEAUX YW3_MAP_T101I27
#define YW3_MAP_FR_BANQUE_GRENIER YW3_MAP_T401I21
#define YW3_MAP_FR_BASE_SECRETE_T231I03 YW3_MAP_T231I03
#define YW3_MAP_FR_BASE_SECRETE_T405I01 YW3_MAP_T405I01
#define YW3_MAP_FR_BASE_SECRETE_DE_LA_FORET YW3_MAP_T405G00
#define YW3_MAP_FR_BETEL YW3_MAP_T402G00
#define YW3_MAP_FR_BOULANGERIE_LA_MALICE YW3_MAP_T101I21
#define YW3_MAP_FR_BOULEVARD_BOURGEON YW3_MAP_T201I10
#define YW3_MAP_FR_BRIC_ET_BROC YW3_MAP_T105I35
#define YW3_MAP_FR_BUREAU_DE_DON_MORLEONE YW3_MAP_T001D71
#define YW3_MAP_FR_BUREAU_DE_POSTE_D_AGNEL YW3_MAP_T101I29
#define YW3_MAP_FR_BUREAU_DU_SHERIF YW3_MAP_T411I03
#define YW3_MAP_FR_CAFE_DES_ARTS YW3_MAP_T104I35
#define YW3_MAP_FR_CAJOUN YW3_MAP_T401G00
#define YW3_MAP_FR_CANAL_ISOLE YW3_MAP_T101D02
#define YW3_MAP_FR_CANYON_DE_LA_CIGALE YW3_MAP_T131D04
#define YW3_MAP_FR_CAP_DU_CREPUSCULE YW3_MAP_T109D17
#define YW3_MAP_FR_CASCADES_DE_L_AUTRE_MONDE YW3_MAP_T109D19
#define YW3_MAP_FR_CASSE YW3_MAP_T401D21
#define YW3_MAP_FR_CAVERNE_SECRETE YW3_MAP_T400D19
#define YW3_MAP_FR_CAWET YW3_MAP_T403G00
#define YW3_MAP_FR_CENTRE_ASSOCIATIF_DE_GRANVAL YW3_MAP_T101I25
#define YW3_MAP_FR_CENTRE_SPORTIF_DE_GRANVAL_1ER YW3_MAP_T104I38
#define YW3_MAP_FR_CENTRE_SPORTIF_DE_GRANVAL_2E YW3_MAP_T104I39
#define YW3_MAP_FR_CENTRE_SPORTIF_DE_GRANVAL_RDC YW3_MAP_T104I37
#define YW3_MAP_FR_CENTRE_VILLE_DE_GRANVAL YW3_MAP_T104G00
#define YW3_MAP_FR_CHEMIN_BRUMEUX YW3_MAP_T109D01
#define YW3_MAP_FR_CHEMIN_DES_RIZIERES YW3_MAP_T131D01
#define YW3_MAP_FR_CHEMIN_DE_TRAVERSE YW3_MAP_T106D11
#define YW3_MAP_FR_CHEMIN_SECRET YW3_MAP_T103D11
#define YW3_MAP_FR_CHLOROPHYTO YW3_MAP_T103I35
#define YW3_MAP_FR_CHUTES_INDIGO YW3_MAP_T100S15
#define YW3_MAP_FR_CIRQUE_MIRACLE YW3_MAP_T402I07
#define YW3_MAP_FR_CLINIQUE_BONNE_NOUVELLE_1ER YW3_MAP_T104I30
#define YW3_MAP_FR_CLINIQUE_BONNE_NOUVELLE_RDC YW3_MAP_T104I29
#define YW3_MAP_FR_CLINIQUE_DU_CREPUSCULE_1ER YW3_MAP_T105D43
#define YW3_MAP_FR_CLINIQUE_DU_CREPUSCULE_2E YW3_MAP_T105D45
#define YW3_MAP_FR_CLINIQUE_DU_CREPUSCULE_RDC YW3_MAP_T105D41
#define YW3_MAP_FR_CLINIQUE_LABORATOIRE_SOUTERRAIN YW3_MAP_T105D48
#define YW3_MAP_FR_CLINIQUE_SOUS_SOL YW3_MAP_T105D47
#define YW3_MAP_FR_CLUB_KOMA YW3_MAP_T001I51
#define YW3_MAP_FR_COLLINES_DE_L_ALOUETTE YW3_MAP_T100S03
#define YW3_MAP_FR_COMPTOIR_DE_GRANVAL_BUREAU_PISTACH YW3_MAP_T402I03
#define YW3_MAP_FR_COMPTOIR_MONTAGNARD YW3_MAP_T131I05
#define YW3_MAP_FR_CONTINENT_PERMU YW3_MAP_T501G00
#define YW3_MAP_FR_CONTINENT_PERMU_BIVOUAC_DES_BLASTERS YW3_MAP_T501I01
#define YW3_MAP_FR_CONTRE_ALLEES_RUE_COMMERCANTE YW3_MAP_T105D01
#define YW3_MAP_FR_COSPLAY_CAFE YW3_MAP_T108I07
#define YW3_MAP_FR_COTEAU_DU_DRAGON YW3_MAP_T121D13
#define YW3_MAP_FR_COTEAU_FLEURI YW3_MAP_T103G00
#define YW3_MAP_FR_CURRY_GOURMAND YW3_MAP_T104I41
#define YW3_MAP_FR_DIMENSION_MYSTERE YW3_MAP_T402D21
#define YW3_MAP_FR_DOUX_CARRE YW3_MAP_T100S06
#define YW3_MAP_FR_DOUX_REFUGE YW3_MAP_T100S19
#define YW3_MAP_FR_DUKEVILLE YW3_MAP_T411G00
#define YW3_MAP_FR_ECOLE_DE_CAJOUN YW3_MAP_T401I51
#define YW3_MAP_FR_ECOLE_DE_CAJOUN_AILE_EST YW3_MAP_T401I53
#define YW3_MAP_FR_ECOLE_DE_CAJOUN_AILE_OUEST YW3_MAP_T401I52
#define YW3_MAP_FR_ECOLE_DE_CAJOUN_CAFETERIA YW3_MAP_T401I55
#define YW3_MAP_FR_ECOLE_D_OURCIVAL YW3_MAP_T131I03
#define YW3_MAP_FR_ECOLE_ELEM_GRANVAL_1ER YW3_MAP_T101I53
#define YW3_MAP_FR_ECOLE_ELEM_GRANVAL_2E YW3_MAP_T101I55
#define YW3_MAP_FR_ECOLE_ELEM_GRANVAL_RDC_NORD YW3_MAP_T101I52
#define YW3_MAP_FR_ECOLE_ELEM_GRANVAL_RDC_SUD YW3_MAP_T101I51
#define YW3_MAP_FR_EGLISE_DE_CAWET YW3_MAP_T403I01
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_ALLEE_DE_LA_SOURIS YW3_MAP_T100D01
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_CHEMIN_DE_L_ECOLE YW3_MAP_T100D06
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_FRESQUE_DES_ESPRITS YW3_MAP_T100D07
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_FRESQUE_DES_YO_KAI YW3_MAP_T100D12
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_LIEU_SECRET YW3_MAP_T100D02
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_OUEST_DU_CENTRE_VILLE YW3_MAP_T100D13
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_PLACE_DU_CHAT YW3_MAP_T100D03
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_RUE_PRINCIPALE YW3_MAP_T100D05
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_SENTIER_VIVIFIANT YW3_MAP_T100D08
#define YW3_MAP_FR_EGOUTS_DE_GRANVAL_VILLE_DES_NEONS YW3_MAP_T100D04
#define YW3_MAP_FR_EGOUTS_D_ELECTROPOL_POINT_DE_RENCONTRE YW3_MAP_T100D11
#define YW3_MAP_FR_EGOUTS_GRANVAL_TAVERNE_D_ENTRAINETTE YW3_MAP_T100D10
#define YW3_MAP_FR_EGOUTS_GRANV_RACCORDEMENT_CORNICHE YW3_MAP_T100D09
#define YW3_MAP_FR_ELECTROPOLIS YW3_MAP_T108G00
#define YW3_MAP_FR_ENTREE_DU_JARDIN_DES_LYS YW3_MAP_T106I52
#define YW3_MAP_FR_ESPRITS_UNIC YW3_MAP_T403D11
#define YW3_MAP_FR_ESPRITS_UNIC_RESERVE YW3_MAP_T403D13
#define YW3_MAP_FR_ETAGE_DANGEREUX YW3_MAP_T001D55
#define YW3_MAP_FR_ETAGE_ONIRIQUE_BOIS_T001D63 YW3_MAP_T001D63
#define YW3_MAP_FR_ETAGE_ONIRIQUE_BOIS_T001D64 YW3_MAP_T001D64
#define YW3_MAP_FR_ETAGE_ONIRIQUE_EAU YW3_MAP_T001D61
#define YW3_MAP_FR_ETAGE_ONIRIQUE_FEU YW3_MAP_T001D59
#define YW3_MAP_FR_ETAGE_ONIRIQUE_LUNE YW3_MAP_T001D57
#define YW3_MAP_FR_ETAGE_ONIRIQUE_OR_T001D65 YW3_MAP_T001D65
#define YW3_MAP_FR_ETAGE_ONIRIQUE_OR_T001D66 YW3_MAP_T001D66
#define YW3_MAP_FR_ETAGE_ONIRIQUE_SOLEIL YW3_MAP_T001D69
#define YW3_MAP_FR_ETAGE_ONIRIQUE_TERRE YW3_MAP_T001D67
#define YW3_MAP_FR_FERME_DES_BLES_T406D21 YW3_MAP_T406D21
#define YW3_MAP_FR_FERME_DES_BLES_T406G00 YW3_MAP_T406G00
#define YW3_MAP_FR_FORET_DE_MORTEBRANCHE YW3_MAP_T405D11
#define YW3_MAP_FR_FORET_FURTIVE YW3_MAP_T231I01
#define YW3_MAP_FR_GALERIE_DU_COUCHANT_1ER_SS YW3_MAP_T104I45
#define YW3_MAP_FR_GALERIE_DU_COUCHANT_CAFE_DU_DAUPHIN YW3_MAP_T104I49
#define YW3_MAP_FR_GALERIE_DU_COUCHANT_RDC YW3_MAP_T104I47
#define YW3_MAP_FR_GALERIE_SOUTERRAINE_DE_GRANVAL YW3_MAP_T104I10
#define YW3_MAP_FR_GARAGE_DE_CHUCK YW3_MAP_T401D03
#define YW3_MAP_FR_GARE_CENTRALE_DE_GRANVAL_T100S01 YW3_MAP_T100S01
#define YW3_MAP_FR_GARE_CENTRALE_DE_GRANVAL_T104I61 YW3_MAP_T104I61
#define YW3_MAP_FR_GARE_DES_FABRIQUES YW3_MAP_T100S05
#define YW3_MAP_FR_GARE_DE_VERTEPLAINES YW3_MAP_T109G00
#define YW3_MAP_FR_GARE_DU_PRINTEMPS YW3_MAP_T100S17
#define YW3_MAP_FR_GARE_DU_SOLEIL YW3_MAP_T100S18
#define YW3_MAP_FR_GROTTE_DU_GRINCHEUX_T405D21 YW3_MAP_T405D21
#define YW3_MAP_FR_GROTTE_DU_GRINCHEUX_T405D23 YW3_MAP_T405D23
#define YW3_MAP_FR_GROTTE_DU_GRINCHEUX_ENTREE YW3_MAP_T400D13
#define YW3_MAP_FR_GROTTE_DU_LITTORAL YW3_MAP_T121D11
#define YW3_MAP_FR_GROTTE_SALINE YW3_MAP_T121D01
#define YW3_MAP_FR_GYMNASE_DE_L_ECOLE_ELEMENTAIRE YW3_MAP_T101I59
#define YW3_MAP_FR_HANGAR_N_2 YW3_MAP_T402D03
#define YW3_MAP_FR_HOTEL_DES_HORS_LA_LOI YW3_MAP_T411I01
#define YW3_MAP_FR_HOTEL_PORTE_ARRIERE YW3_MAP_T403D01
#define YW3_MAP_FR_ILOT_BOISE YW3_MAP_T400D17
#define YW3_MAP_FR_IMPASSE YW3_MAP_T109D23
#define YW3_MAP_FR_INTERIEUR_DE_L_OVNI YW3_MAP_T001D73
#define YW3_MAP_FR_JARDIN_SUSPENDU_ENTREE YW3_MAP_T581D12
#define YW3_MAP_FR_JOUJOUX_A_GOGO YW3_MAP_T402I11
#define YW3_MAP_FR_LAC_DU_LOTUS YW3_MAP_T109D15
#define YW3_MAP_FR_LAVERIE_LA_PIECE_EN_POCHE YW3_MAP_T105I31
#define YW3_MAP_FR_LA_BONBONNIERE YW3_MAP_T103I23
#define YW3_MAP_FR_LA_CORNICHE YW3_MAP_T106G00
#define YW3_MAP_FR_LA_CRIQUE YW3_MAP_T100S11
#define YW3_MAP_FR_LES_HAUTS_DE_GRANVAL YW3_MAP_T101G00
#define YW3_MAP_FR_LIBRAIRIE_PLUME YW3_MAP_T105I21
#define YW3_MAP_FR_L_ATELIER_DEROBE YW3_MAP_T121D03
#define YW3_MAP_FR_L_ECAILLE_ROUILLEE YW3_MAP_T121I03
#define YW3_MAP_FR_L_EPICERIE_DE_VIOLETTE YW3_MAP_T401I11
#define YW3_MAP_FR_L_ESQUIF_SANS_ECUEIL YW3_MAP_T402I05
#define YW3_MAP_FR_L_INSTANT_SOBA YW3_MAP_T108I13
#define YW3_MAP_FR_MAGASIN_MYSTERE_1RE_SALLE YW3_MAP_T402D26
#define YW3_MAP_FR_MAGASIN_MYSTERE_2E_SALLE YW3_MAP_T402D27
#define YW3_MAP_FR_MAGASIN_MYSTERE_3E_SALLE YW3_MAP_T402D28
#define YW3_MAP_FR_MAIRIE_1ER YW3_MAP_T402I32
#define YW3_MAP_FR_MAIRIE_RDC YW3_MAP_T402I31
#define YW3_MAP_FR_MAIRIE_TOIT YW3_MAP_T402I33
#define YW3_MAP_FR_MAISON_ABANDONNEE_T102I01 YW3_MAP_T102I01
#define YW3_MAP_FR_MAISON_ABANDONNEE_T102I02 YW3_MAP_T102I02
#define YW3_MAP_FR_MAISON_ABANDONNEE_T121I10 YW3_MAP_T121I10
#define YW3_MAP_FR_MAISON_A_L_ANCIENNE YW3_MAP_T231I05
#define YW3_MAP_FR_MAISON_BLASTERS YW3_MAP_T001I61
#define YW3_MAP_FR_MAISON_BLASTERS_1ER_SS YW3_MAP_T001I60
#define YW3_MAP_FR_MAISON_DES_ADAMS_1ER YW3_MAP_T101I02
#define YW3_MAP_FR_MAISON_DES_ADAMS_RDC YW3_MAP_T101I01
#define YW3_MAP_FR_MAISON_DES_BLAISE_1ER YW3_MAP_T103I02
#define YW3_MAP_FR_MAISON_DES_BLAISE_2E YW3_MAP_T103I03
#define YW3_MAP_FR_MAISON_DES_BLAISE_RDC YW3_MAP_T103I01
#define YW3_MAP_FR_MAISON_DES_BOYTE YW3_MAP_T401I13
#define YW3_MAP_FR_MAISON_DES_CELESTIN YW3_MAP_T106I11
#define YW3_MAP_FR_MAISON_DES_DESCARTES_1ER YW3_MAP_T106I02
#define YW3_MAP_FR_MAISON_DES_DESCARTES_RDC YW3_MAP_T106I01
#define YW3_MAP_FR_MAISON_DES_FORESTER_1ER YW3_MAP_T101I04
#define YW3_MAP_FR_MAISON_DES_FORESTER_RDC YW3_MAP_T101I03
#define YW3_MAP_FR_MAISON_DES_ROCH YW3_MAP_T106I05
#define YW3_MAP_FR_MAISON_DES_ROCHEBOIS YW3_MAP_T106I55
#define YW3_MAP_FR_MAISON_DE_GRAND_MERE YW3_MAP_T131I01
#define YW3_MAP_FR_MAISON_DE_LINE YW3_MAP_T106I10
#define YW3_MAP_FR_MAISON_DE_RONAN YW3_MAP_T101I10
#define YW3_MAP_FR_MAISON_DE_VERANE YW3_MAP_T103I10
#define YW3_MAP_FR_MAISON_D_AMELIE_1ER YW3_MAP_T106I09
#define YW3_MAP_FR_MAISON_D_AMELIE_RDC YW3_MAP_T106I07
#define YW3_MAP_FR_MAISON_M_LOISEAU_PIECE_PRINC YW3_MAP_T103I51
#define YW3_MAP_FR_MAISON_M_LOISEAU_PIECE_SECR YW3_MAP_T103I53
#define YW3_MAP_FR_MANGAMITIE YW3_MAP_T108I05
#define YW3_MAP_FR_MANOIR_BRUMEUX_T109D11 YW3_MAP_T109D11
#define YW3_MAP_FR_MANOIR_BRUMEUX_T109D13 YW3_MAP_T109D13
#define YW3_MAP_FR_MANOIR_CARDAMOM_HALL_DU_JUGEMENT YW3_MAP_T404D09
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_T404D19 YW3_MAP_T404D19
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_T404G00 YW3_MAP_T404G00
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_BIBLIOTHEQUE YW3_MAP_T404D17
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_COULOIR_DU_1ER YW3_MAP_T404D15
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_COULOIR_DU_RDC YW3_MAP_T404D05
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_CUISINES YW3_MAP_T404D11
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_HALL_D_ENTREE YW3_MAP_T404D03
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_SALLE_A_MANGER YW3_MAP_T404D07
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_SALLE_DE_BAIN YW3_MAP_T404D13
#define YW3_MAP_FR_MANOIR_DES_CARDAMOM_SOUS_SOL YW3_MAP_T404D01
#define YW3_MAP_FR_MARCHE_DU_HANGAR_N_3 YW3_MAP_T402I21
#define YW3_MAP_FR_MEGA_TOBOGGAN YW3_MAP_T102D03
#define YW3_MAP_FR_MEMOIRES_EN_BAZAR YW3_MAP_T101I35
#define YW3_MAP_FR_MIAM_BURGER YW3_MAP_T104I27
#define YW3_MAP_FR_MIROIR_DE_VERITE YW3_MAP_T100I21
#define YW3_MAP_FR_MONT_CERISE YW3_MAP_T100S21
#define YW3_MAP_FR_MONT_MULYMPE_ENTREE YW3_MAP_T581D06
#define YW3_MAP_FR_MONT_SYLVESTRE YW3_MAP_T102G00
#define YW3_MAP_FR_MUSEE_LAC_DES_COLOQUINTES_1ER YW3_MAP_T106D32
#define YW3_MAP_FR_MUSEE_LAC_DES_COLOQUINTES_RDC YW3_MAP_T106D31
#define YW3_MAP_FR_MUSEE_LAC_DES_COLOQ_CH_FORTE YW3_MAP_T106D33
#define YW3_MAP_FR_MUSPHINX_ENTREE YW3_MAP_T581D07
#define YW3_MAP_FR_NAVIRE_AUX_TRESORS_7_DIEUX_DE_LA_FORTUNE YW3_MAP_T001D49
#define YW3_MAP_FR_NEW_YORKAI YW3_MAP_T001G00
#define YW3_MAP_FR_NOS_AMIS_LES_JOUETS YW3_MAP_T105I29
#define YW3_MAP_FR_OCEAN YW3_MAP_T121I20
#define YW3_MAP_FR_OURCIVAL_T100S16 YW3_MAP_T100S16
#define YW3_MAP_FR_OURCIVAL_T131G00 YW3_MAP_T131G00
#define YW3_MAP_FR_PALAIS_ENMA YW3_MAP_T592O10
#define YW3_MAP_FR_PALAIS_ENMA_ENTREE YW3_MAP_T581D09
#define YW3_MAP_FR_PARC_DU_CHAMPIGNON YW3_MAP_T405D13
#define YW3_MAP_FR_PARC_DU_TEMPLE YW3_MAP_T100S14
#define YW3_MAP_FR_PARKING_DU_JARDIN_DES_LYS YW3_MAP_T106I51
#define YW3_MAP_FR_PARKING_LOUCHE YW3_MAP_T108D01
#define YW3_MAP_FR_PARKING_SOUTERRAIN_DE_GRANVAL YW3_MAP_T104D07
#define YW3_MAP_FR_PARVIS_DE_LA_GARE_OURCIVAL YW3_MAP_T132G00
#define YW3_MAP_FR_PASSAGE_DES_MATOUS YW3_MAP_T101D03
#define YW3_MAP_FR_PAVILLON_DE_L_AMBROISIE YW3_MAP_T001D46
#define YW3_MAP_FR_PAVILLON_DE_L_AMBROISIE_ENTREE YW3_MAP_T001D41
#define YW3_MAP_FR_PAVILLON_DU_SOLEIL YW3_MAP_T105I27
#define YW3_MAP_FR_PERCEE_MYSTERE_1RE_PIECE YW3_MAP_T402D41
#define YW3_MAP_FR_PERCEE_MYSTERE_2E_PIECE YW3_MAP_T402D42
#define YW3_MAP_FR_PERCEE_MYSTERE_3E_PIECE YW3_MAP_T402D43
#define YW3_MAP_FR_PERCEE_MYSTERE_4E_PIECE YW3_MAP_T402D44
#define YW3_MAP_FR_PETITE_RUE_CACHEE YW3_MAP_T103D03
#define YW3_MAP_FR_PIC_FLEURI YW3_MAP_T100S04
#define YW3_MAP_FR_PIECE_SUSPECTE_T401I03 YW3_MAP_T401I03
#define YW3_MAP_FR_PIECE_SUSPECTE_T490D01 YW3_MAP_T490D01
#define YW3_MAP_FR_PLACE_DE_LA_FORTUNE YW3_MAP_T100S07
#define YW3_MAP_FR_POINCRETE YW3_MAP_T100S10
#define YW3_MAP_FR_PONT_AZUR YW3_MAP_T100S08
#define YW3_MAP_FR_PORT_DE_PACANE YW3_MAP_T412G00
#define YW3_MAP_FR_POSTE_DE_L_HIRONDELLE YW3_MAP_T401I23
#define YW3_MAP_FR_PRE_AUX_SONGES YW3_MAP_T100S09
#define YW3_MAP_FR_PYRAMUDE_ENTREE YW3_MAP_T581D05
#define YW3_MAP_FR_QUARTIER_DES_BOUTIQUES YW3_MAP_T105G00
#define YW3_MAP_FR_QUIZ_MYSTERE_1RE_PIECE YW3_MAP_T402D36
#define YW3_MAP_FR_QUIZ_MYSTERE_2E_PIECE YW3_MAP_T402D37
#define YW3_MAP_FR_QUIZ_MYSTERE_3E_PIECE YW3_MAP_T402D38
#define YW3_MAP_FR_QUIZ_MYSTERE_SALLE_DE_CORRECTION YW3_MAP_T402D39
#define YW3_MAP_FR_RACCOURCI_VERS_L_ACADEMIE YW3_MAP_T104D01
#define YW3_MAP_FR_RAMEN_BISE_DU_NORD YW3_MAP_T105I23
#define YW3_MAP_FR_RELAIS_DES_CHASSEURS YW3_MAP_T411I05
#define YW3_MAP_FR_RELIQUE_RECULEE YW3_MAP_T400D11
#define YW3_MAP_FR_RESIDENCE_DE_LA_CORNICHE_6E YW3_MAP_T106I15
#define YW3_MAP_FR_RESIDENCE_DE_LA_CORNICHE_ENTREE YW3_MAP_T106I13
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_102 YW3_MAP_T105D11
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_103 YW3_MAP_T105D25
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_104 YW3_MAP_T105D12
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_201 YW3_MAP_T105D13
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_202 YW3_MAP_T105D23
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_204 YW3_MAP_T105D24
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_302 YW3_MAP_T105D27
#define YW3_MAP_FR_RESIDENCE_SERENITE_A_303 YW3_MAP_T105D14
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_101 YW3_MAP_T105D21
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_102 YW3_MAP_T105D20
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_202 YW3_MAP_T105D15
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_204 YW3_MAP_T105D16
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_301 YW3_MAP_T105D17
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_301_PASSE YW3_MAP_T105D33
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_302 YW3_MAP_T105D18
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_302_PASSE YW3_MAP_T105D34
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_303 YW3_MAP_T105D28
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_303_PASSE YW3_MAP_T105D35
#define YW3_MAP_FR_RESIDENCE_SERENITE_B_304_PASSE YW3_MAP_T105D36
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_102 YW3_MAP_T105D19
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_104 YW3_MAP_T105D22
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_201 YW3_MAP_T105D26
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_203 YW3_MAP_T105D29
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_204 YW3_MAP_T105D30
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_301 YW3_MAP_T105D31
#define YW3_MAP_FR_RESIDENCE_SERENITE_C_302 YW3_MAP_T105D32
#define YW3_MAP_FR_RIVE_DU_REQUIEM YW3_MAP_T109D25
#define YW3_MAP_FR_ROCHER_DE_FACE YW3_MAP_T131D03
#define YW3_MAP_FR_RUELLE_OBSCURE YW3_MAP_T101D01
#define YW3_MAP_FR_RUELLE_PRES_DE_LA_GARE YW3_MAP_T132D01
#define YW3_MAP_FR_RUE_DES_FLEURS_DE_GRANVAL YW3_MAP_T105I20
#define YW3_MAP_FR_RUINES_MYSTERIEUSES YW3_MAP_E312G080
#define YW3_MAP_FR_R_BRINDILLE_ELECTROP YW3_MAP_T100S02
#define YW3_MAP_FR_SALLE_CONCERT_NEXT_HARMIAOUNY_ENTREE YW3_MAP_T108I01
#define YW3_MAP_FR_SALLE_CONCERT_NEXT_HARMIAOUNY_SCENE YW3_MAP_T108I02
#define YW3_MAP_FR_SALLE_DES_TROPHEES YW3_MAP_T106I23
#define YW3_MAP_FR_SALLE_DE_CLASSE YW3_MAP_T109D21
#define YW3_MAP_FR_SALLE_DE_RECEPTION YW3_MAP_T501D01
#define YW3_MAP_FR_SALLE_DE_REUNION_DES_FLOTS_BLEUS YW3_MAP_T121I01
#define YW3_MAP_FR_SANCTUAIRE_DERRIERE_LA_CASCADE YW3_MAP_T102I21
#define YW3_MAP_FR_SANCTUAIRE_SOLITAIRE YW3_MAP_T400D15
#define YW3_MAP_FR_SANCTUAIRE_SUKIYAKI YW3_MAP_T001I71
#define YW3_MAP_FR_SAN_FANTASTICO_T100S12 YW3_MAP_T100S12
#define YW3_MAP_FR_SAN_FANTASTICO_T121G00 YW3_MAP_T121G00
#define YW3_MAP_FR_SENTIER_DE_RANDO_MONT_SYLV YW3_MAP_T102D01
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_ACCUEIL YW3_MAP_T001D23
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_AQUARIUM YW3_MAP_T001D39
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_ARENE YW3_MAP_T001D35
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_BUREAU_DU_PDG YW3_MAP_T001D25
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_CAFETERIA YW3_MAP_T001D37
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_CHAINE_D_ASSEMBLAGE YW3_MAP_T001D33
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_GALERIE_YO_KAI_WATCH YW3_MAP_T001D27
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_JARDIN YW3_MAP_T001D21
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_LABO YW3_MAP_T001D31
#define YW3_MAP_FR_SIEGE_DE_YOPPLE_SALLE_DE_REUNION YW3_MAP_T001D29
#define YW3_MAP_FR_SOMMET_DU_MONT_DE_L_OURS YW3_MAP_T131D05
#define YW3_MAP_FR_SOMMET_DU_MONT_SYLVESTRE YW3_MAP_T102D02
#define YW3_MAP_FR_SOURCES_CH_DE_GRANVAL_ACCUEIL YW3_MAP_T103I37
#define YW3_MAP_FR_SOURCES_CH_GRANVAL_FEMMES YW3_MAP_T103I39
#define YW3_MAP_FR_SOURCES_CH_GRANVAL_HOMMES YW3_MAP_T103I38
#define YW3_MAP_FR_STAR_BURGER YW3_MAP_T402I09
#define YW3_MAP_FR_STATUE_D_AMUBIS_ENTREE YW3_MAP_T581D04
#define YW3_MAP_FR_SUKIYAKI_SOMPTUEUX YW3_MAP_T104I55
#define YW3_MAP_FR_SUSHI_DU_PHENIX YW3_MAP_T001I57
#define YW3_MAP_FR_SUSHI_DU_SOLEIL_LEVANT YW3_MAP_T402I13
#define YW3_MAP_FR_SUSHI_GRANVAL YW3_MAP_T105I37
#define YW3_MAP_FR_TEMPETE_TEMPURA YW3_MAP_T105I39
#define YW3_MAP_FR_TEMPLE_DE_LA_VOIE_T103I31 YW3_MAP_T103I31
#define YW3_MAP_FR_TEMPLE_DE_LA_VOIE_T201I01 YW3_MAP_T201I01
#define YW3_MAP_FR_TEMPLE_DE_MUSIRIS_ENTREE YW3_MAP_T581D03
#define YW3_MAP_FR_TEMPURA_DE_LA_SERENITE YW3_MAP_T001I59
#define YW3_MAP_FR_TERRAIN_VAGUE YW3_MAP_T103D01
#define YW3_MAP_FR_TERRE_DE_LA_REVELATION YW3_MAP_T411D41
#define YW3_MAP_FR_TOCANTES_DE_TODD YW3_MAP_T403I03
#define YW3_MAP_FR_TOIT_DE_L_ECOLE_ELEMENTAIRE YW3_MAP_T101I58
#define YW3_MAP_FR_TOMBE_DU_ROI_PHARAMU_ENTREE YW3_MAP_T581D02
#define YW3_MAP_FR_TOP_SPOT YW3_MAP_T105I33
#define YW3_MAP_FR_TORTUE_PHOTOGRAPHIE YW3_MAP_T104I43
#define YW3_MAP_FR_TOUR_COMMERCE_GRANVAL_BUREAU_PDG YW3_MAP_T104D21
#define YW3_MAP_FR_TOUR_COMMERCE_GRANVAL_ESCALIER_OUEST YW3_MAP_T104D17
#define YW3_MAP_FR_TOUR_DE_COMMERCE_DE_GRANVAL_13E YW3_MAP_T104D13
#define YW3_MAP_FR_TOUR_DE_COMMERCE_GRANVAL_3E YW3_MAP_T104D11
#define YW3_MAP_FR_TOUR_DE_COMMERCE_GRANVAL_6E YW3_MAP_T104I53
#define YW3_MAP_FR_TOUR_DE_COMMERCE_GRANVAL_ESCALIER_EST YW3_MAP_T104D15
#define YW3_MAP_FR_TOUR_DE_COMMERCE_GRANVAL_RDC YW3_MAP_T104I51
#define YW3_MAP_FR_TOUR_DE_MUISE_ENTREE YW3_MAP_T581D08
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_1RE_EPREUVE YW3_MAP_T411D21
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_2E_EPREUVE YW3_MAP_T411D22
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_3E_EPREUVE YW3_MAP_T411D23
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_4E_EPREUVE YW3_MAP_T411D24
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_5E_EPREUVE YW3_MAP_T411D25
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_6E_EPREUVE YW3_MAP_T411D26
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_7E_EPREUVE YW3_MAP_T411D27
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_8E_EPREUVE YW3_MAP_T411D28
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_9E_EPREUVE YW3_MAP_T411D29
#define YW3_MAP_FR_TOUR_DU_KARMAGISTER_DERNIERE_EPREUVE YW3_MAP_T411D30
#define YW3_MAP_FR_TOUR_EXCELLENCE YW3_MAP_T107G00
#define YW3_MAP_FR_TOUR_EXCELLENCE_ASCENSEUR YW3_MAP_T107I02
#define YW3_MAP_FR_TOUR_EXCELLENCE_HALL_D_ACCUEIL YW3_MAP_T107I01
#define YW3_MAP_FR_TOUR_EXCELLENCE_POINT_D_OBSERVATION YW3_MAP_T107I03
#define YW3_MAP_FR_TOUR_MORLEONE_ACCUEIL YW3_MAP_T001D51
#define YW3_MAP_FR_TOUR_MORLEONE_ASCENSEUR YW3_MAP_T001D53
#define YW3_MAP_FR_TOUT_POUR_TOUS_DES_HAUTS YW3_MAP_T101I23
#define YW3_MAP_FR_TOUT_POUR_TOUS_DE_BETEL YW3_MAP_T402I01
#define YW3_MAP_FR_TOUT_POUR_TOUS_DE_LA_CORNICHE YW3_MAP_T106I21
#define YW3_MAP_FR_TOUT_POUR_TOUS_DU_CENTRE_VILLE YW3_MAP_T104I33
#define YW3_MAP_FR_TOUT_POUR_TOUS_DU_COTEAU YW3_MAP_T103I25
#define YW3_MAP_FR_TOUT_POUR_TOUS_DU_QUART_DES_BOUT YW3_MAP_T105I25
#define YW3_MAP_FR_TOUT_POUR_TOUS_D_ELECTROPOLIS YW3_MAP_T108I09
#define YW3_MAP_FR_TRAVAIL_MYSTERE_1RE_PIECE YW3_MAP_T402D31
#define YW3_MAP_FR_TRAVAIL_MYSTERE_2E_PIECE YW3_MAP_T402D32
#define YW3_MAP_FR_TRAVAIL_MYSTERE_3E_PIECE YW3_MAP_T402D33
#define YW3_MAP_FR_TROC_SAFARI YW3_MAP_T101I31
#define YW3_MAP_FR_TUNNEL_ABANDONNE_EST YW3_MAP_T102D32
#define YW3_MAP_FR_TUNNEL_ABANDONNE_OUEST YW3_MAP_T102D31
#define YW3_MAP_FR_TUNNEL_DES_ABYSSES YW3_MAP_T104I21
#define YW3_MAP_FR_TUNNEL_DE_LA_BUTTE_AUX_PRIERES_T103I33 YW3_MAP_T103I33
#define YW3_MAP_FR_TUNNEL_DE_LA_BUTTE_AUX_PRIERES_T201I20 YW3_MAP_T201I20
#define YW3_MAP_FR_UN_TEMPS_A_TEMPURA YW3_MAP_T403I13
#define YW3_MAP_FR_USA_MAISON_DES_ADAMS_1ER YW3_MAP_T401I02
#define YW3_MAP_FR_USA_MAISON_DES_ADAMS_RDC YW3_MAP_T401I01
#define YW3_MAP_FR_USA_MAISON_DES_FORESTER_1ER YW3_MAP_T401I08
#define YW3_MAP_FR_USA_MAISON_DES_FORESTER_RDC YW3_MAP_T401I07
#define YW3_MAP_FR_VALLEE_DU_MYSTERE YW3_MAP_T100S22
#define YW3_MAP_FR_VALLEE_DU_RODEO YW3_MAP_T411D00
#define YW3_MAP_FR_VALLEE_DU_RODEO_CANYON_DU_CONDOR YW3_MAP_T411D10
#define YW3_MAP_FR_VAL_GLOUTON YW3_MAP_T100S20
#define YW3_MAP_FR_VERROU_PERMU_ENTREE YW3_MAP_T581D01
#define YW3_MAP_FR_VERTEPLAINES YW3_MAP_T100S13
#define YW3_MAP_FR_VIEILLE_MAISON YW3_MAP_T403I07
#define YW3_MAP_FR_VIEUX_MANOIR_DEMEURE YW3_MAP_T103D31
#define YW3_MAP_FR_VIEUX_MANOIR_DEPENDANCE YW3_MAP_T103D33
#define YW3_MAP_FR_VIEUX_MANOIR_GRENIER_DEMEURE YW3_MAP_T103D35
#define YW3_MAP_FR_VIEUX_MANOIR_GRENIER_DEPENDANCE YW3_MAP_T103D36
#define YW3_MAP_FR_VILLA_ENMA YW3_MAP_T001I53
#define YW3_MAP_FR_YOPPLE_STORE YW3_MAP_T001I55
#define YW3_MAP_FR_YO_KAI_WORLD_ANTICHAMBRE YW3_MAP_T001D42

#endif // YW3_MAPS_H
