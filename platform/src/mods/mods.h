#ifndef LOM_MODS_INTERNAL_H
#define LOM_MODS_INTERNAL_H

#include <stddef.h>
#include <stdint.h>

enum { LOM_MOD_ID = 64, LOM_MOD_LIMIT = 64 };
/* How many folders deep a file in an added mod may sit. */
enum { LOM_MOD_DEPTH = 32 };
enum { LOM_MOD_ART, LOM_MOD_DATA, LOM_MOD_TOTAL };
enum { LOM_MOD_MODE_ANY, LOM_MOD_MODE_CLASSIC, LOM_MOD_MODE_ENHANCED };

typedef struct {
    char id[LOM_MOD_ID + 1];
    char name[128], author[128], version[32], min_openlom[32], description[1024];
    char requires_ids[512], conflicts[512], after[512];
    int kind, own_saves, mode;
    char problem[256];
} lom_mod;

int lom_mod_id_ok(const char *id);
const char *lom_mod_version_problem(const char *min_openlom);
void lom_mod_parse(const char *text, size_t len, const char *folder, lom_mod *out);
int lom_mods_resolve(lom_mod *mods, int count, int *apply);

typedef void (*lom_mod_key)(void *user, const char *key);
void lom_mods_examine(const char *root, const char *id, lom_mod *out, lom_mod_key fn, void *user);
uint8_t *lom_mods_menu_file(const char *root, const char *id, size_t *len);
struct lom_fix_info;
void lom_mods_screen_fake_fixes(const struct lom_fix_info *fixes, int count);
int lom_mod_name_ok(const char *name);
int lom_mods_add(const char *mods, const char *chosen, lom_mod *mod, char *why, size_t n);
/* Adds a package that must be `id` at `version`, replacing an installed copy. Its saved games are elsewhere and stay.
   A copy this run is using waits beside it and takes its place at the next start. Returns 0 with the reason. */
enum { LOM_ADD_NEW = 1, LOM_ADD_SWAPPED, LOM_ADD_WAITS };
int lom_mods_add_listed(const char *mods, const char *chosen, const char *id, const char *version, int in_use, char *why, size_t n);
/* Takes a mod out of the folder and the list; its saved games are elsewhere and stay. A mod this run is using is only
   marked, and goes at the next start; asking again takes the mark back. Returns 0 with the reason in `why`. */
enum { LOM_MOD_REMOVED = 1, LOM_MOD_MARKED, LOM_MOD_UNMARKED };
int lom_mods_remove(const char *mods, const char *id, int in_use, char *why, size_t n);
int lom_mods_marked(const char *mods, const char *id);
void lom_mods_finish_removals(const char *mods);
int lom_mods_in_use(const char *id);
int lom_mods_read_list(const char *root, char ids[][LOM_MOD_ID + 2]);
const char *lom_mods_screen_data(size_t *len);
const char *lom_mods_menu_script(size_t *len);
const char *lom_mods_game_script(size_t *len);
int lom_mods_unattended(void);

#endif
