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
// `only` : seulement les rappels de ce mod (YW3_EVENT_SETTINGS_CHANGED).
// `value` : rendue par api->event_value pendant les rappels (carte, numéro de partie...).
// Chaque rappel est protégé : un mod qui plante est coupé (runtime_crashed), les autres continuent.
void runtime_fire(int event, const std::string &only = {}, uint32_t value = 0);

// Appelle fn(user) pour le compte de `mod`, protégé comme un rappel d'événement.
void runtime_call(const std::string &mod, Yw3EventFn fn, void *user);

// --- plantages pendant la partie ---
// Coupe le mod : plus de rappels, de tâches, de minuteurs ; ses détours laissent passer. Le mod
// reste chargé (on ne décharge pas une DLL dont le code tourne peut-être encore).
void runtime_crashed(const std::string &id, const std::string &error);
std::string runtime_fault(const std::string &id); // "" : pas planté

// --- fonctions de Yw3Api ---
void api_log(const char *fmt, ...);
int api_on(int event, Yw3EventFn fn, void *user);
const char *api_mod_id();
uint32_t api_event_value();

#endif // YW3MODLOADER_MOD_RUNTIME_H
