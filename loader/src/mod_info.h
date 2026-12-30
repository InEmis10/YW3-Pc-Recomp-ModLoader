#ifndef YW3MODLOADER_MOD_INFO_H
#define YW3MODLOADER_MOD_INFO_H

// Informations d'un mod, lues dans Data\mods\yw3\<mod>\info.json :
//   {
//     "Author": "...", "Version": "1.0.0", "Description": "...",
//     "Dependencies": ["autre_mod"],   // chargés avant lui ; s'il en manque un, il n'est pas chargé
//     "LoadAfter": ["autre_mod"],      // chargés avant lui s'ils sont présents (facultatif)
//     "Options": [ ... ]               // réglages sans code, voir mod_options.h (facultatif)
//   }
// Clés sans tenir compte de la casse ; toutes facultatives. Les autres clés sont ignorées.
// L'identifiant d'un mod (utilisé dans Dependencies / LoadAfter) est le nom de son dossier.
#include <filesystem>
#include <string>
#include <vector>

enum class ModState {
    pending,   // pas encore traité
    loaded,    // chargé et initialisé
    disabled,  // fichier "disabled" dans son dossier
    failed,    // erreur : voir ModInfo::error
    data,      // mod de données seulement (pas de mod.dll) : actif, appliqué par le jeu lui-même
};

// Une ligne du compte rendu des patchs du mod, écrit par le lanceur (Data\mods\yw3_modloader_patchs.txt).
struct PatchLine {
    char kind = 'E'; // 'O' fait, 'A' attention, 'E' erreur
    std::string text;
};

struct ModInfo {
    std::string id;          // nom du dossier du mod
    std::filesystem::path dir;
    std::string author;
    std::string version;
    std::string description;
    std::vector<std::string> dependencies;
    std::vector<std::string> load_after;
    bool has_json = false;   // info.json trouvé et lu
    bool has_code = false;   // mod.dll présent (sinon mod de données seulement)
    // dossiers de données présents, lus par le jeu (Clockwork) au lancement :
    // "romfs", "include", "loose", "textures" ; "patches" et "images" sont appliqués par le lanceur
    std::vector<std::string> data_parts;

    bool builtin = false;    // BaseMods : fait partie du chargeur, ne se désactive pas (overlay.cpp)

    ModState state = ModState::pending;
    std::string error;       // pourquoi il n'est pas chargé (state == failed)
    int load_order = -1;     // position dans l'ordre de chargement (0 = premier)
    std::vector<PatchLine> patch_lines;

    bool patch_errors() const {
        for (const PatchLine &l : patch_lines)
            if (l.kind == 'E') return true;
        return false;
    }
};

// Remplit `info` (sauf id) depuis un info.json. false si le fichier est absent ou mal formé.
bool read_mod_info(const std::filesystem::path &json, ModInfo &info);

// Range dans chaque mod les lignes de Data\mods\yw3_modloader_patchs.txt qui le concernent.
// Renvoie les messages généraux (mod « * »), à montrer au joueur.
std::vector<std::string> read_patch_report(const std::filesystem::path &file, std::vector<ModInfo> &mods);

// Activer / désactiver : fichier "disabled" dans le dossier du mod (même règle que Clockwork, qui
// ignore alors aussi les fichiers de données du mod). Pris en compte au prochain lancement.
bool mod_disabled_on_disk(const ModInfo &mod);
bool mod_set_disabled(const ModInfo &mod, bool disabled);

#endif // YW3MODLOADER_MOD_INFO_H
