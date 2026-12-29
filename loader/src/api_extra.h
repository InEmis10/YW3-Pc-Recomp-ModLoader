#ifndef YW3MODLOADER_API_EXTRA_H
#define YW3MODLOADER_API_EXTRA_H

// Fonctions utilitaires de Yw3Api (version 5) :
//   - mémoire du jeu lue / écrite sans risque de plantage (adresse vérifiée) ;
//   - données persistantes du mod (Data\mods\yw3\<mod>\data.json) ;
//   - partage de pointeurs entre mods (un mod « bibliothèque » publie, les autres récupèrent) ;
//   - lecture d'un fichier de la ROM du joueur en mémoire ;
//   - CRC32 (identifiants des cartes et des modèles), dossier du mod.
#include <cstdint>

void api_extra_init(uint8_t *mem);

int api_mem_read(uint32_t arm_addr, void *out, uint32_t size);
int api_mem_write(uint32_t arm_addr, const void *in, uint32_t size);

int api_store_get(const char *key, char *out, int size);
int api_store_set(const char *key, const char *value);

int api_share(const char *name, void *ptr);
void *api_shared(const char *name);

void *api_rom_read(const char *path, uint32_t *size);
void api_free(void *p);

uint32_t api_crc32(const char *s);
const char *api_mod_dir(void);

#endif // YW3MODLOADER_API_EXTRA_H
