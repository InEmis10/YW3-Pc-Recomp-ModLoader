#ifndef YW3MODLOADER_ADDEDCONTENT_H
#define YW3MODLOADER_ADDEDCONTENT_H

// Contenu ajouté par les mods, et où va son avancement.
//
// Objets et Yo-kai : la partie sauvegardée les contient. Si un mod est retiré, désactivé ou change, elle
// désigne quelque chose qui n'existe plus dans le jeu. Le lanceur retient donc ce qui a été ajouté
// (yw3_modloader_contenu.txt). Quand un contenu disparaît, il copie Data\games dans
// yw3_sauvegardes\<date>, avant que le jeu tourne, et prévient le joueur.
//
// Quêtes et drapeaux : rien dans la partie du jeu, chaque mod a son extension de sauvegarde, tenue par le
// chargeur (loader/src/save_ext.h). Le lanceur lui donne la liste : yw3_modloader_extensions.txt, une ligne
// par quête ou drapeau, refaite à chaque lancement.
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

void content_clear();

// Une ligne `row` ajoutée à la table `file` ; sans effet si elle ne va pas dans les sauvegardes.
void content_added(const std::string &mod, const std::string &file, const std::string &row, uint32_t id);

// Un drapeau déclaré par un mod : bit (0 ou 1) ou octet (0 à 255). false s'il est déjà au jeu. Prévient si un
// autre mod l'a déjà pris. `at` : "mon_mod/patches/x.json" ou "mon_mod", pour les messages ; `name` aussi.
bool content_flag(const std::string &at, const std::string &name, uint32_t id, bool byte);

// Table des quêtes, une fois tous les patchs posés : donne à chaque quête ajoutée le numéro « inconnue », que le
// jeu ne sait pas enregistrer (le chargeur s'en occupe), la dernière place du journal, et son propre compteur
// d'objectif. Prévient si deux quêtes ajoutées ont le même.
void content_prepare_quests(const std::string &file, std::vector<uint8_t> &data);

// Les quêtes ajoutées et acceptées, après content_prepare_quests ; et le numéro d'image donné à l'une (questPhotos.h).
struct AddedQuest {
    std::string mod;
    uint32_t id;
    bool nathan; // sinon Hailey
};
std::vector<AddedQuest> content_quests();
void content_quest_photo(uint32_t id, int number);

// Compare avec le lancement précédent. `mods_dir` : Data\mods ; `game_dir` : dossier du jeu.
void content_check(const std::filesystem::path &mods_dir, const std::filesystem::path &game_dir);

#endif // YW3MODLOADER_ADDEDCONTENT_H
