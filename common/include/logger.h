#ifndef YW3MODLOADER_LOGGER_H
    #define YW3MODLOADER_LOGGER_H

// Journal partagé : Data\mods\yw3_modloader.log, écrit par le lanceur (YW3Mods.exe) ET par le
// chargeur (yw3_modloader.dll, dans Engine.exe).
//
//   - Le lanceur le vide au démarrage (log_init(..., true)), avant de lancer le jeu.
//   - Ensuite, les deux processus ne font qu'ajouter à la fin : chaque ligne est écrite d'un seul
//     coup en mode « ajout », sans s'écraser, même si elles arrivent en même temps.
//   - Chaque ligne porte l'heure et le nom de son auteur :
//       12:34:56.789 [lanceur] Mod loader chargé
//       12:34:57.012 [chargeur] [exemple] charge
//   - log() peut être appelé de plusieurs threads.
#include <filesystem>

// `who` : nom affiché sur chaque ligne. `file` : vide = Data\mods\yw3_modloader.log à côté de l'exe.
// `truncate` : vider le fichier (seulement le lanceur, au démarrage).
// Sans log_init, le premier log() ouvre le fichier par défaut en ajout, avec le nom "?".
void log_init(const char *who, const std::filesystem::path &file = {}, bool truncate = false);

void log(const char *fmt, ...);

#endif //YW3MODLOADER_LOGGER_H
