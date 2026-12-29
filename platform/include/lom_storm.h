#ifndef LOM_STORM_H
#define LOM_STORM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int lom_storm_SFileOpenArchive(const char *name, int priority, int flags, int *out);
int lom_storm_SFileCloseArchive(int archive);
int lom_storm_SFileOpenFileEx(int archive, const char *name, int scope, int *out);
int lom_storm_SFileGetFileSize(int file, int *size_high);
int lom_storm_SFileReadFile(int file, void *buf, int bytes, int *bytes_read, int overlapped);
int lom_storm_SFileCloseFile(int file);
int lom_storm_SFileSetFilePointer(int file, int dist_low, int *dist_high, int method);

void lom_storm_set_path_resolver(int (*resolve)(const char *path, char *out, unsigned long out_size));
/* While `only` returns nonzero, an archive is opened through the resolver's answer alone. */
void lom_storm_set_resolve_only(int (*only)(void));

typedef struct {
    uint8_t *data;
    size_t size;
    char *tail;
    size_t tail_len;
    const char *closing;
    size_t closing_len;
} lom_storm_layer;

/* data replaces or adds the member and tail goes at its end; both come from malloc and the archive layer frees them.
   closing, which is not freed, takes the place of the member's last word if that word is "end". */
typedef void (*lom_storm_layer_fn)(const char *archive, const char *member, lom_storm_layer *out);

void lom_storm_set_layer(lom_storm_layer_fn layer);

/* swap is asked for each archive that opens, by its file name, and names another archive to read in its place or NULL. */
void lom_storm_set_swap(const char *(*swap)(const char *name));

/* An archive read by member name, apart from the ones the game has open. */
#define LOM_STORM_ANY_SHIFT UINT32_MAX
typedef struct lom_storm_pack lom_storm_pack;
lom_storm_pack *lom_storm_pack_open(const char *path);
int lom_storm_pack_has(const lom_storm_pack *pack, const char *member);
uint8_t *lom_storm_pack_read(const lom_storm_pack *pack, const char *member, size_t *len);
/* A member found by its two name hashes, as the bytes stored for it; NULL if there is none or the archive's sector
   size is not 512 << shift. The caller frees it. */
uint8_t *lom_storm_pack_stored(const lom_storm_pack *pack, uint32_t name1, uint32_t name2, uint32_t shift, size_t *packed,
                               uint32_t *size, uint32_t *flags);
void lom_storm_pack_close(lom_storm_pack *pack);

typedef struct {
    uint64_t files_opened, files_encrypted, files_fix_key;
    uint64_t sectors_plain, sectors_packed_stored, sectors_implode, sectors_pkware, sectors_zlib;
    uint64_t sectors_encrypted;
} lom_storm_stats;

void lom_storm_stats_get(lom_storm_stats *out, int reset);

#ifdef __cplusplus
}
#endif

#endif
