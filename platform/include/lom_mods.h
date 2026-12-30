#ifndef LOM_MODS_H
#define LOM_MODS_H

#include <stdint.h>

/* What the enabled mods ask of the file layers. The strings live until the next lom_mods_init. */
typedef struct lom_mod_plan {
    int on, layers;
    const char *setup, *root;
    const char *const *layer;
    const char *names;
    /* A folder read over the game folder and under every mod, or NULL. */
    const char *base;
} lom_mod_plan;

typedef struct lom_mod_label {
    const char *name, *version, *id;
    /* 32 bytes over this mod's own files. */
    const uint8_t *hash;
} lom_mod_label;

/* What two players compare before a shared game. `hex` is 64 characters over the bytes of the mods this run applied,
   in load order, and is the same on every system. Art and sound mods count too: they cannot be shown to leave the game
   alone. The Enhanced mode and fixes are not part of it. `mods` lists the same mods, lowest first, for a refusal
   message. All of it lives until the next lom_mods_init. */
typedef struct lom_mods_print {
    const char *hex;
    int count;
    const lom_mod_label *mods;
    /* What the game folder's own files are: "" original, a known mod's id, or "-" for an unknown change. */
    const char *files;
} lom_mods_print;

const lom_mods_print *lom_mods_fingerprint(void);

#include <stddef.h>

enum { LOM_PATH_N = 1024 };

/* Set by online play when it is built in: its screens' script, added after the Mods menu's, and their actions. */
extern const char *(*lom_mods_net_script)(size_t *len);
extern const char *(*lom_mods_net_asked)(const char *name);

int lom_mods_menu_wanted(void);
const lom_mod_plan *lom_mods_init(const char *player_mods);

/* Safe start and restart: lom_mods_init behind a marker that a finished start removes. */
void lom_mods_boot_args(int *argc, char **argv);
void lom_mods_boot_game(const char *dir);
/* The game folder a mod package is built against. */
void lom_mods_add_game(const char *dir);
const lom_mod_plan *lom_mods_boot(const char *player_mods);
void lom_mods_ready(void);
void lom_mods_hooked(void);
void lom_mods_screen_folder(const char *folder);
const char *lom_mods_asked(const char *name);
void lom_mods_restart(void);
/* Whether this run uses a list of mods that online play asked for instead of the player's own. */
int lom_mods_overridden(void);
void lom_mods_boot_looked(void);
int lom_mods_key_dialog(int top);
void lom_mods_boot_exit(int code);

#endif
