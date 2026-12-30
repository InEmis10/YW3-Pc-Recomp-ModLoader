#ifndef YW3MODLOADER_PATCHREPORT_H
#define YW3MODLOADER_PATCHREPORT_H

// Compte rendu des patchs, mod par mod : écrit dans le journal et dans
// Data\mods\yw3_modloader_patchs.txt, que le chargeur montre dans la fenêtre « Mods » (onglet « Patchs »).
#include <filesystem>
#include <string>

enum class PatchNote {
    ok,      // fait
    warning, // fait, mais à vérifier
    error,   // pas fait
};

// Pour `at` : message général, sans mod. Le chargeur l'affiche à l'écran au démarrage.
inline constexpr const char *kGeneralNote = "*";

// `at` : où, en commençant par le dossier du mod : "mon_mod/patches/1_prix.json modif 0".
void patch_report(PatchNote kind, const std::string &at, const char *fmt, ...);

bool patch_report_failed(); // une erreur a été signalée
void patch_report_print();  // dans la console (YW3Mods.exe --patchs)
void patch_report_clear();
void patch_report_save(const std::filesystem::path &file);

#endif // YW3MODLOADER_PATCHREPORT_H
