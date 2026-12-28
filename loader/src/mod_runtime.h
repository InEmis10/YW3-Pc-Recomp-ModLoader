#ifndef YW3MODLOADER_MOD_RUNTIME_H
#define YW3MODLOADER_MOD_RUNTIME_H

// Ce que le chargeur garde pour chaque mod pendant la partie : son identité, son journal, ses
// rappels d'événements.
//
// Identité : toutes les fonctions de Yw3Api sont partagées par les mods. Pour savoir quel mod
// appelle, on regarde l'adresse de retour (__builtin_return_address) : elle est dans le mod.dll de
// l'appelant, et chaque mod.dll est enregistré ici à son chargement.
#include "yw3mod.h"

#include <filesystem>
#include <string>
#include <vector>

// Enregistre le mod.dll `module` (HMODULE) sous le nom `id`.
void runtime_register(void *module, const std::string &id, const std::filesystem::path &dir);

// Nom du mod dont le code contient `address`, ou "" si aucun.
std::string runtime_caller(void *address);
std::filesystem::path runtime_dir(const std::string &id);

// Oublie tout ce qu'un mod a déclaré (rappels, réglages) : mod refusé ou planté à l'initialisation.
void runtime_forget(const std::string &id);

// --- journal par mod ---
std::vector<std::string> runtime_log_lines(const std::string &id); // les dernières lignes

// --- événements ---
// `only` : seulement les rappels de ce mod (YW3_EVENT_SETTINGS_CHANGED)
void runtime_fire(int event, const std::string &only = {});

// --- fonctions de Yw3Api ---
void api_log(const char *fmt, ...);
int api_on(int event, Yw3EventFn fn, void *user);
const char *api_mod_id();

#endif // YW3MODLOADER_MOD_RUNTIME_H
