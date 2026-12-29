// yw3_yokai.h : Yo-kai et personnages du jeu (identifiant de chara_param, « paramètre »).
// Un même Yo-kai peut avoir plusieurs fiches (boss, version d'histoire...) : macros en double.
//   api->party_has(YW3_YOKAI_FR_JIBANYAN)
// Ne pas modifier à la main : régénérer avec data/scripts/gen_ids.py (il lit la ROM du joueur).
// Seuls des identifiants sont ici : les noms servent à écrire les macros, aucune donnée du jeu
// n'est copiée. Plusieurs entrées ont le même nom : leur macro finit alors par l'identifiant.

#ifndef YW3_YOKAI_H
#define YW3_YOKAI_H

#define YW3_YOKAI_FR_WHISPER                  0xb2af7993u /* Whisper */
#define YW3_YOKAI_FR_WHISPOCRATES             0xbcbc282bu /* Whispocrates */
#define YW3_YOKAI_FR_WOKO                     0x79f3aa36u /* Woko */
#define YW3_YOKAI_FR_WOKOKO                   0x7d7ed684u /* Wokoko */
#define YW3_YOKAI_FR_PAGNO                    0x6b4605d8u /* Pagno */
#define YW3_YOKAI_FR_ALFONCEO                 0x725d3499u /* Alfoncéo */
#define YW3_YOKAI_FR_PAPA_RESS                0xd3fa62bdu /* Papa Ress */
#define YW3_YOKAI_FR_RALBOUC                  0x4e2d5a04u /* Ralbouc */
#define YW3_YOKAI_FR_BASTATA                  0x57366b45u /* Bastata */
#define YW3_YOKAI_FR_SUMOCHI                  0xf6913d61u /* Sumochi */
#define YW3_YOKAI_FR_MOCHIMACHO               0xef8a0c20u /* Mochimacho */
#define YW3_YOKAI_FR_SUIMOCHE                 0xf21c41d3u /* Suimoche */
#define YW3_YOKAI_FR_TOUMOU                   0xe424928fu /* Toumou */
#define YW3_YOKAI_FR_LAMLAM_MOU               0x5c98f5eau /* Lamlam'mou */
#define YW3_YOKAI_FR_SAMOUMOURAI              0x4583c4abu /* Samoumouraï */
#define YW3_YOKAI_FR_BONNETO                  0x04fbe5bcu /* Bonneto */
#define YW3_YOKAI_FR_BENETO                   0x0076990eu /* Benêto */
#define YW3_YOKAI_FR_SABRI                    0xbc4782d9u /* Sabri */
#define YW3_YOKAI_FR_OROX                     0xa55cb398u /* Orox */
#define YW3_YOKAI_FR_SABRIQUET                0xb8cafe6bu /* Sabriquet */
#define YW3_YOKAI_FR_PADELOU                  0xfc2fe4e3u /* Padelou */
#define YW3_YOKAI_FR_HEAUMER                  0x44938386u /* Heaumer */
#define YW3_YOKAI_FR_BUSHIDOS                 0x56262c68u /* Bushidos */
#define YW3_YOKAI_FR_AMIRAL                   0x4f3d1d29u /* Âmiral */
#define YW3_YOKAI_FR_BUSHIDOUBLE              0x52ab50dau /* Bushidouble */
#define YW3_YOKAI_FR_FEULION                  0xee9a4b0du /* Feulion */
#define YW3_YOKAI_FR_VIBRILION                0xf7817a4cu /* Vibrilion */
#define YW3_YOKAI_FR_SIRO                     0xdcac298fu /* Siro */
#define YW3_YOKAI_FR_FAULION                  0xea1737bfu /* Faulion */
#define YW3_YOKAI_FR_SCATCHEUR                0x734d73b4u /* Scatcheur */
#define YW3_YOKAI_FR_CARICATCHEUR             0x77c00f06u /* Caricatcheur */
#define YW3_YOKAI_FR_SCARMOUCHE               0xcbf114d1u /* Scarmouche */
#define YW3_YOKAI_FR_SCARNAGE                 0xd2ea2590u /* Scarnage */
#define YW3_YOKAI_FR_BENKEI                   0xd944bb3fu /* Benkei */
#define YW3_YOKAI_FR_B3_NK1                   0xc05f8a7eu /* B3-NK1 */
#define YW3_YOKAI_FR_ZERBERKER                0x61f8dc5au /* Zerberker */
#define YW3_YOKAI_FR_FOUETAR                  0x78e3ed1bu /* Fouétar */
#define YW3_YOKAI_FR_ZEROBERKER               0x6575a0e8u /* Zéroberker */
#define YW3_YOKAI_FR_MORVOBEC                 0x399bcc0cu /* Morvobec */
#define YW3_YOKAI_FR_MATCHOU                  0x2080fd4du /* Matchou */
#define YW3_YOKAI_FR_ESPI                     0x8127ab69u /* Espi */
#define YW3_YOKAI_FR_ETASSIVILIA              0x983c9a28u /* Étassivilia */
#define YW3_YOKAI_FR_ESPIRE                   0x85aad7dbu /* Espire */
#define YW3_YOKAI_FR_CHAIPO                   0xbb8f9e33u /* Chaipô */
#define YW3_YOKAI_FR_GAGALURIN                0xa294af72u /* Gagalurin */
#define YW3_YOKAI_FR_CHAIPOVRAI               0xbf02e281u /* Chaipôvrai */
#define YW3_YOKAI_FR_MARRA                    0x0333f956u /* Marra */
#define YW3_YOKAI_FR_VIOLETTE                 0x1a28c817u /* Violette */
#define YW3_YOKAI_FR_SUSHIYAMA                0x118656b8u /* Sushiyama */
#define YW3_YOKAI_FR_KAPUNKI                  0x089d67f9u /* Kapunki */
#define YW3_YOKAI_FR_SOSIYAMA                 0x150b2a0au /* Sosiyama */
#define YW3_YOKAI_FR_CUPISTOL                 0xa93a31ddu /* Cupistol */
#define YW3_YOKAI_FR_DUPLISTOL                0xadb74d6fu /* Duplistol */
#define YW3_YOKAI_FR_DONJOUANT                0x34ed0964u /* Donjouant */
#define YW3_YOKAI_FR_NONJUAN                  0x2df63825u /* Nonjuan */
#define YW3_YOKAI_FR_TOUTOUIE                 0x8c516e01u /* Toutouïe */
#define YW3_YOKAI_FR_MEMETAL                  0x954a5f40u /* Mémétal */
#define YW3_YOKAI_FR_TOUTOUHIC                0x88dc12b3u /* Toutouhic */
#define YW3_YOKAI_FR_BABALANCE                0x9ee4c1efu /* Babalance */
#define YW3_YOKAI_FR_BAKU                     0x2658a68au /* Baku */
#define YW3_YOKAI_FR_TAPUR                    0x3f4397cbu /* Tapur */
#define YW3_YOKAI_FR_PADREZO                  0x7e3bb6dcu /* Padrézo */
#define YW3_YOKAI_FR_EMETTOR                  0xc687d1b9u /* Émettor */
#define YW3_YOKAI_FR_DYNAMO                   0xdf9ce0f8u /* Dynamo */
#define YW3_YOKAI_FR_TELEMIR                  0x86efb783u /* Télémir */
#define YW3_YOKAI_FR_NUIROIR                  0x9ff486c2u /* Nuiroir */
#define YW3_YOKAI_FR_HIBLUSION                0x3e53d0e6u /* Hiblusion */
#define YW3_YOKAI_FR_HIBROUILLE               0x2748e1a7u /* Hibrouille */
#define YW3_YOKAI_FR_HIBOURLING               0x0c65b264u /* Hibourling */
#define YW3_YOKAI_FR_HILLUSION                0x3adeac54u /* Hillusion */
#define YW3_YOKAI_FR_ANGELIK                  0x2ce67f08u /* Angélik */
#define YW3_YOKAI_FR_ANGEMELIK                0x286b03bau /* Angémélik */
#define YW3_YOKAI_FR_BLIZZARIA                0x945a186du /* Blizzaria */
#define YW3_YOKAI_FR_DAMONA                   0x8d41292cu /* Damona */
#define YW3_YOKAI_FR_KYUBI                    0x098d20d4u /* Kyubi */
#define YW3_YOKAI_FR_BARAKABO                 0x10961195u /* Barakabo */
#define YW3_YOKAI_FR_OBSKYURBI                0x3bbb4256u /* Obskyurbi */
#define YW3_YOKAI_FR_DARABAJOIE               0xb13147b1u /* Darabajoie */
#define YW3_YOKAI_FR_DARUMASTAR               0xa384e85fu /* Darumastar */
#define YW3_YOKAI_FR_GORUMA                   0xba9fd91eu /* Goruma */
#define YW3_YOKAI_FR_MALMIDAL                 0x1b388f3au /* Malmidal */
#define YW3_YOKAI_FR_ECCHINOSE                0x0223be7bu /* Écchinose */
#define YW3_YOKAI_FR_SQUARLETT                0x435b9f6cu /* Squarlett */
#define YW3_YOKAI_FR_STARLETT                 0x47d6e3deu /* Starlett */
#define YW3_YOKAI_FR_MARGOTH                  0xfbe7f809u /* Margoth */
#define YW3_YOKAI_FR_SQUELEBELLE              0xe2fcc948u /* Squelèbelle */
#define YW3_YOKAI_FR_NANPART                  0x34cf6b93u /* Nanpart */
#define YW3_YOKAI_FR_PASSPA                   0x8c730cf6u /* Passpa */
#define YW3_YOKAI_FR_GRANPART                 0x95683db7u /* Granpart */
#define YW3_YOKAI_FR_BOULAPIC                 0x9ec6a318u /* Boulapic */
#define YW3_YOKAI_FR_BOULDACIER               0x87dd9259u /* Bouldacier */
#define YW3_YOKAI_FR_HAUBER                   0x267ac47du /* Hauber */
#define YW3_YOKAI_FR_LAMA_LAYA                0xbbadfcc4u /* Lama Laya */
#define YW3_YOKAI_FR_ETNA_MAGMA               0xa2b6cd85u /* Etna Magma */
#define YW3_YOKAI_FR_COLEROPTERE              0x03119ba1u /* Coléroptère */
#define YW3_YOKAI_FR_CLONEROPTERE             0x079ce713u /* Clonéroptère */
#define YW3_YOKAI_FR_RHINOLIMIT               0x11a4344fu /* Rhinolimit */
#define YW3_YOKAI_FR_CORNIAQUE                0x08bf050eu /* Corniaque */
#define YW3_YOKAI_FR_CASTELIUS_I              0xa918532au /* Castelius I */
#define YW3_YOKAI_FR_CASTELIUS_III            0xb003626bu /* Castelius III */
#define YW3_YOKAI_FR_CASTELIUS_II             0x9b2e31a8u /* Castelius II */
#define YW3_YOKAI_FR_CASTELIUS_MAX            0x823500e9u /* Castelius Max */
#define YW3_YOKAI_FR_CASTILLUSIO_III          0xad952f98u /* Castillusio III */
#define YW3_YOKAI_FR_MISTERRE                 0xf17b437cu /* Misterre */
#define YW3_YOKAI_FR_RESSAK                   0xe860723du /* Ressak */
#define YW3_YOKAI_FR_CIGALOPIN                0x49c72419u /* Cigalopin */
#define YW3_YOKAI_FR_CIGACLOPIN               0x4d4a58abu /* Cigaclopin */
#define YW3_YOKAI_FR_CIGAILLARD               0x09af4223u /* Cigaillard */
#define YW3_YOKAI_FR_CIGAZOUILLE              0x10b47362u /* Cigazouille */
#define YW3_YOKAI_FR_FLAMENTE                 0xb1132546u /* Flamente */
#define YW3_YOKAI_FR_VOLIBRIUS                0xa8081407u /* Volibrius */
#define YW3_YOKAI_FR_VOLATRISTE               0x832547c4u /* Volatriste */
#define YW3_YOKAI_FR_FLAMENTEUR               0xb59e59f4u /* Flamenteur */
#define YW3_YOKAI_FR_JIBANYAN                 0xa3a68aa8u /* Jibanyan */
#define YW3_YOKAI_FR_JIPANYAN                 0xa72bf61au /* Jipanyan */
#define YW3_YOKAI_FR_JIBANYAN_S               0xac77b127u /* Jibanyan S */
#define YW3_YOKAI_FR_EPINYAN                  0x1b1aedcdu /* Épinyan */
#define YW3_YOKAI_FR_BANDINYAN                0x86cdd574u /* Bandinyan */
#define YW3_YOKAI_FR_ROBONYAN                 0x3e71b211u /* Robonyan */
#define YW3_YOKAI_FR_ORONYAN                  0x276a8350u /* Oronyan */
#define YW3_YOKAI_FR_DIAMANYAN                0x2cc41dffu /* Diamanyan */
#define YW3_YOKAI_FR_SAPHINYAN                0x35df2cbeu /* Saphinyan */
#define YW3_YOKAI_FR_EMERANYAN                0x1ef27f7du /* Émeranyan */
#define YW3_YOKAI_FR_RUBINYAN                 0x07e94e3cu /* Rubinyan */
#define YW3_YOKAI_FR_TOPANYAN                 0x48a8d8fbu /* Topanyan */
#define YW3_YOKAI_FR_KAPPACAP                 0x94787a9au /* Kappacap */
#define YW3_YOKAI_FR_KAPPACALC                0x90f50628u /* Kappacalc */
#define YW3_YOKAI_FR_APPAK                    0xcc1b6accu /* Appak */
#define YW3_YOKAI_FR_KAPPALOHA                0xd5005b8du /* Kappaloha */
#define YW3_YOKAI_FR_APPAKOTILLE              0xc896167eu /* Appakotille */
#define YW3_YOKAI_FR_KOMASAN                  0x74a70da9u /* Komasan */
#define YW3_YOKAI_FR_KOMAJIRO                 0x6dbc3ce8u /* Komajiro */
#define YW3_YOKAI_FR_KOMANSA                  0x702a711bu /* Komansa */
#define YW3_YOKAI_FR_KOMASAN_S                0x7b763626u /* Komasan S */
#define YW3_YOKAI_FR_KOMAJIRO_S               0x626d0767u /* Komajiro S */
#define YW3_YOKAI_FR_KOMAOUS                  0x4e0f38f3u /* Komaous */
#define YW3_YOKAI_FR_KOMISTIGRI               0x7c395a71u /* Komistigri */
#define YW3_YOKAI_FR_KOMAOUSTE                0x4a824441u /* Komaouste */
#define YW3_YOKAI_FR_BABABOU                  0xf6b35f96u /* Bababou */
#define YW3_YOKAI_FR_TOURNEBOUL               0xefa86ed7u /* Tourneboul */
#define YW3_YOKAI_FR_BLABLABOU                0xf23e2324u /* Blablabou */
#define YW3_YOKAI_FR_CHIHUAGLAGLA             0xe406f078u /* Chihuaglagla */
#define YW3_YOKAI_FR_FROAHUAHUA               0x5cba971du /* Froahuahua */
#define YW3_YOKAI_FR_CHO_CHO                  0x45a1a65cu /* Cho-cho */
#define YW3_YOKAI_FR_FAUHUAHUA                0x5837ebafu /* Fauhuahua */
#define YW3_YOKAI_FR_PACHYCOUL                0xc16dafa4u /* Pachycoul */
#define YW3_YOKAI_FR_PERSEVEFANT              0xd8769ee5u /* Persévéfant */
#define YW3_YOKAI_FR_DEDE                     0x79d1c8c1u /* Dédé */
#define YW3_YOKAI_FR_DEDESTIN                 0x60caf980u /* Dédestin */
#define YW3_YOKAI_FR_TENGU                    0x6b64672fu /* Tengu */
#define YW3_YOKAI_FR_TENGUROU                 0x727f566eu /* Tengurou */
#define YW3_YOKAI_FR_TENGUGUS                 0x6fe91b9du /* Tengugus */
#define YW3_YOKAI_FR_GRANPAPETI               0xd3d8004au /* Granpapéti */
#define YW3_YOKAI_FR_GRAINPERE                0xcac3310bu /* Grainpère */
#define YW3_YOKAI_FR_GRANPAPETIT              0xd7557cf8u /* Granpapetit */
#define YW3_YOKAI_FR_PUISSANFON               0x8bbb101cu /* Puissanfon */
#define YW3_YOKAI_FR_CORNIOT                  0x33077779u /* Corniot */
#define YW3_YOKAI_FR_ECORNIOT                 0x378a0bcbu /* Écorniot */
#define YW3_YOKAI_FR_BICORNIOT                0x736f1143u /* Bicorniot */
#define YW3_YOKAI_FR_CERBEBERT                0x6a742002u /* Cerbébert */
#define YW3_YOKAI_FR_ANGHIHIHILLE             0xcbd37626u /* Anghihihille */
#define YW3_YOKAI_FR_MEROUBADOUR              0xd2c84767u /* Méroubadour */
#define YW3_YOKAI_FR_URNACONDA                0xf9e514a4u /* Urnaconda */
#define YW3_YOKAI_FR_MEROUBALOUR              0xcf5e0a94u /* Méroubalour */
#define YW3_YOKAI_FR_PAPILTATION              0xd966d9c8u /* Papiltation */
#define YW3_YOKAI_FR_PAPILTENSION             0xc07de889u /* Papiltension */
#define YW3_YOKAI_FR_PAPILMITATION            0xddeba57au /* Papilmitation */
#define YW3_YOKAI_FR_HYPRAPILLON              0x61dabeadu /* Hyprapillon */
#define YW3_YOKAI_FR_VITAPILLON               0x78c18fecu /* Vitapillon */
#define YW3_YOKAI_FR_NORIPOP                  0xfc0d8614u /* Noripop */
#define YW3_YOKAI_FR_WAKAPOEIRA               0xe516b755u /* Wakapoeira */
#define YW3_YOKAI_FR_SALSALGA                 0xce3be496u /* Salsalga */
#define YW3_YOKAI_FR_WAKOPIRA                 0xf880faa6u /* Wakopira */
#define YW3_YOKAI_FR_PITOU                    0x44b1e171u /* Pitou */
#define YW3_YOKAI_FR_PIFLOU                   0x403c9dc3u /* Piflou */
#define YW3_YOKAI_FR_CHOUBIDOU                0x56044e9fu /* Choubidou */
#define YW3_YOKAI_FR_SATANDRE                 0x4f1f7fdeu /* Satandre */
#define YW3_YOKAI_FR_JOJOJOYEUX               0xeeb829fau /* Jojojoyeux */
#define YW3_YOKAI_FR_PARADOXA                 0xb6db39acu /* Paradoxa */
#define YW3_YOKAI_FR_POTAUMOROSE              0xafc008edu /* Potaumorose */
#define YW3_YOKAI_FR_RATATAM                  0x0e675ec9u /* Ratatam */
#define YW3_YOKAI_FR_SUPERNOEL                0x177c6f88u /* Supernoël */
#define YW3_YOKAI_FR_RATETAM                  0x0aea227bu /* Ratétam */
#define YW3_YOKAI_FR_TATA_AURA                0xf13f8692u /* Tata Aura */
#define YW3_YOKAI_FR_TATA_CALIN               0xe824b7d3u /* Tata Câlin */
#define YW3_YOKAI_FR_TONTONERRE               0x4983e1f7u /* Tontonerre */
#define YW3_YOKAI_FR_OMNITONTON               0x5098d0b6u /* Omnitonton */
#define YW3_YOKAI_FR_TONTONERRONE             0x4d0e9d45u /* Tontonerroné */
#define YW3_YOKAI_FR_TORTICO                  0x5b364e19u /* Tortico */
#define YW3_YOKAI_FR_TENDINO                  0xe38a297cu /* Tendino */
#define YW3_YOKAI_FR_CONTRACTO                0xfa91183du /* Contracto */
#define YW3_YOKAI_FR_NIHILISTIK               0x7e5d11c5u /* Nihilistik */
#define YW3_YOKAI_FR_SIMILISTIK               0x7ad06d77u /* Similistik */
#define YW3_YOKAI_FR_EMOUSSTIK                0xc6e176a0u /* Émousstik */
#define YW3_YOKAI_FR_GRATTOPTERE              0xdffa47e1u /* Grattoptère */
#define YW3_YOKAI_FR_EGARONI                  0xd454d94eu /* Égaroni */
#define YW3_YOKAI_FR_ONISOI                   0xcd4fe80fu /* Onisoi */
#define YW3_YOKAI_FR_CHIPERPIOU               0x6ce8be2bu /* Chiperpiou */
#define YW3_YOKAI_FR_PIOUBIDOU                0x75f38f6au /* Pioubidou */
#define YW3_YOKAI_FR_BLABLARA                 0x348bae7du /* Blablara */
#define YW3_YOKAI_FR_UMILIE                   0x2d909f3cu /* Umilie */
#define YW3_YOKAI_FR_LOUBARBARE               0x8c37c918u /* Loubarbare */
#define YW3_YOKAI_FR_LOUBARBANT               0x88bab5aau /* Loubarbant */
#define YW3_YOKAI_FR_RACAID                   0xcc5faf22u /* Racaïd */
#define YW3_YOKAI_FR_FREROSSE                 0xfe69cda0u /* Frérosse */
#define YW3_YOKAI_FR_NIMPEGASE                0x74e3c847u /* Nimpégase */
#define YW3_YOKAI_FR_HENNIMI                  0x6df8f906u /* Hennimi */
#define YW3_YOKAI_FR_NIMPOSTEUR               0x706eb4f5u /* Nimposteur */
#define YW3_YOKAI_FR_CENRIDION                0x665667a9u /* Cenridion */
#define YW3_YOKAI_FR_CENRIBETE                0x62db1b1bu /* Cenribête */
#define YW3_YOKAI_FR_JOUVENCIA                0xdeea00ccu /* Jouvencia */
#define YW3_YOKAI_FR_ETERNA                   0xc7f1318du /* Éterna */
#define YW3_YOKAI_FR_JOUTRANCIA               0xda677c7eu /* Joutrancia */
#define YW3_YOKAI_FR_PEGAZ                    0x433d3875u /* Pégaz */
#define YW3_YOKAI_FR_MEPHITO                  0x5a260934u /* Méphito */
#define YW3_YOKAI_FR_MISTERBIDE               0xfb815f10u /* Misterbide */
#define YW3_YOKAI_FR_FLOPITO                  0xe29a6e51u /* Flopito */
#define YW3_YOKAI_FR_COPITO                   0xff0c23a2u /* Copito */
#define YW3_YOKAI_FR_INSOMNELLE               0xe934f0feu /* Insomnelle */
#define YW3_YOKAI_FR_MORFEA                   0xf02fc1bfu /* Morféa */
#define YW3_YOKAI_FR_INSOMNULLE               0xedb98c4cu /* Insomnulle */
#define YW3_YOKAI_FR_MARCOGNITO               0x5188979bu /* Marcognito */
#define YW3_YOKAI_FR_NINJAMEVU                0x09eb87cdu /* Ninjamévu */
#define YW3_YOKAI_FR_NIHILO                   0x10f0b68cu /* Nihilo */
#define YW3_YOKAI_FR_HUMIDON                  0xb157e0a8u /* Humidon */
#define YW3_YOKAI_FR_FRYZEUR                  0xa84cd1e9u /* Fryzeur */
#define YW3_YOKAI_FR_HEMORHINO                0x8361822au /* Hémorhino */
#define YW3_YOKAI_FR_DELUJIEN                 0x47dbbffdu /* Délujien */
#define YW3_YOKAI_FR_KONGEL                   0x5ec08ebcu /* Kongel */
#define YW3_YOKAI_FR_LULUGUBRE                0xff67d898u /* Lulugubre */
#define YW3_YOKAI_FR_AMOIZ                    0xedd27776u /* Amoiz */
#define YW3_YOKAI_FR_PIKOR                    0xf4c94637u /* Pikor */
#define YW3_YOKAI_FR_CHAUVEKIPEUT             0x556e1013u /* Chauvekipeut */
#define YW3_YOKAI_FR_CHAUV_COUCOU             0xc8b928aau /* Chauv'coucou */
#define YW3_YOKAI_FR_VAMPILOC                 0xd1a219ebu /* Vampiloc */
#define YW3_YOKAI_FR_NOMONE                   0x70054fcfu /* Nomoné */
#define YW3_YOKAI_FR_NOPROBLEMO               0x691e7e8eu /* Noproblemo */
#define YW3_YOKAI_FR_FOSMONE                  0x7488337du /* Fosmoné */
#define YW3_YOKAI_FR_TENGUBRE                 0x62b0e021u /* Tengubre */
#define YW3_YOKAI_FR_BIBLIOTENGU              0x7babd160u /* Bibliotengu */
#define YW3_YOKAI_FR_BIBLISOTENGU             0x663d9c93u /* Biblisotengu */
#define YW3_YOKAI_FR_SUSPICIONI               0xda0c8744u /* Suspicioni */
#define YW3_YOKAI_FR_RAGIONI                  0xc317b605u /* Ragioni */
#define YW3_YOKAI_FR_CONTRARIONI              0xe83ae5c6u /* Contrarioni */
#define YW3_YOKAI_FR_TIMIDEMON                0x826f9712u /* Timidémon */
#define YW3_YOKAI_FR_IMITDEMON                0x86e2eba0u /* Imitdémon */
#define YW3_YOKAI_FR_BELZEL                   0x3ad3f077u /* Belzel */
#define YW3_YOKAI_FR_DENTE                    0x23c8c136u /* Dente */
#define YW3_YOKAI_FR_VENALDO                  0x7abb964du /* Vénaldo */
#define YW3_YOKAI_FR_MALTESSE                 0x63a0a70cu /* Maltesse */
#define YW3_YOKAI_FR_VENALDOS                 0x7e36eaffu /* Vénaldos */
#define YW3_YOKAI_FR_NOKO                     0xc207f128u /* Noko */
#define YW3_YOKAI_FR_PANDANOKO                0xdb1cc069u /* Pandanoko */
#define YW3_YOKAI_FR_MOKO                     0xc68a8d9au /* Moko */
#define YW3_YOKAI_FR_NENUNOKO                 0xd0b25ec6u /* Nénunoko */
#define YW3_YOKAI_FR_DRACOUNET                0x680e39a3u /* Dracounet */
#define YW3_YOKAI_FR_DRACOUNIET               0x6c834511u /* Dracouniet */
#define YW3_YOKAI_FR_SIRE_DRAGON              0xf5d9011au /* Sire Dragon */
#define YW3_YOKAI_FR_DRAGO                    0xecc2305bu /* Dragô */
#define YW3_YOKAI_FR_MURHAINE                 0x4d65667fu /* Murhaine */
#define YW3_YOKAI_FR_SAUMHONNI                0x5fd0c991u /* Saumhonni */
#define YW3_YOKAI_FR_VEXTURGEON               0x46cbf8d0u /* Vexturgeon */
#define YW3_YOKAI_FR_CROQUIN                  0xe76caef4u /* Croquin */
#define YW3_YOKAI_FR_INISQUALE                0xfe779fb5u /* Inisquale */
#define YW3_YOKAI_FR_ESCROQUIN                0xe3e1d246u /* Escroquin */
#define YW3_YOKAI_FR_CLAQUILLE                0xbf0fbea2u /* Claquille */
#define YW3_YOKAI_FR_COCPILLE                 0xa6148fe3u /* Cocpille */
#define YW3_YOKAI_FR_CALQUILLE                0xbb82c210u /* Calquille */
#define YW3_YOKAI_FR_JACQUASSEUR              0x07b3d9c7u /* Jacquasseur */
#define YW3_YOKAI_FR_BANANAR                  0x1ea8e886u /* Bananar */
#define YW3_YOKAI_FR_VIPETESEC                0x3d1bec9du /* Vipètesec */
#define YW3_YOKAI_FR_VIPAIRFLAY               0x2400dddcu /* Vipairflay */
#define YW3_YOKAI_FR_VIPERALE                 0x0f2d8e1fu /* Vipérâle */
#define YW3_YOKAI_FR_VIPERASEC                0x3996902fu /* Vipèrasec */
#define YW3_YOKAI_FR_OCTORGONE                0x85a78bf8u /* Octorgone */
#define YW3_YOKAI_FR_OCTORGOMBRE              0x9cbcbab9u /* Octorgombre */
#define YW3_YOKAI_FR_LUMINOCT                 0xb791e97au /* Luminoct */
#define YW3_YOKAI_FR_SHOGUNYAN                0x97122416u /* Shogunyan */
#define YW3_YOKAI_FR_KOMASHURA                0x2fae4373u /* Komashura */
#define YW3_YOKAI_FR_CABOTIN                  0xb2797bcau /* Cabotin */
#define YW3_YOKAI_FR_CAMAIEUL                 0x0ac51cafu /* Camaïeul */
#define YW3_YOKAI_FR_GORGOUILLE               0x1870b341u /* Gorgouille */
#define YW3_YOKAI_FR_ROUPILION                0xb8c7a248u /* Roupilion */
#define YW3_YOKAI_FR_SAMOUSSRAI               0xaa720da6u /* Samoussrai */
#define YW3_YOKAI_FR_TREPIGNO                 0x12ce6ac3u /* Trépigno */
#define YW3_YOKAI_FR_AGONIGIRI                0x8f19527au /* Agonigiri */
#define YW3_YOKAI_FR_SALE_DE_BAIN             0x37a5351fu /* Sale de bain */
#define YW3_YOKAI_FR_GALE_DE_BAIN             0x316ef7f4u /* Gale de bain */
#define YW3_YOKAI_FR_PALE_DE_BAIN             0x332849adu /* Pâle de bain */
#define YW3_YOKAI_FR_HOVERNYAN                0x25109af1u /* Hovernyan */
#define YW3_YOKAI_FR_HOVERNYAN_S              0x2ac1a17eu /* Hovernyan S */
#define YW3_YOKAI_FR_BOUH                     0x9dacfd94u /* Bouh */
#define YW3_YOKAI_FR_MABOUHL                  0x9b673f7fu /* Mabouhl */
#define YW3_YOKAI_FR_MOUHSS                   0x99218126u /* Mouhss */
#define YW3_YOKAI_FR_COACH_ANTONIC            0xc5cfedc2u /* Coach Antonic */
#define YW3_YOKAI_FR_RONIMPEC                 0x7d738aa7u /* Ronimpec */
#define YW3_YOKAI_FR_RUGIS                    0xb25b193du /* Rugis */
#define YW3_YOKAI_FR_ONIGIRIX                 0x0ae77e58u /* Onigirix */
#define YW3_YOKAI_FR_DEMOPHAGE                0x1852d1b6u /* Démophage */
#define YW3_YOKAI_FR_VAMPERIC                 0x0149e0f7u /* Vampéric */
#define YW3_YOKAI_FR_PLEURAPLUIE              0xa0eeb6d3u /* Pleurapluie */
#define YW3_YOKAI_FR_BRUMETTE                 0x3d398e6au /* Brumette */
#define YW3_YOKAI_FR_BRUMIETTE                0x39b4f2d8u /* Brumiette */
#define YW3_YOKAI_FR_TRODESOLE                0x8585e90fu /* Trodésolé */
#define YW3_YOKAI_FR_HUMAINEQUIN              0x973046e1u /* Humainequin */
#define YW3_YOKAI_FR_MYTHOVNI                 0x2f8c2184u /* Mythovni */
#define YW3_YOKAI_FR_MEMOGRE                  0x77ef31d2u /* Mémogre */
#define YW3_YOKAI_FR_BRUMELLA                 0xcf5356b7u /* Brumella */
#define YW3_YOKAI_FR_FUMELLA                  0xc998945cu /* Fumella */
#define YW3_YOKAI_FR_GROMMELLA                0xcbde2a05u /* Grommella */
#define YW3_YOKAI_FR_MAITRE_ODEN              0x8f3b308du /* Maître Oden */
#define YW3_YOKAI_FR_PARDOMINO                0x378757e8u /* Pardomino */
#define YW3_YOKAI_FR_TRIPTIC_TAC              0x2532f806u /* Triptic-tac */
#define YW3_YOKAI_FR_CHYMERE                  0x9d8e9f63u /* Chymère */
#define YW3_YOKAI_FR_CHYPER                   0x8495ae22u /* Chyper */
#define YW3_YOKAI_FR_POTACHE                  0x0059a7dau /* Potache */
#define YW3_YOKAI_FR_JALOUSERIZ               0xb8e5c0bfu /* Jalouseriz */
#define YW3_YOKAI_FR_SUINTHAN                 0xaa506f51u /* Suinthan */
#define YW3_YOKAI_FR_ANTONNERRE               0x12ec0834u /* Antonnerre */
#define YW3_YOKAI_FR_EGARE_DARE               0x4a8f1862u /* Égare-dare */
#define YW3_YOKAI_FR_CHIP_CHOPE               0xf2337f07u /* Chip-Chope */
#define YW3_YOKAI_FR_FANFANFARON              0xc89b4a5du /* Fanfanfaron */
#define YW3_YOKAI_FR_CHARIVARI                0x70272d38u /* Charivari */
#define YW3_YOKAI_FR_MILLYEUX                 0x629282d6u /* Millyeux */
#define YW3_YOKAI_FR_PRECYEUX                 0x7b89b397u /* Précyeux */
#define YW3_YOKAI_FR_FALLACYEUX               0x661ffe64u /* Fallacyeux */
#define YW3_YOKAI_FR_CARNANOVA                0xda2ee5b3u /* Carnanova */
#define YW3_YOKAI_FR_PARANTONN                0x47f9dd0au /* Parantonn */
#define YW3_YOKAI_FR_PACHYPIPI                0xff45ba6fu /* Pachypipi */
#define YW3_YOKAI_FR_CRAPOP                   0xedf01581u /* Crapop */
#define YW3_YOKAI_FR_GEEKO                    0xf4eb24c0u /* Geeko */
#define YW3_YOKAI_FR_OVIDE                    0x554c72e4u /* Ovide */
#define YW3_YOKAI_FR_FOVIDE                   0x51c10e56u /* Fovide */
#define YW3_YOKAI_FR_YOKOEIL                  0x0d2f62b2u /* Yokœil */
#define YW3_YOKAI_FR_MONOEIL                  0x09a21e00u /* Monœil */
#define YW3_YOKAI_FR_GAMBETH                  0xb59305d7u /* Gambeth */
#define YW3_YOKAI_FR_VITO                     0xf5fb63edu /* Vito */
#define YW3_YOKAI_FR_SABRUINE                 0x4d470488u /* Sabruine */
#define YW3_YOKAI_FR_TRAVIOLETTE              0x5ff2ab66u /* Traviolette */
#define YW3_YOKAI_FR_BAKUKU                   0xe74ecc03u /* Bakuku */
#define YW3_YOKAI_FR_FAUX_KAPPA               0x7a99f4bau /* Faux Kappa */
#define YW3_YOKAI_FR_KAPPADISSI               0x6382c5fbu /* Kappadissi */
#define YW3_YOKAI_FR_FOU_KAPPA                0x7c523651u /* Fou Kappa */
#define YW3_YOKAI_FR_DUPLIKAPPA               0x7e148808u /* Duplikappa */
#define YW3_YOKAI_FR_MAITRE_NYADA             0xc22593dfu /* Maître Nyada */
#define YW3_YOKAI_FR_PAPILLA                  0xd0903c31u /* Papilla */
#define YW3_YOKAI_FR_PARASOLAL                0x682c5b54u /* Parasolal */
#define YW3_YOKAI_FR_PARIASOLAL               0x6ee799bfu /* Pariasolal */
#define YW3_YOKAI_FR_PARAQUEDAL               0x6ca127e6u /* Paraquedal */
#define YW3_YOKAI_FR_FELIPAIX                 0x304f4b02u /* Felipaix */
#define YW3_YOKAI_FR_DON_CHAN                 0x88f32c67u /* DON-CHAN */
#define YW3_YOKAI_FR_METAUREAULOG             0x77abf43cu /* Métaureaulog */
#define YW3_YOKAI_FR_METAREAULOG              0x716036d7u /* Métaréaulog */
#define YW3_YOKAI_FR_MENTAUREAULOG            0x7326888eu /* Mentaureaulog */
#define YW3_YOKAI_FR_LULUTIN                  0xcf179359u /* Lulutin */
#define YW3_YOKAI_FR_FATALUTIN                0xc9dc51b2u /* Fatalutin */
#define YW3_YOKAI_FR_HALLUTIN                 0xcb9aefebu /* Hallutin */
#define YW3_YOKAI_FR_SABRILLE                 0xdda23cb7u /* Sabrille */
#define YW3_YOKAI_FR_ALGACARENA               0x651e5bd2u /* Algacarena */
#define YW3_YOKAI_FR_MME_PAPILLA              0xf8c9636bu /* Mme Papilla */
#define YW3_YOKAI_FR_M_FELIPAIX               0x4075040eu /* M. Felipaix */
#define YW3_YOKAI_FR_SCARASOL                 0x52c0abe0u /* Scarasol */
#define YW3_YOKAI_FR_GREGRIGRY                0xea7ccc85u /* Grégrigry */
#define YW3_YOKAI_FR_IVANUPIEDS               0xb21fdcd3u /* Ivanupieds */
#define YW3_YOKAI_FR_TAURACLE                 0x0aa3bbb6u /* Tauracle */
#define YW3_YOKAI_FR_KYRYN                    0x4acbdd8cu /* Kyryn */
#define YW3_YOKAI_FR_KYRYCORNE                0x53d0eccdu /* Kyrycorne */
#define YW3_YOKAI_FR_GASTONG                  0xf277bae9u /* Gastong */
#define YW3_YOKAI_FR_GAGASTONG                0xf6fac65bu /* Gagastong */
#define YW3_YOKAI_FR_COUCHTAR                 0xe0c21507u /* Couchtar */
#define YW3_YOKAI_FR_GLOUPS                   0x587e7262u /* Gloups */
#define YW3_YOKAI_FR_HERBERT                  0xc5a94adbu /* Herbert */
#define YW3_YOKAI_FR_HATILA                   0x7d152dbeu /* Hâtila */
#define YW3_YOKAI_FR_AMEDELEGUE               0x6fa08250u /* Amédélègue */
#define YW3_YOKAI_FR_COMTE_ZAPZAP             0xd71ce535u /* Comte Zapzap */
#define YW3_YOKAI_FR_TRIPTYK                  0x8f7ff563u /* Triptyk */
#define YW3_YOKAI_FR_SNOBEA                   0x37c39206u /* Snobéa */
#define YW3_YOKAI_FR_DRACUNYAN                0x8c876c58u /* Dracunyan */
#define YW3_YOKAI_FR_NOCTAMBILL               0x343b0b3du /* Noctambill */
#define YW3_YOKAI_FR_POTOFEU                  0x268ea4d3u /* Potofeu */
#define YW3_YOKAI_FR_POILUX                   0x9e32c3b6u /* Poilux */
#define YW3_YOKAI_FR_POULUX                   0x98f9015du /* Poulux */
#define YW3_YOKAI_FR_PERRUX                   0x9abfbf04u /* Perrux */
#define YW3_YOKAI_FR_NON_NON                  0x03e5fb0fu /* Non-non */
#define YW3_YOKAI_FR_PEPESBROUF               0xbb599c6au /* Pépésbrouf */
#define YW3_YOKAI_FR_ORNELLA                  0xa9ec3384u /* Ornella */
#define YW3_YOKAI_FR_ADOLFO_JETON             0x115054e1u /* Adolfo Jeton */
#define YW3_YOKAI_FR_RAPIAF                   0x493344b7u /* Rapiaf */
#define YW3_YOKAI_FR_CROCHO                   0xf18f23d2u /* Crocho */
#define YW3_YOKAI_FR_BABAROUF                 0xb1e745e8u /* Babarouf */
#define YW3_YOKAI_FR_POIL_EMILE               0x095b228du /* Poil-Émile */
#define YW3_YOKAI_FR_PALE_EMILE               0x0dd65e3fu /* Pâle-Émile */
#define YW3_YOKAI_FR_SORNELLA                 0x1bee8d63u /* Sornella */
#define YW3_YOKAI_FR_ARACHNUS                 0xa352ea06u /* Arachnus */
#define YW3_YOKAI_FR_ARACHNIA                 0xba49db47u /* Arachnia */
#define YW3_YOKAI_FR_TIMOURS                  0x3e85d2bfu /* Timours */
#define YW3_YOKAI_FR_CRAMPAUD                 0x8639b5dau /* Crampaud */
#define YW3_YOKAI_FR_MAUDIEUSE                0x948c1a34u /* Maudieuse */
#define YW3_YOKAI_FR_ZIKAFON                  0x2c307d51u /* Zikafon */
#define YW3_YOKAI_FR_YVANTOUSE                0x74536d07u /* Yvantouse */
#define YW3_YOKAI_FR_CARPITAINE               0xccef0a62u /* Carpitaine */
#define YW3_YOKAI_FR_SCOLTINE                 0xf6473f38u /* Scoltine */
#define YW3_YOKAI_FR_SIRENEE                  0x4efb585du /* Sirénée */
#define YW3_YOKAI_FR_SINISRENEE               0x48309ab6u /* Sinisrénée */
#define YW3_YOKAI_FR_SIRENIEE                 0x4a7624efu /* Siréniée */
#define YW3_YOKAI_FR_MLLE_COUCOU              0x5c4ef7b3u /* Mlle Coucou */
#define YW3_YOKAI_FR_MLLE_COURROUX            0x5a853558u /* Mlle Courroux */
#define YW3_YOKAI_FR_MLLE_PACOUCOUL           0x58c38b01u /* Mlle Pacoucoul */
#define YW3_YOKAI_FR_DRACONFUS                0xe4f290d6u /* Draconfus */
#define YW3_YOKAI_FR_SCOLERIQUE               0x7925a86fu /* Scolérique */
#define YW3_YOKAI_FR_ED_MEMOIRE               0xc199cf0au /* Ed Mémoire */
#define YW3_YOKAI_FR_JEREMYA                  0xd32c60e4u /* Jérémya */
#define YW3_YOKAI_FR_SIRENITE                 0x6b900781u /* Sirènité */
#define YW3_YOKAI_FR_SIREINE_MERE             0x728b36c0u /* Sireine-mère */
#define YW3_YOKAI_FR_DEBALLERINE              0x8b4f70b2u /* Déballerine */
#define YW3_YOKAI_FR_SAVANTARD                0xcb271688u /* Savantard */
#define YW3_YOKAI_FR_SLURPENT                 0x739b71edu /* Slurpent */
#define YW3_YOKAI_FR_MALCIBIADE               0x612ede03u /* Malcibiade */
#define YW3_YOKAI_FR_ANGUIGNE                 0xd992b966u /* Anguigne */
#define YW3_YOKAI_FR_FLAMBERT                 0x444581dfu /* Flambert */
#define YW3_YOKAI_FR_INJUSTIN                 0xfcf9e6bau /* Injustin */
#define YW3_YOKAI_FR_FIELIPPINE               0xee4c4954u /* Fielippine */
#define YW3_YOKAI_FR_CYRUSTRE                 0x56f02e31u /* Cyrustre */
#define YW3_YOKAI_FR_MAUDICKO                 0x0e933e67u /* Maudicko */
#define YW3_YOKAI_FR_RONEAN                   0xb62f5902u /* Ronéan */
#define YW3_YOKAI_FR_RALTESSE                 0x7907ca98u /* Raltesse */
#define YW3_YOKAI_FR_APELICAIN                0xc1bbadfdu /* Apélicain */
#define YW3_YOKAI_FR_DARKNYAN                 0xd30e0213u /* Darknyan */
#define YW3_YOKAI_FR_BUCHINYAN                0x6bb26576u /* Buchinyan */
#define YW3_YOKAI_FR_VALETINO                 0xf6655dcfu /* Valetino */
#define YW3_YOKAI_FR_ROBONYAN_F               0x4ed93aaau /* Robonyan F */
#define YW3_YOKAI_FR_SAILORNYAN               0x5c6c9544u /* Sailornyan */
#define YW3_YOKAI_FR_MASKONYAN                0xe4d0f221u /* Maskonyan */
#define YW3_YOKAI_FR_JIBAKOMA                 0xbcb3e277u /* Jibakoma */
#define YW3_YOKAI_FR_JETNYAN                  0x040f8512u /* Jetnyan */
#define YW3_YOKAI_FR_BOUCANYAN                0x4467e328u /* Boucanyan */
#define YW3_YOKAI_FR_NARINOS                  0x56d24cc6u /* Narinos */
#define YW3_YOKAI_FR_ULTRAMAX_N               0xcb05747fu /* Ultramax N */
#define YW3_YOKAI_FR_ULTRAMAX_K               0x73b9131au /* Ultramax K */
#define YW3_YOKAI_FR_GARGAROS                 0x03c799f8u /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS                  0xbb7bfe9du /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS                  0xa9ce5173u /* Orqanos */
#define YW3_YOKAI_FR_ROBOCAP                  0x861bd72du /* Robocap */
#define YW3_YOKAI_FR_ROBOKOMA                 0x94ae78c3u /* Robokoma */
#define YW3_YOKAI_FR_ROBOPAPETI               0x2c121fa6u /* Robopapéti */
#define YW3_YOKAI_FR_ROBOCORNIOT              0xb1c5271fu /* Robocorniot */
#define YW3_YOKAI_FR_ROBONOKO                 0x0979407au /* Robonoko */
#define YW3_YOKAI_FR_ROBODRACOU               0x1bccef94u /* Robodracou */
#define YW3_YOKAI_FR_MELONYAN                 0xa37088f1u /* Melonyan */
#define YW3_YOKAI_FR_ORANYAN                  0xba6bb9b0u /* Oranyan */
#define YW3_YOKAI_FR_KIWINYAN                 0x9146ea73u /* Kiwinyan */
#define YW3_YOKAI_FR_VIGNINYAN                0x885ddb32u /* Vigninyan */
#define YW3_YOKAI_FR_MARANYAN                 0xc71c4df5u /* Maranyan */
#define YW3_YOKAI_FR_PASTENYAN                0xde077cb4u /* Pastènyan */
#define YW3_YOKAI_FR_MELOBE                   0x293e3b85u /* Mélobê */
#define YW3_YOKAI_FR_GEIGNEAU                 0x3b8b946bu /* Geigneau */
#define YW3_YOKAI_FR_BON_HUIII                0x8337f30eu /* Bon-huiii */
#define YW3_YOKAI_FR_VERRASCIBLE              0x1ee0cbb7u /* Verrascible */
#define YW3_YOKAI_FR_PETIT_PANJA              0xa65cacd2u /* Petit panja */
#define YW3_YOKAI_FR_PANJA_SAN                0xb4e9033cu /* Panja-san */
#define YW3_YOKAI_FR_SAMUREN                  0x0c556459u /* Samuren */
#define YW3_YOKAI_FR_BARRAKEDA                0x5436740fu /* Barrakéda */
#define YW3_YOKAI_FR_POULPATOUCH              0xec8a136au /* Poulpatouch */
#define YW3_YOKAI_FR_POULPATER                0xace27550u /* Poulpater */
#define YW3_YOKAI_FR_AVALLEE                  0x145e1235u /* Avallée */
#define YW3_YOKAI_FR_MONT_MERCI               0x06ebbddbu /* Mont merci */
#define YW3_YOKAI_FR_SUMODON                  0xbe57dabeu /* Sumodon */
#define YW3_YOKAI_FR_SOUPOTORI                0x2380e207u /* Soupotori */
#define YW3_YOKAI_FR_PFFFUJI                  0x9b3c8562u /* Pfffuji */
#define YW3_YOKAI_FR_KRAKATOUAAAH             0x89892a8cu /* Krakatouaaah */
#define YW3_YOKAI_FR_LACANNE                  0x31354de9u /* Lacanne */
#define YW3_YOKAI_FR_CANASTELLE               0x69565dbfu /* Canastelle */
#define YW3_YOKAI_FR_MOMONYAN                 0xe1deb4f5u /* Momonyan */
#define YW3_YOKAI_FR_CHIONYAN                 0xf36b1b1bu /* Chionyan */
#define YW3_YOKAI_FR_CHIMPANYAN               0x4bd77c7eu /* Chimpanyan */
#define YW3_YOKAI_FR_FAISANYAN                0xd60044c7u /* Faisanyan */
#define YW3_YOKAI_FR_JIBANYAN_B               0x6ebc23a2u /* Jibanyan B */
#define YW3_YOKAI_FR_KOMASAN_B                0x7c098c4cu /* Komasan B */
#define YW3_YOKAI_FR_SIRE_NYANCELOT           0xc4b5eb29u /* Sire Nyancelot */
#define YW3_YOKAI_FR_MAGINYAN                 0x9cd6fb7fu /* Maginyan */
#define YW3_YOKAI_FR_ROUMINET                 0x246a9c1au /* Rouminet */
#define YW3_YOKAI_FR_USAPYON_B                0x9b1ee795u /* Usapyon B */
#define YW3_YOKAI_FR_MOD_EMPEREUR             0x89ab487bu /* Mod. Empereur */
#define YW3_YOKAI_FR_SEIGNEUR_ENMA            0x31172f1eu /* Seigneur Enma */
#define YW3_YOKAI_FR_SEIGNEUR_ENMA_30D54529   0x30d54529u /* Seigneur Enma */
#define YW3_YOKAI_FR_MOIYIHIN                 0xacc017a7u /* MoiYihin */
#define YW3_YOKAI_FR_ODYSSENYAN               0x147c70c2u /* Odyssényan */
#define YW3_YOKAI_FR_KINTARONYAN              0x06c9df2cu /* Kintaronyan */
#define YW3_YOKAI_FR_BISON_ANTONIC            0xbe75b849u /* Bison Antonic */
#define YW3_YOKAI_FR_POPCORNE                 0xe616a81fu /* Popcorne */
#define YW3_YOKAI_FR_EXTRABUKI                0x5eaacf7au /* Extrabuki */
#define YW3_YOKAI_FR_JIGANYAN                 0xa1f21721u /* Jiganyan */
#define YW3_YOKAI_FR_ALGA_SENSEI              0x194e7044u /* Alga Sensei */
#define YW3_YOKAI_FR_GROLOS                   0x0bfbdfaau /* Grolos */
#define YW3_YOKAI_FR_TREMPETTA                0xb347b8cfu /* Trempetta */
#define YW3_YOKAI_FR_SCINTINOKO               0x2e908076u /* Scintinoko */
#define YW3_YOKAI_FR_KOMAK                    0x962ce713u /* Komak */
#define YW3_YOKAI_FR_SUPRARACHNUS             0x849948fdu /* Suprarachnus */
#define YW3_YOKAI_FR_ZAZEL                    0x3c252f98u /* Zazel */
#define YW3_YOKAI_FR_JENIFLAIR                0xe262e820u /* Jeniflair */
#define YW3_YOKAI_FR_LOUPEPIN                 0xf0d747ceu /* Loupépin */
#define YW3_YOKAI_FR_ANTITAIE                 0x486b20abu /* Antitaie */
#define YW3_YOKAI_FR_EL_GALLARDO              0xd5bc1812u /* El Gallardo */
#define YW3_YOKAI_FR_CALIMEBALLE              0x6d007f77u /* Caliméballe */
#define YW3_YOKAI_FR_CALAMIBALLE              0x698d03c5u /* Calamiballe */
#define YW3_YOKAI_FR_RONAIN                   0x7fb5d099u /* Ronain */
#define YW3_YOKAI_FR_LESCAMPETTE              0xc709b7fcu /* Lescampette */
#define YW3_YOKAI_FR_BARBOKAI                 0x9f6aa7aau /* Barbokai */
#define YW3_YOKAI_FR_BARBRAKAI                0x9be7db18u /* Barbrakai */
#define YW3_YOKAI_FR_MOINON                   0x27d6c0cfu /* Moinon */
#define YW3_YOKAI_FR_LORD_ECIBEL              0x67bea6f5u /* Lord Écibel */
#define YW3_YOKAI_FR_DAGAMBERGE               0xdf02c190u /* Dagamberge */
#define YW3_YOKAI_FR_SHURIKENNY               0xcdb76e7eu /* Shurikenny */
#define YW3_YOKAI_FR_NUNCHUCKY                0xd4ac5f3fu /* Nunchucky */
#define YW3_YOKAI_FR_CHAGELLAN                0x750b091bu /* Chagellan */
#define YW3_YOKAI_FR_BATTANT                  0xe8dc31a2u /* Battant */
#define YW3_YOKAI_FR_XXL_DE_BAIN              0x506056c7u /* XXL de bain */
#define YW3_YOKAI_FR_GRAN_GALLARDO            0x42d5f929u /* Gran. Gallardo */
#define YW3_YOKAI_FR_SUPERFOUETAR             0xfa699e4cu /* Superfouétar */
#define YW3_YOKAI_FR_HOVER_CAO_CAO            0xa20a8e1au /* Hover. Cao Cao */
#define YW3_YOKAI_FR_BRADGUETTE               0x1ab6e97fu /* Bradguette */
#define YW3_YOKAI_FR_TOUTOURNEMAL             0x201edc25u /* Toutournemal */
#define YW3_YOKAI_FR_DUC_DELAFEUILLE          0x98a2bb40u /* Duc Delafeuille */
#define YW3_YOKAI_FR_CURRYEUX                 0x8a1714aeu /* Curryeux */
#define YW3_YOKAI_FR_BOULET_FRIT              0x32ab73cbu /* Boulet frit */
#define YW3_YOKAI_FR_BOULET_GRILLE            0x36260f79u /* Boulet grillé */
#define YW3_YOKAI_FR_EPIGERIEN                0xaf7c4b72u /* Épigerien */
#define YW3_YOKAI_FR_EPIGEPA                  0xabf137c0u /* Épigepa */
#define YW3_YOKAI_FR_STEUF                    0x17c02c17u /* Steuf */
#define YW3_YOKAI_FR_CRANEIDOSCOPE            0x057583f9u /* Crânéidoscope */
#define YW3_YOKAI_FR_WATTSON                  0xbdc9e49cu /* Wattson */
#define YW3_YOKAI_FR_PR_PLUMAGE               0xe5aaf4cau /* Pr Plumage */
#define YW3_YOKAI_FR_VOLROULO                 0x5d1693afu /* Volroulo */
#define YW3_YOKAI_FR_IMADJINN                 0x1d7ef595u /* Imadjinn */
#define YW3_YOKAI_FR_EDDYLAPID                0xa5c292f0u /* Eddylapid */
#define YW3_YOKAI_FR_EDDYLETTANTE             0xa14fee42u /* Eddylettante */
#define YW3_YOKAI_FR_FEUILDECHOU              0xb7773d1eu /* Feuildechou */
#define YW3_YOKAI_FR_CURRYOGI                 0x0fcb5a7bu /* Curryogi */
#define YW3_YOKAI_FR_T_ENERGISON              0x921c62c2u /* T. Energison */
#define YW3_YOKAI_FR_SODARTHA                 0x2aa005a7u /* Sodartha */
#define YW3_YOKAI_FR_MATA_HASE                0x3815aa49u /* Mata Hase */
#define YW3_YOKAI_FR_BLANCHE_HASE             0x210e9b08u /* Blanche Hase */
#define YW3_YOKAI_FR_CHAMEUHLLOW              0x80a9cd2cu /* Chameuhllow */
#define YW3_YOKAI_FR_PIETROS                  0xd8cadd7au /* Piètros */
#define YW3_YOKAI_FR_OTTO                     0x6076ba1fu /* Otto */
#define YW3_YOKAI_FR_BIG_O_MAX                0xaf5e2985u /* Big O'Max */
#define YW3_YOKAI_FR_BEURK_O_MAX              0xabd35537u /* Beurk O'Max */
#define YW3_YOKAI_FR_AXELERATOR               0x17e24ee0u /* Axelérator */
#define YW3_YOKAI_FR_NAVETERAN                0x0557e10eu /* Navétéran */
#define YW3_YOKAI_FR_POGORILLE                0xbdeb866bu /* Pogorille */
#define YW3_YOKAI_FR_MULANGEUR                0x203cbed2u /* Mulangeur */
#define YW3_YOKAI_FR_ANDRECUP                 0x9880d9b7u /* Andrécup */
#define YW3_YOKAI_FR_ZOZOPARLEUR              0x8a357659u /* Zozoparleur */
#define YW3_YOKAI_FR_BRICOLOS                 0x3289113cu /* Bricolos */
#define YW3_YOKAI_FR_SCIENTIFIBORG_Y          0x6aea016au /* Scientifiborg Y */
#define YW3_YOKAI_FR_DEPOTACHE                0xd256660fu /* Dépotache */
#define YW3_YOKAI_FR_ALOYAU_IER               0x923e0035u /* Aloyau Ier */
#define YW3_YOKAI_FR_DELOYAU_IER              0x96b37c87u /* Déloyau Ier */
#define YW3_YOKAI_FR_POT_AU_MEUH              0x2a826750u /* Pot-au-meuh */
#define YW3_YOKAI_FR_NAVIGARMATEUR            0x3837c8beu /* Navigarmateur */
#define YW3_YOKAI_FR_NAVIGAMATEUR             0x3cbab40cu /* Navigamateur */
#define YW3_YOKAI_FR_FLECHE_D_AZUR            0x808bafdbu /* Flèche d'azur */
#define YW3_YOKAI_FR_SQUALE_MASQUE            0x1d5c9762u /* Squale masqué */
#define YW3_YOKAI_FR_EL_SQUALADOR             0x0447a623u /* El Squalador */
#define YW3_YOKAI_FR_BAMBINCROYAB             0xa5e0f007u /* Bambincroyab. */
#define YW3_YOKAI_FR_VERTIPIOU                0xb7555fe9u /* Vertipiou */
#define YW3_YOKAI_FR_TATINMARRE               0x0fe9388cu /* Tatinmarre */
#define YW3_YOKAI_FR_ECLOPAIN                 0x578a28dau /* Éclopain */
#define YW3_YOKAI_FR_QUESACOURT               0xef364fbfu /* Quésacourt */
#define YW3_YOKAI_FR_FICHELINE                0xd59e7ae5u /* Ficheline */
#define YW3_YOKAI_FR_V_DE_GAMIAOU             0x6d221d80u /* V. de Gamiaou */
#define YW3_YOKAI_FR_ERZESTINE                0x7f97b26eu /* Erzestine */
#define YW3_YOKAI_FR_MOUFPETE                 0xc72bd50bu /* Moufpète */
#define YW3_YOKAI_FR_RATON_GLANDEUR           0x5afcedb2u /* Raton glandeur */
#define YW3_YOKAI_FR_ESPRESCHIOT              0xe2408ad7u /* Espreschiot */
#define YW3_YOKAI_FR_CAPPUCHIOT               0xe6cdf665u /* Cappuchiot */
#define YW3_YOKAI_FR_KAY_MANDEUSE             0xf0f52539u /* Kay Mandeuse */
#define YW3_YOKAI_FR_PAIN_SURPRISE            0x4849425cu /* Pain surprise */
#define YW3_YOKAI_FR_FORTUNE                  0x102a520au /* Fortuné */
#define YW3_YOKAI_FR_KOMA_SUN_CE              0xa896356fu /* Koma. Sun Ce */
#define YW3_YOKAI_FR_TENGURIGINAL             0xe8fe5355u /* Tenguriginal */
#define YW3_YOKAI_FR_ANGE_GARUDIEN            0xf1e56214u /* Ange garudien */
#define YW3_YOKAI_FR_BAMBINSUPP               0x50423430u /* Bambinsupp. */
#define YW3_YOKAI_FR_BAMBINFLAMM              0x49590571u /* Bambinflamm. */
#define YW3_YOKAI_FR_FAUSTILLE                0x42f79bdeu /* Faustille */
#define YW3_YOKAI_FR_BLEUN_DE_BAIN            0xfa4bfcbbu /* Bleun. de bain */
#define YW3_YOKAI_FR_BARBUCHERON              0x679cc402u /* Barbucheron */
#define YW3_YOKAI_FR_DOUBLE_CROCHE            0xdf20a367u /* Double croche */
#define YW3_YOKAI_FR_AFRONAUTE                0xcd950c89u /* Afronaute */
#define YW3_YOKAI_FR_CHARIVARIZ               0x75296becu /* Charivariz */
#define YW3_YOKAI_FR_OPTIMISS                 0x2d4a7bbau /* Optimiss */
#define YW3_YOKAI_FR_FOURCHELANGUE            0x95f61cdfu /* Fourchelangue */
#define YW3_YOKAI_FR_PAPANA_SPLIT             0x6aaec484u /* Papana Split */
#define YW3_YOKAI_FR_PAPANA_SPLEEN            0x6e23b836u /* Papana Spleen */
#define YW3_YOKAI_FR_MAUDESTIQUE              0xd212a3e1u /* Maudestique */
#define YW3_YOKAI_FR_PAPECOLO                 0xc0a70c0fu /* Papécolo */
#define YW3_YOKAI_FR_JAVABIEN                 0x781b6b6au /* Javabien */
#define YW3_YOKAI_FR_BENJIROUETTE             0xe5cc53d3u /* Benjirouette */
#define YW3_YOKAI_FR_FLUORENCE                0x5d7034b6u /* Fluorence */
#define YW3_YOKAI_FR_ANTOILETTE               0x4fc59b58u /* Antoilette */
#define YW3_YOKAI_FR_MAINTENDANTE             0xf779fc3du /* Maintendante */
#define YW3_YOKAI_FR_PAPY_CHARLES             0xaf1aec6bu /* Papy Charles */
#define YW3_YOKAI_FR_SURVOLT                  0x17a68b0eu /* Survolt */
#define YW3_YOKAI_FR_SUPERVOLT                0x0ebdba4fu /* Supervolt */
#define YW3_YOKAI_FR_CAMELIA                  0x57ceed34u /* Camélia */
#define YW3_YOKAI_FR_JIBAN_LIU_BEI            0xef728a51u /* Jiban. Liu Bei */
#define YW3_YOKAI_FR_ARBREZO                  0xfdc725bfu /* Arbrézo */
#define YW3_YOKAI_FR_AUBERCHOUINE             0x457b42dau /* Auberchouine */
#define YW3_YOKAI_FR_TIMOUCHAR                0xd8ac7a63u /* Timouchar */
#define YW3_YOKAI_FR_BAZARONIN                0x60101d06u /* Bazaronin */
#define YW3_YOKAI_FR_INDEXTER                 0x72a5b2e8u /* Indexter */
#define YW3_YOKAI_FR_USAPYON                  0xca19d58du /* Usapyon */
#define YW3_YOKAI_FR_USAPYON_BD1EE51B         0xbd1ee51bu /* Usapyon */
#define YW3_YOKAI_FR_USAPYON_D302E4CC         0xd302e4ccu /* Usapyon */
#define YW3_YOKAI_FR_USAPYON_F82FB70F         0xf82fb70fu /* Usapyon */
#define YW3_YOKAI_FR_USAPYON_E134864E         0xe134864eu /* Usapyon */
#define YW3_YOKAI_FR_USAPYON_AE751089         0xae751089u /* Usapyon */
#define YW3_YOKAI_FR_INTRUSAPYON              0xce94a93fu /* Intrusapyon */
#define YW3_YOKAI_FR_TETE_DE_LARD             0x927ac5dbu /* Tête de lard */
#define YW3_YOKAI_FR_FLAGESTE                 0x2ac6a2beu /* Flagesté */
#define YW3_YOKAI_FR_ESCROCORICO              0xdc4afdebu /* Escrocorico */
#define YW3_YOKAI_FR_ROCKY_BADBOYA            0x64f69a8eu /* Rocky Badboya */
#define YW3_YOKAI_FR_CHARLOGNARD              0x76433560u /* Charlognard */
#define YW3_YOKAI_FR_TUKAPPA                  0xceff5205u /* TuKappa */
#define YW3_YOKAI_FR_TUPAKAP                  0xca722eb7u /* TuPakap */
#define YW3_YOKAI_FR_PERSEPOIL                0x53286abcu /* Persépoil */
#define YW3_YOKAI_FR_ARBREZO_SOCIAL           0xeb940dd9u /* Arbrézo social */
#define YW3_YOKAI_FR_SINECUREUIL              0xf921a237u /* Sinécureuil */
#define YW3_YOKAI_FR_M_ORTHOGAFFE             0x419dc552u /* M. Orthogaffe */
#define YW3_YOKAI_FR_HACKSEL                  0x19fed504u /* Hacksel */
#define YW3_YOKAI_FR_DR_NEANT                 0xa142b261u /* Dr Néant */
#define YW3_YOKAI_FR_DR_CREPUSCULE            0xb8598320u /* Dr Crépuscule */
#define YW3_YOKAI_FR_ENTOUT_HATILA            0xe12ad45bu /* Entout' Hâtila */
#define YW3_YOKAI_FR_LES_FRERES_TOPLA         0x5996b33eu /* Les frères Topla */
#define YW3_YOKAI_FR_CRAVAT_EN                0x4b231cd0u /* Cravat'en */
#define YW3_YOKAI_FR_THEOPPORTUN              0xf39f7bb5u /* Théopportun */
#define YW3_YOKAI_FR_DESHIRLEY                0x6e48430cu /* Déshirley */
#define YW3_YOKAI_FR_MAINDECIS                0xd6f42469u /* Maindécis */
#define YW3_YOKAI_FR_CRASSIELLA               0xc4418b87u /* Crassiella */
#define YW3_YOKAI_FR_CRACRASSIELLA            0xc0ccf735u /* Cracrassiella */
#define YW3_YOKAI_FR_WERNER_AVIF              0x7cfdece2u /* Werner Avif */
#define YW3_YOKAI_FR_RENGAINAEL               0x249efcb4u /* Rengainaël */
#define YW3_YOKAI_FR_SEULIMANE                0x9c229bd1u /* Seulimane */
#define YW3_YOKAI_FR_MARACRAQUE               0xa68aae8bu /* Maracraque */
#define YW3_YOKAI_FR_TAI_BASSE                0x1e36c9eeu /* Taï basse */
#define YW3_YOKAI_FR_JAVAMAL                  0x0c836600u /* Javamal */
#define YW3_YOKAI_FR_KOEUD                    0xb43f0165u /* Kœud */
#define YW3_YOKAI_FR_MALOCOEUR                0x29e839dcu /* Malocœur */
#define YW3_YOKAI_FR_TRIOPPORTUN              0x91545eb9u /* Triopportun */
#define YW3_YOKAI_FR_HADESPOTE                0x83e1f157u /* Hadespote */
#define YW3_YOKAI_FR_JEAN_MECHEL              0x3b5d9632u /* Jean-Mèchel */
#define YW3_YOKAI_FR_ORIDJINN                 0x633e8664u /* Oridjinn */
#define YW3_YOKAI_FR_HORRIDJINN               0x7a25b725u /* Horridjinn */
#define YW3_YOKAI_FR_CARQUENTIN               0xdb82e101u /* Carquentin */
#define YW3_YOKAI_FR_OUTRANSSS                0x9bea873bu /* Outransss */
#define YW3_YOKAI_FR_OUTRECUIDANSSS           0x9f67fb89u /* Outrecuidansss */
#define YW3_YOKAI_FR_THEPACAP                 0x2356e05eu /* Thépacap */
#define YW3_YOKAI_FR_MARCEAUTERELLE           0x31e34fb0u /* Marceauterelle */
#define YW3_YOKAI_FR_ESCARCOOL                0x895f28d5u /* Escarcool */
#define YW3_YOKAI_FR_EBOBBY                   0x1488106cu /* Ébobby */
#define YW3_YOKAI_FR_EBOBARD                  0x10056cdeu /* Ébobard */
#define YW3_YOKAI_FR_TYRAGEDIE                0xac347709u /* Tyragédie */
#define YW3_YOKAI_FR_CEFASSLOPODE             0xbe81d8e7u /* Céfasslopode */
#define YW3_YOKAI_FR_BARBUZZ                  0x063dbf82u /* Barbuzz */
#define YW3_YOKAI_FR_CRIQUETIF                0x5e5eafd4u /* Criquetif */
#define YW3_YOKAI_FR_BOBDRUCHE                0xe6e2c8b1u /* Bobdruche */
#define YW3_YOKAI_FR_POULPULAIRE              0x29ca5b2bu /* Poulpulaire */
#define YW3_YOKAI_FR_MEDISANSSS               0x91763c4eu /* Médisansss */
#define YW3_YOKAI_FR_SOIDISANSS               0x95fb40fcu /* Soidisanss */
#define YW3_YOKAI_FR_POULPETARD               0x83c393a0u /* Poulpétard */
#define YW3_YOKAI_FR_AGRAISSEUR               0x3b7ff4c5u /* Agraisseur */
#define YW3_YOKAI_FR_CLIC_BULL                0xa6a8cc7cu /* Clic-bull */
#define YW3_YOKAI_FR_DIEGOISTE                0x1e14ab19u /* Diegoïste */
#define YW3_YOKAI_FR_CATASTROSAURE            0x0ca104f7u /* Catastrosaure */
#define YW3_YOKAI_FR_GODICHEZILLA             0x15ba35b6u /* Godichezilla */
#define YW3_YOKAI_FR_ENTRAINETTE              0xb41d6392u /* Entraînette */
#define YW3_YOKAI_FR_CORAILLINE               0xec7e73c4u /* Corailline */
#define YW3_YOKAI_FR_ASURA                    0x54c214a1u /* Asura */
#define YW3_YOKAI_FR_SAINCOPE                 0x14aa729bu /* Saincope */
#define YW3_YOKAI_FR_KOALANYAN                0xebb66f2eu /* Koalanyan */
#define YW3_YOKAI_FR_TERMINYANATOR            0x76615797u /* Terminyanator */
#define YW3_YOKAI_FR_USAP_ZHONGDA             0xcedd30f2u /* Usap. Zhongda */
#define YW3_YOKAI_FR_SUSHINYAN                0x96be20a4u /* Sushinyan */
#define YW3_YOKAI_FR_TEMPURASAN               0x2e0247c1u /* Tempurasan */
#define YW3_YOKAI_FR_DER_NYANMURAI            0xd6d6469eu /* Der. Nyanmuraï */
#define YW3_YOKAI_FR_PLATINOS                 0xc463e970u /* Platinos */
#define YW3_YOKAI_FR_KOMASTAR                 0x7cdf8e15u /* Komastar */
#define YW3_YOKAI_FR_BARATINA                 0xe108b6acu /* Baratina */
#define YW3_YOKAI_FR_INSTITOURS               0x59b4d1c9u /* Institours */
#define YW3_YOKAI_FR_ARISTOCORNIOT            0x4b017e27u /* Aristocorniot */
#define YW3_YOKAI_FR_PAPI_TALISTE             0xf3bd1942u /* Papi Taliste */
#define YW3_YOKAI_FR_MEGALOPAUL               0xabde0914u /* Mégalopaul */
#define YW3_YOKAI_FR_TOMNYAN                  0x13626e71u /* Tomnyan */
#define YW3_YOKAI_FR_KOMAVENTURIERS           0xec3ab62au /* Komaventuriers */
#define YW3_YOKAI_FR_SUPEROBONYAN             0x5486d14fu /* Superobonyan */
#define YW3_YOKAI_FR_OCTORBOT                 0x46337ea1u /* Octorbot */
#define YW3_YOKAI_FR_KYUBOT                   0xfe8f19c4u /* Kyubot */
#define YW3_YOKAI_FR_PAPIXXL                  0x6358217du /* PapiXXL */
#define YW3_YOKAI_FR_GRAFFAEL                 0xdbe44618u /* Graffaël */
#define YW3_YOKAI_FR_LIONGUISTE               0xc951e9f6u /* Lionguiste */
#define YW3_YOKAI_FR_TATARTELETTE             0x71ed8e93u /* Tatartelette */
#define YW3_YOKAI_FR_OTEMPOURMOA              0x298e9ec5u /* Otempourmoa */
#define YW3_YOKAI_FR_ATHLAITUE                0x9132f9a0u /* Athlaitue */
#define YW3_YOKAI_FR_CHOCOBANANAR             0xd15a9f9au /* Chocobananar */
#define YW3_YOKAI_FR_HALTELA                  0x69e6f8ffu /* Haltela */
#define YW3_YOKAI_FR_AILEXAGERE               0x7b535711u /* Ailexagère */
#define YW3_YOKAI_FR_CHOCOBO_NYAN             0xc3ef3074u /* Chocobo-nyan */
#define YW3_YOKAI_FR_MOG_NYAN                 0x5e3808cdu /* Mog-nyan */
#define YW3_YOKAI_FR_WOBBLENYAN               0xe6846fa8u /* Wobblenyan */
#define YW3_YOKAI_FR_WIBBLEKOMA               0xf431c046u /* Wibblekoma */
#define YW3_YOKAI_FR_JIBANYAN_T               0x14eeb775u /* Jibanyan T */
#define YW3_YOKAI_FR_KOMASAN_T                0xac52d010u /* Komasan T */
#define YW3_YOKAI_FR_ARAMIS_TAIRE             0xafaa492bu /* Aramis Taire */
#define YW3_YOKAI_FR_DIABLOTINE               0xbd1fe6c5u /* Diablotine */
#define YW3_YOKAI_FR_ROI_JIBANYAN             0x05a381a0u /* Roi Jibanyan */
#define YW3_YOKAI_FR_DAME_USAPYON             0x9874b919u /* Dame Usapyon */
#define YW3_YOKAI_FR_VALET_KOMASAN            0x20c8de7cu /* Valet Komasan */
#define YW3_YOKAI_FR_DIX_DE_KOMAJIRO          0x327d7192u /* Dix de Komajiro */
#define YW3_YOKAI_FR_AS_DE_NYAN               0x8ac116f7u /* As de nyan */
#define YW3_YOKAI_FR_JOSPER                   0xd2a206a1u /* Josper */
#define YW3_YOKAI_FR_BENZAITEN                0x92ca609bu /* Benzaiten */
#define YW3_YOKAI_FR_HOTEI                    0x807fcf75u /* Hotei */
#define YW3_YOKAI_FR_EBISU                    0x38c3a810u /* Ebisu */
#define YW3_YOKAI_FR_DAIKOKUTEN               0xa51490a9u /* Daikokuten */
#define YW3_YOKAI_FR_BISHAMONTEN              0x1da8f7ccu /* Bishamonten */
#define YW3_YOKAI_FR_JUROJIN                  0x0f1d5822u /* Jurojin */
#define YW3_YOKAI_FR_FUKUROKUJU               0xb7a13f47u /* Fukurokuju */
#define YW3_YOKAI_FR_AMB_CHARME               0x6dd67d2eu /* Amb. charme */
#define YW3_YOKAI_FR_SUPERNYAN                0xd56a1a4bu /* Supernyan */
#define YW3_YOKAI_FR_JUSTIC_KOMASQ            0xc7dfb5a5u /* Justic. komasq. */
#define YW3_YOKAI_FR_ROBONYAN_ULT             0x7f63d2c0u /* Robonyan ult. */
#define YW3_YOKAI_FR_TAUPE_MODELE             0xe2b4ea79u /* Taupe-modèle */
#define YW3_YOKAI_FR_W_KONGMING               0x5a088d1cu /* W. Kongming */
#define YW3_YOKAI_FR_ORQANOS_LU_BU            0x48bd22f2u /* Orqanos Lu Bu */
#define YW3_YOKAI_FR_TOFUPYON                 0xa86255c1u /* Tofupyon */
#define YW3_YOKAI_FR_GROVIDE                  0x10de32a4u /* Grovide */
#define YW3_YOKAI_FR_PROCRASTINOCCH           0x50b6549eu /* Procrastinocch. */
#define YW3_YOKAI_FR_MOQUA_GLACE              0xe80a33fbu /* Moqua glacé */
#define YW3_YOKAI_FR_FANTIMORE                0xfabf9c15u /* Fantimoré */
#define YW3_YOKAI_FR_YOGARATOI                0x4203fb70u /* Yogaratoi */
#define YW3_YOKAI_FR_TRECHERUBINE             0xdfd4c3c9u /* Trèchérubine */
#define YW3_YOKAI_FR_CEODIEUX                 0x6768a4acu /* Céodieux */
#define YW3_YOKAI_FR_GUILLOTIN                0x75dd0b42u /* Guillotin */
#define YW3_YOKAI_FR_COCO_BARJO               0xcd616c27u /* Coco Barjo */
#define YW3_YOKAI_FR_ENMA_L_ANCIEN            0x95027c71u /* Enma l'Ancien */
#define YW3_YOKAI_FR_ZAZEL_LE_BON             0x2dbe1b14u /* Zazel le bon */
#define YW3_YOKAI_FR_SGR_ENMA_2_0             0xe296888eu /* Sgr Enma 2.0 */
#define YW3_YOKAI_FR_SGR_ENMA_2_0_E354E2B9    0xe354e2b9u /* Sgr Enma 2.0 */
#define YW3_YOKAI_FR_SORCOPHAGE               0x5a2aefebu /* Sorcophage */
#define YW3_YOKAI_FR_S_TROMPELAMOR            0x489f4005u /* S. Trompelamor */
#define YW3_YOKAI_FR_PANDORE                  0xf0232760u /* Pandore */
#define YW3_YOKAI_FR_GENIE_DU_RIRE            0x6df41fd9u /* Génie du rire */
#define YW3_YOKAI_FR_BASTETNYAN               0xd54878bcu /* Bastetnyan */
#define YW3_YOKAI_FR_KOMANUBIS                0xc7fdd752u /* Komanubis */
#define YW3_YOKAI_FR_SOMNORACLE               0x7f41b037u /* Somnoracle */
#define YW3_YOKAI_FR_SHIVATENGUERRE           0x2722a061u /* Shivatenguerre */
#define YW3_YOKAI_FR_DOMNISCIAN               0x9f9ec704u /* Domniscian */
#define YW3_YOKAI_FR_DOMNISCIAN_2_0           0xdff6a13eu /* Domniscian 2.0 */
#define YW3_YOKAI_FR_ROI_POURKOIDON           0x20eabc8bu /* Roi Pourkoidon */
#define YW3_YOKAI_FR_DEADCOOL                 0x325f1365u /* Deadcool */
#define YW3_YOKAI_FR_OEUXCELLENCE             0x8ae37400u /* Œuxcellence */
#define YW3_YOKAI_FR_TRISTOS                  0x17344cb9u /* Tristos */
#define YW3_YOKAI_FR_MOMIGNORANTE             0xaf882bdcu /* Momignorante */
#define YW3_YOKAI_FR_ESCOFFREGRIFFE           0xbd3d8432u /* Escoffregriffe */
#define YW3_YOKAI_FR_NORMALINE                0x0581e357u /* Normaline */
#define YW3_YOKAI_FR_BLIZZIE                  0x9a4949d5u /* Blizzie */
#define YW3_YOKAI_FR_KJ                       0x73aea575u /* KJ */
#define YW3_YOKAI_FR_ENMA_SOLAIRE             0x1d8a953bu /* Enma solaire */
#define YW3_YOKAI_FR_ENMA_INFINI              0x0f3f3ad5u /* Enma infini */
#define YW3_YOKAI_FR_ENMA_FUNEBRE             0xb7835db0u /* Enma funèbre */
#define YW3_YOKAI_FR_CYMBALINE                0x2a546509u /* Cymbaline */
#define YW3_YOKAI_FR_GROMEL                   0x92e8026cu /* Gromel */
#define YW3_YOKAI_FR_VOCIFERO                 0x805dad82u /* Vociféro */
#define YW3_YOKAI_FR_GLAPIE                   0x38e1cae7u /* Glapie */
#define YW3_YOKAI_FR_TURBOSS                  0x6082dab1u /* Turboss */
#define YW3_YOKAI_FR_ALPINELLA                0xd83ebdd4u /* Alpinella */
#define YW3_YOKAI_FR_LUNATIO                  0x2766658fu /* Lunatio */
#define YW3_YOKAI_FR_AFFOLANTERNE             0x9fda02eau /* Affolanterne */
#define YW3_YOKAI_FR_MEUHLINDA                0x8d6fad04u /* Meuhlinda */
#define YW3_YOKAI_FR_HIIIVON                  0x35d3ca61u /* Hiiivon */
#define YW3_YOKAI_FR_M_SPIOCHE                0x5efcfbfeu /* M. Spioche */
#define YW3_YOKAI_FR_INDIANA_JAWS             0x4c495410u /* Indiana Jaws */
#define YW3_YOKAI_FR_ZOMBIGOUT                0xf4f53375u /* Zombigoût */
#define YW3_YOKAI_FR_NYANSES_II               0x69220bccu /* Nyansès II */
#define YW3_YOKAI_FR_NEFERTYRANNIE            0xd19e6ca9u /* Néfertyrannie */
#define YW3_YOKAI_FR_PHEMNISCIAN              0xc32bc347u /* Phémniscian */
#define YW3_YOKAI_FR_EL_DRAGONOR              0x7b97a422u /* El Dragonor */
#define YW3_YOKAI_FR_COCASSEPIED              0x23f4b474u /* Cocassepied */
#define YW3_YOKAI_FR_ORIGINYAN                0x2d1c4f3eu /* Originyan */
#define YW3_YOKAI_FR_EMPLOYE                  0x5674d2deu /* Employé */
#define YW3_YOKAI_FR_EMPL_VETERAN             0xf003d96au /* Empl. vétéran */
#define YW3_YOKAI_FR_ZOMBIE                   0x3062f43cu /* Zombie */
#define YW3_YOKAI_FR_KAY_MANDEUSE_18A78ECD    0x18a78ecdu /* Kay Mandeuse */
#define YW3_YOKAI_FR_MAFIAMILLE               0xe387ef89u /* Mafiamille */
#define YW3_YOKAI_FR_MAFIAMILLE_45F0E43D      0x45f0e43du /* Mafiamille */
#define YW3_YOKAI_FR_MAFIAMILLE_8057DAB3      0x8057dab3u /* Mafiamille */
#define YW3_YOKAI_FR_GRANPAPETI_756E58A1      0x756e58a1u /* Granpapéti */
#define YW3_YOKAI_FR_GRANPAPETI_FF88725E      0xff88725eu /* Granpapéti */
#define YW3_YOKAI_FR_GRANPAPETI_668123E4      0x668123e4u /* Granpapéti */
#define YW3_YOKAI_FR_EPIGERIEN_0B72911E       0x0b72911eu /* Épigerien */
#define YW3_YOKAI_FR_TIMOUCHAR_56188D48       0x56188d48u /* Timouchar */
#define YW3_YOKAI_FR_LIONGUISTE_34A0A03A      0x34a0a03au /* Lionguiste */
#define YW3_YOKAI_FR_ARBREZO_35C8B872         0x35c8b872u /* Arbrézo */
#define YW3_YOKAI_FR_YOPPLE_BOT               0x0ba3747du /* Yopple-bot */
#define YW3_YOKAI_FR_FEULION_1DB6F97F         0x1db6f97fu /* Feulion */
#define YW3_YOKAI_FR_TETE_DE_LARD_08B1B686    0x08b1b686u /* Tête de lard */
#define YW3_YOKAI_FR_ENMA_SOLAIRE_C4B68260    0xc4b68260u /* Enma solaire */
#define YW3_YOKAI_FR_ENMA_INFINI_B3285090     0xb3285090u /* Enma infini */
#define YW3_YOKAI_FR_ENMA_FUNEBRE_288D1CFF    0x288d1cffu /* Enma funèbre */
#define YW3_YOKAI_FR_FLECHE_D_AZUR_8149C5EC   0x8149c5ecu /* Flèche d'azur */
#define YW3_YOKAI_FR_GARGAROS_5D5E3DF3        0x5d5e3df3u /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS_E094513D         0xe094513du /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS_3D0288B8         0x3d0288b8u /* Orqanos */
#define YW3_YOKAI_FR_ZOMBIE_7A7E5789          0x7a7e5789u /* Zombie */
#define YW3_YOKAI_FR_NECRONYAN                0x39e15405u /* Nécronyan */
#define YW3_YOKAI_FR_NECRIBOU                 0xf86f8bc5u /* Nécribou */
#define YW3_YOKAI_FR_NECROCORNIOT             0xd1549e46u /* Nécrocorniot */
#define YW3_YOKAI_FR_NECROGNITO               0x10da4186u /* Nécrognito */
#define YW3_YOKAI_FR_NECROFOUETAR             0x89382787u /* Nécrofouétar */
#define YW3_YOKAI_FR_ZOMGAROS                 0x4379ee55u /* Zomgaros */
#define YW3_YOKAI_FR_NECRONYAN_0DE54B65       0x0de54b65u /* Nécronyan */
#define YW3_YOKAI_FR_NECROCORNIOT_E2D8EE85    0xe2d8ee85u /* Nécrocorniot */
#define YW3_YOKAI_FR_NECROFOUETAR_0EE3701A    0x0ee3701au /* Nécrofouétar */
#define YW3_YOKAI_FR_M_RONRONCHON             0x674ac65bu /* M. Ronronchon */
#define YW3_YOKAI_FR_LOUPEPIN_49C6FA21        0x49c6fa21u /* Loupépin */
#define YW3_YOKAI_FR_ORIGINYAN_8A82393E       0x8a82393eu /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_138B6884       0x138b6884u /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_648C5812       0x648c5812u /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_FAE8CDB1       0xfae8cdb1u /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_8DEFFD27       0x8deffd27u /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_14E6AC9D       0x14e6ac9du /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_63E19C0B       0x63e19c0bu /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_F35E819A       0xf35e819au /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_8459B10C       0x8459b10cu /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_353040B3       0x353040b3u /* Originyan */
#define YW3_YOKAI_FR_ORIGINYAN_42377025       0x42377025u /* Originyan */
#define YW3_YOKAI_FR_GARGAROS_7C383EFF        0x7c383effu /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS_45B5023A         0x45b5023au /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS_52CE1679         0x52ce1679u /* Orqanos */
#define YW3_YOKAI_FR_ORQANOS_270D767E         0x270d767eu /* Orqanos */
#define YW3_YOKAI_FR_SUPERMANAGER             0xffe1b88au /* Supermanager */
#define YW3_YOKAI_FR_ZOMBIE_ED541764          0xed541764u /* Zombie */
#define YW3_YOKAI_FR_BIDOCHE                  0x55e87001u /* Bidoche */
#define YW3_YOKAI_FR_LAFEMMEE                 0xc83f48b8u /* Lafemmée */
#define YW3_YOKAI_FR_SUPERMANAGER_29F2E7C0    0x29f2e7c0u /* Supermanager */
#define YW3_YOKAI_FR_ZOMBIE_AF66956E          0xaf66956eu /* Zombie */
#define YW3_YOKAI_FR_BIDOCHE_643A46CB         0x643a46cbu /* Bidoche */
#define YW3_YOKAI_FR_FATRACTEUR               0xc281913au /* Fatracteur */
#define YW3_YOKAI_FR_FATRACTEUR_8F85EC74      0x8f85ec74u /* Fatracteur */
#define YW3_YOKAI_FR_FATRACTEUR_168CBDCE      0x168cbdceu /* Fatracteur */
#define YW3_YOKAI_FR_FATRACTEUR_618B8D58      0x618b8d58u /* Fatracteur */
#define YW3_YOKAI_FR_FATRACTEUR_FFEF18FB      0xffef18fbu /* Fatracteur */
#define YW3_YOKAI_FR_FATRACTEUR_88E8286D      0x88e8286du /* Fatracteur */
#define YW3_YOKAI_FR_MARM_EN_SERIE            0x3d69ec21u /* Marm. en série */
#define YW3_YOKAI_FR_MARM_EN_SERIE_0807D587   0x0807d587u /* Marm. en série */
#define YW3_YOKAI_FR_MARM_EN_SERIE_910E843D   0x910e843du /* Marm. en série */
#define YW3_YOKAI_FR_MARM_EN_SERIE_E609B4AB   0xe609b4abu /* Marm. en série */
#define YW3_YOKAI_FR_MARM_EN_SERIE_786D2108   0x786d2108u /* Marm. en série */
#define YW3_YOKAI_FR_SAM                      0x2fdc43cfu /* Sam */
#define YW3_YOKAI_FR_SAM_8E93A729             0x8e93a729u /* Sam */
#define YW3_YOKAI_FR_SAM_179AF693             0x179af693u /* Sam */
#define YW3_YOKAI_FR_SAM_609DC605             0x609dc605u /* Sam */
#define YW3_YOKAI_FR_SAM_FEF953A6             0xfef953a6u /* Sam */
#define YW3_YOKAI_FR_VOLTEFACE                0x5910d32cu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_89D78E72       0x89d78e72u /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_10DEDFC8       0x10dedfc8u /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_67D9EF5E       0x67d9ef5eu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_F9BD7AFD       0xf9bd7afdu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_8EBA4A6B       0x8eba4a6bu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_92C6B334       0x92c6b334u /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_A2FADDB1       0xa2faddb1u /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_3BF38C0B       0x3bf38c0bu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_4CF4BC9D       0x4cf4bc9du /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_D290293E       0xd290293eu /* Volteface */
#define YW3_YOKAI_FR_VOLTEFACE_A59719A8       0xa59719a8u /* Volteface */
#define YW3_YOKAI_FR_DIDGEAI                  0x6470fa9cu /* Didgeai */
#define YW3_YOKAI_FR_GRANDE_BOITE             0x76c55572u /* Grande boîte */
#define YW3_YOKAI_FR_TIT_BOITE                0xce793217u /* Tit'boîte */
#define YW3_YOKAI_FR_DR_JOBARD                0x50c45422u /* Dr Jobard */
#define YW3_YOKAI_FR_DR_JOBARD_E690D057       0xe690d057u /* Dr Jobard */
#define YW3_YOKAI_FR_DR_JOBARD_7F9981ED       0x7f9981edu /* Dr Jobard */
#define YW3_YOKAI_FR_MEGANYAN                 0x23d0804cu /* Méganyan */
#define YW3_YOKAI_FR_AGENT_X                  0x97944404u /* Agent X */
#define YW3_YOKAI_FR_AGENT_RIXE               0xbe6df6e9u /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_X_38F98447         0x38f98447u /* Agent X */
#define YW3_YOKAI_FR_AGENT_RIXE_506397C5      0x506397c5u /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_X_A1F0D5FD         0xa1f0d5fdu /* Agent X */
#define YW3_YOKAI_FR_AGENT_RIXE_B90032F0      0xb90032f0u /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_8521EBEA      0x8521ebeau /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_C96AC67F      0xc96ac67fu /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_2764A753      0x2764a753u /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_CE070266      0xce070266u /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_2009634A      0x2009634au /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_570E53DC      0x570e53dcu /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_C7B14E4D      0xc7b14e4du /* Agent Rixe */
#define YW3_YOKAI_FR_AGENT_RIXE_B0B67EDB      0xb0b67edbu /* Agent Rixe */
#define YW3_YOKAI_FR_RODIN                    0x4e7d384fu /* Rôdin */
#define YW3_YOKAI_FR_DOMNISCIAN_7AC996F1      0x7ac996f1u /* Domniscian */
#define YW3_YOKAI_FR_EMPLOYE_687C391F         0x687c391fu /* Employé */
#define YW3_YOKAI_FR_EMPL_VETERAN_D0C05E7A    0xd0c05e7au /* Empl. vétéran */
#define YW3_YOKAI_FR_JIBANYAN_8110D505        0x8110d505u /* Jibanyan */
#define YW3_YOKAI_FR_TOUTOUIE_07ADA3B5        0x07ada3b5u /* Toutouïe */
#define YW3_YOKAI_FR_CORNIOT_E872F0DB         0xe872f0dbu /* Corniot */
#define YW3_YOKAI_FR_GORGOUILLE_A7C2F971      0xa7c2f971u /* Gorgouille */
#define YW3_YOKAI_FR_THIBONIMENTEUR           0xb841c25au /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_181AFD5D  0x181afd5du /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_8113ACE7  0x8113ace7u /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_F6149C71  0xf6149c71u /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_687009D2  0x687009d2u /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_1F773944  0x1f773944u /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_867E68FE  0x867e68feu /* Thibonimenteur */
#define YW3_YOKAI_FR_THIBONIMENTEUR_F1795868  0xf1795868u /* Thibonimenteur */
#define YW3_YOKAI_FR_YOPPLE_BOT_0A611E4A      0x0a611e4au /* Yopple-bot */
#define YW3_YOKAI_FR_YOPPLE_BOT_DDBDC3D3      0xddbdc3d3u /* Yopple-bot */
#define YW3_YOKAI_FR_YOPPLE_BOT_44B49269      0x44b49269u /* Yopple-bot */
#define YW3_YOKAI_FR_NO_BOT                   0x137a2f0bu /* No-bot */
#define YW3_YOKAI_FR_DODOROTHEE               0x4dc1649au /* Dodorothée */
#define YW3_YOKAI_FR_DODOROTHEE_EC55D94E      0xec55d94eu /* Dodorothée */
#define YW3_YOKAI_FR_DODOROTHEE_755C88F4      0x755c88f4u /* Dodorothée */
#define YW3_YOKAI_FR_DODOROTHEE_025BB862      0x025bb862u /* Dodorothée */
#define YW3_YOKAI_FR_DODOROTHEE_9C3F2DC1      0x9c3f2dc1u /* Dodorothée */
#define YW3_YOKAI_FR_DODOROTHEE_EB381D57      0xeb381d57u /* Dodorothée */
#define YW3_YOKAI_FR_MINUSTREL                0x70a14d2au /* Minustrel */
#define YW3_YOKAI_FR_MINUSTREL_4A22D2FA       0x4a22d2fau /* Minustrel */
#define YW3_YOKAI_FR_MINUSTREL_D32B8340       0xd32b8340u /* Minustrel */
#define YW3_YOKAI_FR_MINUSTREL_A42CB3D6       0xa42cb3d6u /* Minustrel */
#define YW3_YOKAI_FR_MAGNUSTREL               0x69ba7c6bu /* Magnustrel */
#define YW3_YOKAI_FR_KING_KESKLER             0xf2f1dafbu /* King Keskler */
#define YW3_YOKAI_FR_KING_KESKLER_BC6AA213    0xbc6aa213u /* King Keskler */
#define YW3_YOKAI_FR_KING_KESKLER_2563F3A9    0x2563f3a9u /* King Keskler */
#define YW3_YOKAI_FR_KING_KESKLER_5264C33F    0x5264c33fu /* King Keskler */
#define YW3_YOKAI_FR_DON_MORLEONE             0xcf91f34bu /* Don Morleone */
#define YW3_YOKAI_FR_MAFIAMILLE_5115E3B3      0x5115e3b3u /* Mafiamille */
#define YW3_YOKAI_FR_MAFIAMILLE_466EF7F0      0x466ef7f0u /* Mafiamille */
#define YW3_YOKAI_FR_MAFIAMILLE_220F9A39      0x220f9a39u /* Mafiamille */
#define YW3_YOKAI_FR_DON_MORLEONE_6ACE40C1    0x6ace40c1u /* Don Morleone */
#define YW3_YOKAI_FR_DON_SPIRATION            0x09dd429fu /* Don Spiration */
#define YW3_YOKAI_FR_DON_SPIRATION_432FECEA   0x432feceau /* Don Spiration */
#define YW3_YOKAI_FR_KARMAGISTER              0x34bd6b2fu /* Karmagister */
#define YW3_YOKAI_FR_ORQEOPHYTE               0x8ce7d82eu /* Orqéophyte */
#define YW3_YOKAI_FR_ORQEOPHYTE_AE2B8C73      0xae2b8c73u /* Orqéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE              0x400be26du /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_B4B7A7C2     0xb4b7a7c2u /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_2DBEF678     0x2dbef678u /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_5AB9C6EE     0x5ab9c6eeu /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_C4DD534D     0xc4dd534du /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_B3DA63DB     0xb3da63dbu /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_2A7AD451     0x2a7ad451u /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_9F9AF401     0x9f9af401u /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_0693A5BB     0x0693a5bbu /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_7194952D     0x7194952du /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_EFF0008E     0xeff0008eu /* Voltéophyte */
#define YW3_YOKAI_FR_VOLTEOPHYTE_98F73018     0x98f73018u /* Voltéophyte */
#define YW3_YOKAI_FR_DIDGEOPHYTE              0x7d6bcbddu /* Didgéophyte */
#define YW3_YOKAI_FR_GRANDE_BOITE_6FDE6433    0x6fde6433u /* Grande boîte */
#define YW3_YOKAI_FR_TIT_BOITE_D7620356       0xd7620356u /* Tit'boîte */
#define YW3_YOKAI_FR_TORNADOCULAIRE           0x4ce1f58au /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_219F69ED  0x219f69edu /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_B8963857  0xb8963857u /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_445DDF5A  0x445ddf5au /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_DD548EE0  0xdd548ee0u /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_5D46EE1B  0x5d46ee1bu /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_C44FBFA1  0xc44fbfa1u /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_766BBDD8  0x766bbdd8u /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_EF62EC62  0xef62ec62u /* Tornadoculaire */
#define YW3_YOKAI_FR_TORNADOCULAIRE_5E545A64  0x5e545a64u /* Tornadoculaire */
#define YW3_YOKAI_FR_ZOMGAROS_66F4822B        0x66f4822bu /* Zomgaros */
#define YW3_YOKAI_FR_BOUCANOS                 0x6e182147u /* Boucanos */
#define YW3_YOKAI_FR_BOUCANOS_BF96A83F        0xbf96a83fu /* Boucanos */
#define YW3_YOKAI_FR_MORQUIS                  0x869db73fu /* Morquis */
#define YW3_YOKAI_FR_TENORQUE                 0xbbfd9e8fu /* Ténorque */
#define YW3_YOKAI_FR_DOMNISCIAN_2_0_63D2A7B0  0x63d2a7b0u /* Domniscian 2.0 */
#define YW3_YOKAI_FR_EMPLOYE_3C5384C8         0x3c5384c8u /* Employé */
#define YW3_YOKAI_FR_EMPL_VETERAN_A7F6C8A7    0xa7f6c8a7u /* Empl. vétéran */
#define YW3_YOKAI_FR_JIBANYAN_DC9DE8C8        0xdc9de8c8u /* Jibanyan */
#define YW3_YOKAI_FR_TOUTOUIE_D576071F        0xd576071fu /* Toutouïe */
#define YW3_YOKAI_FR_CORNIOT_10C52008         0x10c52008u /* Corniot */
#define YW3_YOKAI_FR_GORGOUILLE_DE89F034      0xde89f034u /* Gorgouille */
#define YW3_YOKAI_FR_DOMNISCIAN_2_0_8153A87F  0x8153a87fu /* Domniscian 2.0 */
#define YW3_YOKAI_FR_ROBONYAN_28              0x82595240u /* Robonyan 28 */
#define YW3_YOKAI_FR_ROBONYAN_28_5838AEDA     0x5838aedau /* Robonyan 28 */
#define YW3_YOKAI_FR_ROBONYAN_28_C131FF60     0xc131ff60u /* Robonyan 28 */
#define YW3_YOKAI_FR_ROBONYAN_28_B636CFF6     0xb636cff6u /* Robonyan 28 */
#define YW3_YOKAI_FR_YO_KAIJU                 0x370137fau /* Yo-kaiju */
#define YW3_YOKAI_FR_CLOCHEMAR                0x49943afdu /* Clochemar */
#define YW3_YOKAI_FR_TYRAGOFEU                0x25b49814u /* Tyragofeu */
#define YW3_YOKAI_FR_GARGAROS_548A6055        0x548a6055u /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS_65627AC8         0x65627ac8u /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS_C315717C         0xc315717cu /* Orqanos */
#define YW3_YOKAI_FR_FATRACTEUR_279019DF      0x279019dfu /* Fatracteur */
#define YW3_YOKAI_FR_CROCHO_8F5B7488          0x8f5b7488u /* Crocho */
#define YW3_YOKAI_FR_PORCINATOR               0xb23b5d38u /* Porcinator */
#define YW3_YOKAI_FR_MCKRAKEN                 0x90146fa3u /* McKraken */
#define YW3_YOKAI_FR_JIGANYAN_87E936BA        0x87e936bau /* Jiganyan */
#define YW3_YOKAI_FR_TREPIGNO_34518D8F        0x34518d8fu /* Trépigno */
#define YW3_YOKAI_FR_KOMAK_4B433624           0x4b433624u /* Komak */
#define YW3_YOKAI_FR_KOMAOUS_B3F746CC         0xb3f746ccu /* Komaous */
#define YW3_YOKAI_FR_MARM_EN_SERIE_03A33840   0x03a33840u /* Marm. en série */
#define YW3_YOKAI_FR_SAM_4759AA40             0x4759aa40u /* Sam */
#define YW3_YOKAI_FR_DOMNISCIAN_8D2C3FA3      0x8d2c3fa3u /* Domniscian */
#define YW3_YOKAI_FR_EMPLOYE_14C3F1C4         0x14c3f1c4u /* Employé */
#define YW3_YOKAI_FR_EMPL_VETERAN_63C4C152    0x63c4c152u /* Empl. vétéran */
#define YW3_YOKAI_FR_GORGOUILLE_FACD90E8      0xfacd90e8u /* Gorgouille */
#define YW3_YOKAI_FR_FIRMAIN                  0xe3885b73u /* Firmain */
#define YW3_YOKAI_FR_MAXIMAIN                 0xdee872c3u /* Maximain */
#define YW3_YOKAI_FR_SUPERMANAGER_EB3A1941    0xeb3a1941u /* Supermanager */
#define YW3_YOKAI_FR_RODIN_BE640A7F           0xbe640a7fu /* Rôdin */
#define YW3_YOKAI_FR_TATA_LA_TERREUR          0xda832aecu /* Tata la Terreur */
#define YW3_YOKAI_FR_SEQUESTRELLA             0xe30e1629u /* Sequestrella */
#define YW3_YOKAI_FR_GAREGAMELLE              0xb4a10366u /* Garegamelle */
#define YW3_YOKAI_FR_GAREGAMELLE_FE452CA6     0xfe452ca6u /* Garegamelle */
#define YW3_YOKAI_FR_GAREGAMELLE_89421C30     0x89421c30u /* Garegamelle */
#define YW3_YOKAI_FR_GAREGAMELLE_2AD30FC6     0x2ad30fc6u /* Garegamelle */
#define YW3_YOKAI_FR_GAREGAMELLE_E8C54DB9     0xe8c54db9u /* Garegamelle */
#define YW3_YOKAI_FR_GAREGAMELLE_294B9279     0x294b9279u /* Garegamelle */
#define YW3_YOKAI_FR_SHAMANACONDA             0xef52c24du /* Shamanaconda */
#define YW3_YOKAI_FR_DON_DORLEONE             0x780b03f8u /* Don Dorleone */
#define YW3_YOKAI_FR_DEADCOOL_79E3E7E5        0x79e3e7e5u /* Deadcool */
#define YW3_YOKAI_FR_DEADCOOL_0EE4D773        0x0ee4d773u /* Deadcool */
#define YW3_YOKAI_FR_MECAGOLEM                0x2fa416b7u /* Mécagolem */
#define YW3_YOKAI_FR_ZOMBIE_DAD203DC          0xdad203dcu /* Zombie */
#define YW3_YOKAI_FR_HACHARNE                 0x89c12ad6u /* Hacharné */
#define YW3_YOKAI_FR_HACHARNE_634ACDD0        0x634acdd0u /* Hacharné */
#define YW3_YOKAI_FR_HACHARNE_144DFD46        0x144dfd46u /* Hacharné */
#define YW3_YOKAI_FR_CAP_TONNERRE             0x56fd2b7eu /* Cap. Tonnerre */
#define YW3_YOKAI_FR_CAP_TONNERRE_D8722C9D    0xd8722c9du /* Cap. Tonnerre */
#define YW3_YOKAI_FR_ROI_SHOGUN               0x01523e31u /* Roi Shogun */
#define YW3_YOKAI_FR_ESPRIT_DE_SOLDAT         0x30ba24acu /* Esprit de soldat */
#define YW3_YOKAI_FR_HYPERTAUPE               0x23f8c2d3u /* Hypertaupe */
#define YW3_YOKAI_FR_DETERREUR_TAUP           0x1210d84eu /* Déterreur taup. */
#define YW3_YOKAI_FR_ULT_NYANMURAI            0x3c321781u /* Ult. Nyanmuraï */
#define YW3_YOKAI_FR_DER_SHOG_CEL             0x0dda0d1cu /* Der. Shog. cél. */
#define YW3_YOKAI_FR_GARGAROS_578C7FE5        0x578c7fe5u /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS_CE6E19E4         0xce6e19e4u /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS_0FE0C624         0x0fe0c624u /* Orqanos */
#define YW3_YOKAI_FR_CROCHO_11BFEA0F          0x11bfea0fu /* Crocho */
#define YW3_YOKAI_FR_PORCINATOR_06C4FE4C      0x06c4fe4cu /* Porcinator */
#define YW3_YOKAI_FR_JIGANYAN_E0ABC783        0xe0abc783u /* Jiganyan */
#define YW3_YOKAI_FR_KOMAK_7B0E8BEC           0x7b0e8becu /* Komak */
#define YW3_YOKAI_FR_FIRMAIN_9DD8C1DB         0x9dd8c1dbu /* Firmain */
#define YW3_YOKAI_FR_MAXIMAIN_8AA3D598        0x8aa3d598u /* Maximain */
#define YW3_YOKAI_FR_PADELOU_F8BC08EB         0xf8bc08ebu /* Padelou */
#define YW3_YOKAI_FR_VENALDO_84DD2D30         0x84dd2d30u /* Vénaldo */
#define YW3_YOKAI_FR_DRACUNYAN_C44415C3       0xc44415c3u /* Dracunyan */
#define YW3_YOKAI_FR_NOCTAMBILL_5FE159AC      0x5fe159acu /* Noctambill */
#define YW3_YOKAI_FR_CERBEBERT_B79BBC08       0xb79bbc08u /* Cerbébert */
#define YW3_YOKAI_FR_DEPOTACHE_61960E72       0x61960e72u /* Dépotache */
#define YW3_YOKAI_FR_MOMIGNORANTE_E5AE3215    0xe5ae3215u /* Momignorante */
#define YW3_YOKAI_FR_BUSHIDOS_14879674        0x14879674u /* Bushidos */
#define YW3_YOKAI_FR_B3_NK1_F843C635          0xf843c635u /* B3-NK1 */
#define YW3_YOKAI_FR_GROLOS_17B1F2F1          0x17b1f2f1u /* Grolos */
#define YW3_YOKAI_FR_PAIN_SURPRISE_E8FB6827   0xe8fb6827u /* Pain surprise */
#define YW3_YOKAI_FR_FROAHUAHUA_F251DC43      0xf251dc43u /* Froahuahua */
#define YW3_YOKAI_FR_POTAUMOROSE_B197CAF6     0xb197caf6u /* Potaumorose */
#define YW3_YOKAI_FR_MEMOGRE_9FFEE8DD         0x9ffee8ddu /* Mémogre */
#define YW3_YOKAI_FR_CARPITAINE_847BF6D7      0x847bf6d7u /* Carpitaine */
#define YW3_YOKAI_FR_INSOMNELLE_4D827E66      0x4d827e66u /* Insomnelle */
#define YW3_YOKAI_FR_MILLYEUX_1595B5F7        0x1595b5f7u /* Millyeux */
#define YW3_YOKAI_FR_ETASSIVILIA_8AD75944     0x8ad75944u /* Étassivilia */
#define YW3_YOKAI_FR_ESPI_6515327A            0x6515327au /* Espi */
#define YW3_YOKAI_FR_TRIPTYK_D8D288A3         0xd8d288a3u /* Triptyk */
#define YW3_YOKAI_FR_FEUILDECHOU_6D77AC24     0x6d77ac24u /* Feuildechou */
#define YW3_YOKAI_FR_TRISTOS_7E0B7E7A         0x7e0b7e7au /* Tristos */
#define YW3_YOKAI_FR_BELZEL_C4E2CE24          0xc4e2ce24u /* Belzel */
#define YW3_YOKAI_FR_CROCHO_59ED2F52          0x59ed2f52u /* Crocho */
#define YW3_YOKAI_FR_TIMIDEMON_5F47824B       0x5f47824bu /* Timidémon */
#define YW3_YOKAI_FR_SODARTHA_19EF45AB        0x19ef45abu /* Sodartha */
#define YW3_YOKAI_FR_FOUETAR_63E68A5A         0x63e68a5au /* Fouétar */
#define YW3_YOKAI_FR_POTOFEU_287F8B5C         0x287f8b5cu /* Potofeu */
#define YW3_YOKAI_FR_EDDYLAPID_1AE97ED4       0x1ae97ed4u /* Eddylapid */
#define YW3_YOKAI_FR_EXTRABUKI_415383CA       0x415383cau /* Extrabuki */
#define YW3_YOKAI_FR_SUSHINYAN_E60ED28D       0xe60ed28du /* Sushinyan */
#define YW3_YOKAI_FR_BRICOLOS_88A7DD6C        0x88a7dd6cu /* Bricolos */
#define YW3_YOKAI_FR_HADESPOTE_CF866B05       0xcf866b05u /* Hadespote */
#define YW3_YOKAI_FR_JIGANYAN_FB8A6C6E        0xfb8a6c6eu /* Jiganyan */
#define YW3_YOKAI_FR_TEMPURASAN_7DAB9EE2      0x7dab9ee2u /* Tempurasan */
#define YW3_YOKAI_FR_NAVIGARMATEUR_CD9273F9   0xcd9273f9u /* Navigarmateur */
#define YW3_YOKAI_FR_KOMAK_63291B7E           0x63291b7eu /* Komak */
#define YW3_YOKAI_FR_TOFUPYON_BBB8596D        0xbbb8596du /* Tofupyon */
#define YW3_YOKAI_FR_GROVIDE_201D1502         0x201d1502u /* Grovide */
#define YW3_YOKAI_FR_AMB_CHARME_BDB42F93      0xbdb42f93u /* Amb. charme */
#define YW3_YOKAI_FR_GUILLOTIN_8F1F53F6       0x8f1f53f6u /* Guillotin */
#define YW3_YOKAI_FR_KINTARONYAN_33C71CBB     0x33c71cbbu /* Kintaronyan */
#define YW3_YOKAI_FR_MASKONYAN_706596DA       0x706596dau /* Maskonyan */
#define YW3_YOKAI_FR_MAGINYAN_BAAA7AEE        0xbaaa7aeeu /* Maginyan */
#define YW3_YOKAI_FR_ANGE_GARUDIEN_AE373313   0xae373313u /* Ange garudien */
#define YW3_YOKAI_FR_TENGU_6AF2AB53           0x6af2ab53u /* Tengu */
#define YW3_YOKAI_FR_CHO_CHO_1D93B77D         0x1d93b77du /* Cho-cho */
#define YW3_YOKAI_FR_DYNAMO_371D358A          0x371d358au /* Dynamo */
#define YW3_YOKAI_FR_RONEAN_E427439C          0xe427439cu /* Ronéan */
#define YW3_YOKAI_FR_BENZAITEN_9BDB0F32       0x9bdb0f32u /* Benzaiten */
#define YW3_YOKAI_FR_HOTEI_EC45DDC2           0xec45ddc2u /* Hotei */
#define YW3_YOKAI_FR_EBISU_77E091AD           0x77e091adu /* Ebisu */
#define YW3_YOKAI_FR_DAIKOKUTEN_03787822      0x03787822u /* Daikokuten */
#define YW3_YOKAI_FR_BISHAMONTEN_98DD344D     0x98dd344du /* Bishamonten */
#define YW3_YOKAI_FR_JUROJIN_EF43E6BD         0xef43e6bdu /* Jurojin */
#define YW3_YOKAI_FR_FUKUROKUJU_74E6AAD2      0x74e6aad2u /* Fukurokuju */
#define YW3_YOKAI_FR_BLIZZARIA_EF7E6F50       0xef7e6f50u /* Blizzaria */
#define YW3_YOKAI_FR_OCTORBOT_F6DF365C        0xf6df365cu /* Octorbot */
#define YW3_YOKAI_FR_KYUBOT_6D7A7A33          0x6d7a7a33u /* Kyubot */
#define YW3_YOKAI_FR_DOMNISCIAN_2_0_C0C729CB  0xc0c729cbu /* Domniscian 2.0 */
#define YW3_YOKAI_FR_ENMA_L_ANCIEN_662E80E8   0x662e80e8u /* Enma l'Ancien */
#define YW3_YOKAI_FR_ZAZEL_LE_BON_FD8BCC87    0xfd8bcc87u /* Zazel le bon */
#define YW3_YOKAI_FR_SGR_ENMA_2_0_1D51F04E    0x1d51f04eu /* Sgr Enma 2.0 */
#define YW3_YOKAI_FR_SORCOPHAGE_86F4BC21      0x86f4bc21u /* Sorcophage */
#define YW3_YOKAI_FR_S_TROMPELAMOR_F16A6ED1   0xf16a6ed1u /* S. Trompelamor */
#define YW3_YOKAI_FR_PANDORE_6ACF22BE         0x6acf22beu /* Pandore */
#define YW3_YOKAI_FR_GENIE_DU_RIRE_1E57CB31   0x1e57cb31u /* Génie du rire */
#define YW3_YOKAI_FR_BASTETNYAN_85F2875E      0x85f2875eu /* Bastetnyan */
#define YW3_YOKAI_FR_KOMANUBIS_F26C55AE       0xf26c55aeu /* Komanubis */
#define YW3_YOKAI_FR_STEUF_C4799C2E           0xc4799c2eu /* Steuf */
#define YW3_YOKAI_FR_TATA_AURA_7F290203       0x7f290203u /* Tata Aura */
#define YW3_YOKAI_FR_SIRE_NYANCELOT_C83EE59F  0xc83ee59fu /* Sire Nyancelot */
#define YW3_YOKAI_FR_SOMNORACLE_69C919C1      0x69c919c1u /* Somnoracle */
#define YW3_YOKAI_FR_SHIVATENGUERRE_1B5D86B0  0x1b5d86b0u /* Shivatenguerre */
#define YW3_YOKAI_FR_GARGAROS_64A1CA1E        0x64a1ca1eu /* Gargaros */
#define YW3_YOKAI_FR_OGRALOS_FF048671         0xff048671u /* Ogralos */
#define YW3_YOKAI_FR_ORQANOS_889A5481         0x889a5481u /* Orqanos */
#define YW3_YOKAI_FR_MEUHLINDA_6BD0D72A       0x6bd0d72au /* Meuhlinda */
#define YW3_YOKAI_FR_HIIIVON_F0759B45         0xf0759b45u /* Hiiivon */
#define YW3_YOKAI_FR_ENMA_SOLAIRE_3B3ED0EF    0x3b3ed0efu /* Enma solaire */
#define YW3_YOKAI_FR_ENMA_INFINI_4CA0021F     0x4ca0021fu /* Enma infini */
#define YW3_YOKAI_FR_ENMA_FUNEBRE_D7054E70    0xd7054e70u /* Enma funèbre */
#define YW3_YOKAI_FR_FIELIPPINE_96B3DCED      0x96b3dcedu /* Fielippine */
#define YW3_YOKAI_FR_OBSKYURBI_9F1356E2       0x9f1356e2u /* Obskyurbi */
#define YW3_YOKAI_FR_OCTORGOMBRE_4D7066AF     0x4d7066afu /* Octorgombre */
#define YW3_YOKAI_FR_SUPERFOUETAR_95886E7F    0x95886e7fu /* Superfouétar */
#define YW3_YOKAI_FR_FOUETAR_661E4B65         0x661e4b65u /* Fouétar */
#define YW3_YOKAI_FR_NEFERTYRANNIE_13DF593E   0x13df593eu /* Néfertyrannie */
#define YW3_YOKAI_FR_PHEMNISCIAN_64418BCE     0x64418bceu /* Phémniscian */
#define YW3_YOKAI_FR_EL_DRAGONOR_FFE4C7A1     0xffe4c7a1u /* El Dragonor */
#define YW3_YOKAI_FR_COCASSEPIED_8D7058D0     0x8d7058d0u /* Cocassepied */
#define YW3_YOKAI_FR_SEIGNEUR_ENMA_AB646BAB   0xab646babu /* Seigneur Enma */
#define YW3_YOKAI_FR_SEIGNEUR_ENMA_6AEAB46B   0x6aeab46bu /* Seigneur Enma */
#define YW3_YOKAI_FR_SHOGUNYAN_D52CDF61       0xd52cdf61u /* Shogunyan */
#define YW3_YOKAI_FR_KOMASHURA_4E89930E       0x4e89930eu /* Komashura */
#define YW3_YOKAI_FR_CABOTIN_3A117A81         0x3a117a81u /* Cabotin */
#define YW3_YOKAI_FR_CAMAIEUL_A1B436EE        0xa1b436eeu /* Camaïeul */
#define YW3_YOKAI_FR_GORGOUILLE_D62AE41E      0xd62ae41eu /* Gorgouille */
#define YW3_YOKAI_FR_DEBALLERINE_39B19A19     0x39b19a19u /* Déballerine */
#define YW3_YOKAI_FR_SAVANTARD_798E790D       0x798e790du /* Savantard */
#define YW3_YOKAI_FR_SLURPENT_E22B3562        0xe22b3562u /* Slurpent */
#define YW3_YOKAI_FR_CASTELIUS_MAX_7A3CE974   0x7a3ce974u /* Castelius Max */
#define YW3_YOKAI_FR_PLATINOS_D1AFE369        0xd1afe369u /* Platinos */
#define YW3_YOKAI_FR_CASTELIUS_I_910B5277     0x910b5277u /* Castelius I */
#define YW3_YOKAI_FR_ORONYAN_4F647E53         0x4f647e53u /* Oronyan */
#define YW3_YOKAI_FR_KOMASTAR_4A0AAF06        0x4a0aaf06u /* Komastar */

#endif /* YW3_YOKAI_H */
