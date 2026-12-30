#ifndef YW3MODLOADER_PLACEMENTS_H
#define YW3MODLOADER_PLACEMENTS_H

// placements.json, dans le dossier d'un mod : ce que l'éditeur (page « Cartes ») pose sur les cartes du jeu.
//
//   { "outil": "atelier", "placements": [
//     { "type": "personnage", "id": "garde", "carte": "t101g00", "x": 383, "y": 1, "z": 748, "angle": 90,
//       "qui": "0x3181cbef", "nom": "", "dialogue": ["Halte !", "En garde !"], "une_fois": true, "disparait": true,
//       "action": { "genre": "combat", "id": "0x59653864" } },
//     { "type": "zone", "id": "piege", "carte": "t101g00", "x": 0, "y": 0, "z": 0, "rayon": 30, "touche": false,
//       "action": { "genre": "message", "texte": "..." } },
//     { "type": "coffre", "id": "cadeau", "carte": "t101g00", "x": 0, "y": 0, "z": 0, "angle": 0,
//       "objet": "0x9a8a9b3c", "nombre": 1 },
//     { "type": "deplace", "id": "d1", "carte": "t101g00", "cible": "npc_212_01", "x": 0, "y": 0, "z": 0, "angle": 0 }
//   ] }
//
// Un personnage ou une zone peut avoir un enchaînement ("etapes", page « Enchaînements ») à la place de "dialogue",
// "action" et "une_fois". La première étape est le départ ; une sortie nomme l'étape suivante, "" ou absente : fin.
//
//   "apres": ["Merci encore !"],                                 ce qu'il dit une fois l'enchaînement terminé
//   "etapes": [
//     { "nom": "e1", "genre": "dialogue", "pages": ["On se bat ?"], "choix": [{ "texte": "Oui", "suite": "e2" }, { "texte": "Non" }] },
//     { "nom": "e2", "genre": "combat", "id": "0x7c383eff", "gagne": "e3", "perdu": "" },
//     { "nom": "e3", "genre": "fin" } ]
//
//   dialogue        pages, choix (2 à 5) ; sans choix : suite
//   combat          id ; gagne, perdu (défaite ou fuite)
//   scene           scene ("ev10_2200"), une scène du jeu ; suite
//   yokai, objet, argent, teleportation, message : comme les actions ; "nombre" négatif retire (objet, argent) ; suite
//   drapeau         id, nombre (0 ou 1) ; suite
//   quete           id, nombre = étape (1 disponible, 2 acceptée, puis celles de la quête, 255 finie) ; suite
//   proposer        id : ouvre le menu d'acceptation du jeu (quête à l'étape 1) ; accepte, refuse. Acceptée, elle passe à 2
//   terminer        id : fin de quête du jeu (annonce, expérience, récompense), étape 255 ; suite
//   si              test (objet, argent, drapeau, yokai, quete), id, nombre ; oui, non. quete : arrivée à cette étape au moins
//   dialogue, encore : "icone" au-dessus du personnage quand ce dialogue l'attend. 0 aucune, 2 quête à prendre, 3 quête en
//   cours ; sans elle, selon la première étape de quête qui suit. La carte ne montre un repère de quête que de 2 à 5.
//   fin             l'enchaînement est terminé pour cette partie ; suite
//
// Le lanceur en tire les tables du jeu (personnages, dialogues, coffres, déplacements) à chaque lancement ;
// le chargeur suit les étapes pendant la partie. "dialogue" + "action" devient lui aussi des étapes à la lecture.
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

// Ce que ce lanceur sait lire. L'éditeur cherche « placements : format N » dans YW3Mods.exe avant de tester :
// un lanceur plus ancien ignorerait les étapes sans rien dire. 2 : "etapes". 3 : "quete". 4 : "proposer", "terminer".
#define PLACEMENTS_FORMAT "placements : format 4"

struct PlacementStep {
    enum Kind { talk, battle, scene, yokai, item, money, warp, message, flag, quest, offer, complete, test, finish } kind = talk;
    enum Test { has_item, has_money, has_flag, has_yokai, has_quest } what = has_item;
    std::string name;
    uint32_t id = 0;       // combat, Yo-kai, objet, drapeau, quête, ou carte d'arrivée (empreinte)
    int count = 1;         // niveau du Yo-kai, nombre d'objets, somme, valeur du drapeau, étape de la quête
    bool placed = false;   // téléportation : position donnée
    float pos[4] = {};     // x, y, z, angle en degrés
    std::string text;      // message ; nom de la scène
    std::vector<std::string> pages, choices; // dialogue
    int icon = -1;         // dialogue : icône au-dessus du personnage, -1 = selon la suite (Placement::icon_of)
    std::vector<int> next; // sorties : numéro d'étape, -1 = fin. dialogue : une par choix ; combat : gagné, perdu ; proposer : acceptée, refusée ; si : oui, non
};

struct Placement {
    enum Kind { npc, zone, chest, move } kind = npc;
    std::string mod, id, map;
    float x = 0, y = 0, z = 0;
    float angle = 0;               // degrés
    bool turned = false;           // « angle » est donné (déplacement : sinon celui du jeu reste)
    uint32_t who = 0;              // qui apparaît, ou qui parle dans une zone : identifiant dans chara_base
    std::string name;              // nom affiché, vide = le sien
    float radius = 30;             // zone
    bool key = false;              // zone : à la touche A au lieu de l'entrée
    bool vanish = false;           // personnage : il disparaît une fois l'enchaînement terminé
    uint32_t item = 0;             // coffre
    int count = 1;
    std::string target;            // déplacement : fichier du personnage, ou "0x..." = position de la carte
    std::vector<PlacementStep> steps; // la première est le départ
    std::vector<std::string> after;   // personnage : dialogue une fois terminé, vide = le premier

    // Identifiant propre à ce placement : CRC32("<mod>/<id>/<what>").
    uint32_t key_of(const std::string &what) const;

    bool talks() const;   // il a au moins un dialogue
    bool chained() const; // le chargeur a quelque chose à faire (pas un simple dialogue)
    bool can_finish() const;
    int icon_of(const PlacementStep &s) const; // colonne 1 de TALK_CONFIG

    // Identifiants que RunTrigger reçoit dans les tables : « est-ce à cette étape de parler ? », « elle est finie,
    // par cette sortie », « est-il encore là ? ». Et le numéro du choix (<SELn>), loin de ceux du jeu.
    uint32_t say_key(const PlacementStep &s) const { return key_of("dit/" + s.name); }
    uint32_t end_key(const PlacementStep &s, size_t exit) const { return key_of("fin/" + s.name + "/" + std::to_string(exit)); }
    uint32_t visible_key() const { return key_of("visible"); }
    uint32_t speaker_key() const { return key_of("personnage"); }
    int choice_number(const PlacementStep &s) const { return 10000 + static_cast<int>(key_of("choix/" + s.name) % 22000); }
};

uint32_t placement_crc(const std::string &s);

// Ceux d'un mod (aucun s'il n'a pas de placements.json). `errors` : une ligne par écriture refusée.
std::vector<Placement> placements_read(const std::filesystem::path &mod_dir, std::vector<std::string> &errors);

#endif // YW3MODLOADER_PLACEMENTS_H
