#ifndef YW3MODLOADER_SAVE_EXT_H
#define YW3MODLOADER_SAVE_EXT_H

// Extensions de sauvegarde : ce que les mods ajoutent à une partie va dans leurs propres fichiers, un par mod
// et par partie, et la partie du jeu ne le voit jamais.
//
//   Data\mods\yw3_extensions\<mod>\game<N>.txt        N = numéro de la partie (game<N>.yw)
//
// Contenu : étapes des quêtes ajoutées, drapeaux déclarés dans "flags" (patches\), données de api->save_set.
// La liste des quêtes et des drapeaux vient du lanceur (Data\mods\yw3_modloader_extensions.txt,
// launcher/include/addedContent.h). Tout est rangé par identifiant, jamais par numéro : l'ordre des mods peut
// changer d'un lancement à l'autre.
//
// Numéros : le jeu désigne une quête par un octet. Le chargeur en prête un à chaque quête de mod disponible ou en
// cours (134 à la fois pour Nathan, 154 pour Hailey), et le reprend quand elle est finie. Le nombre total de
// quêtes ajoutées n'a donc pas de limite pratique.
//
// Quand : photo prise pendant que le jeu écrit sa partie, fichier écrit quand celle-ci est sur le disque ; lu
// quand le jeu a fini de lire la sienne ; vidé sur l'écran titre (nouvelle partie).
//
// Un fichier garde les 5 dernières versions. Chacune porte l'empreinte du game<N>.yw écrit en même temps : si
// le joueur remet une ancienne sauvegarde, on retrouve la bonne version. Elle porte aussi le numéro au hasard
// de la partie, pour ne pas donner à une nouvelle partie l'avancement de celle qu'elle remplace.
#include "recomp.h"

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

// `mods` : (identifiant, dossier) des mods actifs. Pose les détours nécessaires.
void save_ext_install(const std::vector<std::pair<std::string, std::filesystem::path>> &mods, RecompFn (*find)(uint32_t));

void save_ext_title();                // écran titre : plus de partie (depuis n'importe quel thread)
void save_ext_tick();                 // thread du jeu, à chaque tour : numéros des quêtes
std::string save_ext_status();        // une phrase pour la fenêtre « Mods »
void save_ext_loaded(int slot);       // thread du jeu, partie lue par le jeu
void save_ext_before_write();         // thread du jeu, autour de l'écriture par le jeu
void save_ext_after_write();
void save_ext_written(int slot);      // game<N>.yw est sur le disque

// --- fonctions de Yw3Api ---
int api_quest_get(uint32_t quest);
int api_quest_set(uint32_t quest, uint32_t phase);
int api_save_get(const char *key, char *out, int size);
int api_save_set(const char *key, const char *value);

#endif // YW3MODLOADER_SAVE_EXT_H
