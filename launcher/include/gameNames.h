#ifndef YW3MODLOADER_GAMENAMES_H
#define YW3MODLOADER_GAMENAMES_H

// Noms du jeu -> identifiants, pour écrire « item:Riz à la prune » dans un patch au lieu d'un CRC32.
// Lus dans la ROM au premier besoin, dans toutes ses langues.
#include <cstdint>
#include <string>
#include <vector>

struct GameName {
    uint32_t id = 0;        // la fiche (item_config, chara_param, chara_base, skill_config, chara_ability)
    uint32_t name_text = 0; // identifiant de son nom (NOUN_INFO) ; 0 = aucun
    uint32_t desc_text = 0; // identifiant de sa description (TEXT_INFO) ; 0 = aucune
    const char *name_table = "", *desc_table = ""; // tables de textes : "item" = item_text_<langue>
};

// `ref` = "item:Riz à la prune", "yokai:Jibanyan", "base:...", "skill:...", "ability:...". Majuscules,
// accents et ponctuation ne comptent pas. « #2 » à la fin prend la deuxième fiche du même nom.
bool is_game_name(const std::string &ref);
bool find_game_name(const std::string &ref, GameName &out, std::string &why);

// « Riz à la prune », « riz a la prune », « RIZ_A_LA_PRUNE » -> « riz_a_la_prune »
std::string normalize_name(const std::string &s);

// Case de l'icône d'un objet du jeu dans data/menu/item_icon/item_icon.xi. false si l'objet n'existe pas.
bool find_item_icon(uint32_t item, int &x, int &y);

// Langues de la ROM ("fr", "en"...), d'après ses fichiers de textes.
const std::vector<std::string> &game_languages();

#endif // YW3MODLOADER_GAMENAMES_H
