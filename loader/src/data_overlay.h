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
// suivantes, à la suite) reçoit les octets du mod. Rien ne se passe sans copie Infinite Inferno : le
// jeu applique alors lui-même les mods.
#include <cstdint>
#include <cstdio>
#include <filesystem>

void data_overlay_on_open(FILE *f, const std::filesystem::path &path);
void data_overlay_on_close(FILE *f);
bool data_overlay_tracks(FILE *f); // ce fichier contient un fichier remplacé
// Après une lecture de n octets à la position pos : remplace ce qui tombe dans un fichier remplacé.
void data_overlay_patch(FILE *f, uint64_t pos, void *buf, size_t n);
// Lecture d'un fichier de taille différente : remplit buf (demande de n octets à pos, got lus par la
// CRT) et renvoie le nombre d'octets valides, ou got si ce n'est pas le cas.
size_t data_overlay_serve(FILE *f, uint64_t pos, void *buf, size_t n, size_t got);
void data_overlay_tick(); // thread du jeu : corrige les tables des fichiers une fois chargées

#endif // YW3MODLOADER_DATA_OVERLAY_H
