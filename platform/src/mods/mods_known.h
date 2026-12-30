#ifndef LOM_MODS_KNOWN_H
#define LOM_MODS_KNOWN_H

#include "lom_mods.h"
#include <stddef.h>
#include <stdint.h>

enum { LOM_FILES_ORIGINAL, LOM_FILES_MOD, LOM_FILES_CHANGED };
enum { LOM_KNOWN_PATH = LOM_PATH_N };

typedef struct {
    int kind, exact;
    const char *id, *name;
} lom_files_kind;

typedef struct {
    lom_files_kind game;
    /* Set while openlom's copy of the original files is read over the game folder. */
    int using_copy;
    /* Where original files were found, or empty strings. */
    char found_gs[LOM_KNOWN_PATH], found_pic[LOM_KNOWN_PATH];
    uint64_t found_bytes;
} lom_files_state;

/* Only reads the folder. */
void lom_known_look(const char *game, lom_files_kind *out);
/* The name of a mod that is known from a game folder's files, or NULL. */
const char *lom_known_name(const char *id);
/* Looks at the folder before the mods are read, so they can be refused. */
void lom_known_settle(const char *game, const char *player_mods);
/* Why a mod must stay off over these game files, or NULL. */
const char *lom_known_refuses(const char *id, int whole_game);
void lom_known_skipped(const char *name);
/* What to tell the player once about mods left off: returns 0 when there is nothing new. */
int lom_known_notice(char *out, size_t n);
/* Settles this run: the save setup, and the original copies to read over the game folder. */
const lom_mod_plan *lom_known_apply(const char *game, const char *player_mods, const lom_mod_plan *plan);
const lom_files_state *lom_known_state(void);
/* The copy of `archive` being read over the game folder, or NULL. */
const char *lom_known_copy(const char *archive);
/* Looks for untouched originals in the game folder, then in the other folders `lom_known_others` lists. */
void lom_known_find(void);
/* How the other installs on this computer are listed. `visit` returns 0 to go on. */
typedef int (*lom_known_visit)(void *ud, const char *dir);
void lom_known_others(void (*list)(lom_known_visit visit, void *ud));
/* Copies the found originals into openlom's own folder; the game folder is left as it is. Both take effect at the next
   start. */
int lom_known_use_found(char *why, size_t n);
int lom_known_stop_using(void);
/* The same copy for the next start only; the player's own choice is not changed. */
int lom_known_borrow_found(char *why, size_t n);
/* Whether this run reads a borrowed copy, and passing that on to a restart that is still the same match. */
int lom_known_borrowed(void);
void lom_known_keep_borrowed(void);
/* Whether the folder's files stand in the way of getting this mod, with two lines saying why. */
int lom_known_blocks(const char *id, const char **one, const char **two);
/* One line about what a folder's files hold, empty for original files. */
void lom_known_line(const char *game, char *out, size_t n);
/* A warning to show once, after lom_known_apply: returns 0 when there is none. */
int lom_known_warning(char *out, size_t n);

#endif
