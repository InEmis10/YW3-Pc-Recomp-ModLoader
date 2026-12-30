#ifndef YW3MODLOADER_DATA_OVERLAY_H
#define YW3MODLOADER_DATA_OVERLAY_H

// Fichiers include\ des mods (et ~patches\, les modifs ciblées faites par le lanceur) remis à la lecture.
//
// Le lanceur Clockwork installe Infinite Inferno : des copies entières de yw_a.fa et yw_lg_<langue>.fa
// dans Data\mods\<programme>\romfs\. Le jeu les applique après les mods, ce qui efface leurs fichiers
// include\ (constaté : patch du donjon t121d11 sans effet). Ici, quand le jeu lit le .3ds ou une de ces
// copies à l'endroit d'un fichier remplacé, les octets lus sont remplacés par ceux du mod.
//
// Fichier de même taille : remplacé dans toute lecture qui le recouvre.
// Taille différente : sa taille est corrigée dans la table des fichiers de l'archive, en mémoire du jeu
// (l'entrée de 16 octets, retrouvée telle quelle), puis une lecture qui commence à sa position (et les
// suivantes, à la suite) reçoit les octets du mod. Rien de tout cela sans copie Infinite Inferno : le
// jeu applique alors lui-même les remplacements.
//
// Fichiers ajoutés, absents des archives du jeu (le modèle d'un nouveau Yo-kai...) : le jeu ne sait pas en
// ajouter, avec ou sans Infinite Inferno. Un détour de sa recherche de fichier lui donne une entrée à
// nous, dont la position dans l'archive n'est celle d'aucun fichier ; la lecture qui commence là reçoit
// les octets du mod. apparences.txt (look_alias.h) renvoie les fichiers non fournis vers ceux d'un autre Yo-kai.
#include "recomp.h"

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

// Le fichier d'un mod qui remplace `path`, ou l'ajoute. Faux : c'est celui du jeu.
bool data_overlay_file(const std::string &path, std::vector<uint8_t> &out);

void data_overlay_on_open(FILE *f, const std::filesystem::path &path);
void data_overlay_on_close(FILE *f);
bool data_overlay_tracks(FILE *f); // ce fichier contient un fichier remplacé
// Après une lecture (demande de n octets à la position pos, got lus par la CRT) : met dans buf ce qui vient
// des mods et renvoie le nombre d'octets valides.
size_t data_overlay_read(FILE *f, uint64_t pos, void *buf, size_t n, size_t got);
void data_overlay_install(RecompFn (*find)(uint32_t)); // pose le détour des fichiers ajoutés
void data_overlay_tick(); // thread du jeu : corrige les tables des fichiers une fois chargées

#endif // YW3MODLOADER_DATA_OVERLAY_H
