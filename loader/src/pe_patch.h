#ifndef YW3MODLOADER_PE_PATCH_H
#define YW3MODLOADER_PE_PATCH_H

// Remplace dans la table d'imports (IAT) d'Engine.exe la fonction `func` importée de `dll`.
// *original reçoit la vraie fonction. true si l'import a été trouvé et remplacé.
bool patch_import(const char *dll, const char *func, void *replacement, void **original);

// Pareil, dans l'IAT d'un autre module chargé (ex. MSVCP140.dll).
bool patch_import_in(void *module, const char *dll, const char *func, void *replacement, void **original);

#endif // YW3MODLOADER_PE_PATCH_H
