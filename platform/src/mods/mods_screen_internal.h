#ifndef LOM_MODS_SCREEN_INTERNAL_H
#define LOM_MODS_SCREEN_INTERNAL_H

#include "lom_mods.h"
#include "mods.h"
#include <stddef.h>
#include <stdint.h>

enum { LINE = 40 };

typedef struct {
    lom_mod info;
    int on, broken, total, own;
    /* A mod that is part of the game files: shown on, and not switchable. */
    int fixed;
    uint64_t needs, after, clash, same;
    char problem[2 * LINE + 8];
} row;

extern char *lom_mods_text;
extern size_t lom_mods_text_len;

void lom_mods_say(const char *s);
void lom_mods_say_number(int v);
void lom_mods_say_cut(const char *s, size_t width, int more);
void lom_mods_say_line(const char *text, int second);

extern char lom_mods_dir[LOM_PATH_N];
extern row lom_mods_rows[LOM_MOD_LIMIT];
extern int lom_mods_count;

void lom_mods_describe(void);
int lom_mods_fix_unavailable(int i);
void lom_mods_write_fixes(const char *path);
void lom_mods_write_again(const char *told, const char *warn);
void lom_mods_write_shop(const char *path);
void lom_mods_write_originals(const char *path, const char *told);

#endif
