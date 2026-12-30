#include "lom_enhanced.h"
#include "lom_storm.h"
#include "mods_known.h"
#include "mods_screen_internal.h"
#include "mods_shop.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SHOWN = 34, SHORT = 24, FIX_SHOWN = 40 };

static const lom_fix_info *g_fake_fixes;
static int g_nfake;

static void say_mask(uint64_t mask)
{
    lom_mods_say("[");
    for (int j = 0; j < lom_mods_count; j++)
        if (mask & (1ull << j)) lom_mods_say_number(j);
    lom_mods_say("]");
}

#define EACH(name, ...)                \
    lom_mods_say("/" name "[");                 \
    for (int i = 0; i < lom_mods_count; i++) { \
        const row *r = &lom_mods_rows[i];     \
        (void)r;                       \
        __VA_ARGS__;                   \
    }                                  \
    lom_mods_say("]def\r\n")

static int fix_count(void) { return g_fake_fixes ? g_nfake : LOM_FIX_COUNT; }

static const lom_fix_info *fix_info(int id) { return g_fake_fixes ? &g_fake_fixes[id] : lom_fix_describe((lom_fix_id)id); }

int lom_mods_fix_unavailable(int i) { return !g_fake_fixes && lom_fix_unavailable((lom_fix_id)i) != NULL; }

/* FIX_ROWS is the om_frows of the menu script. */
enum { FIX_ROWS = 10, ROW_HEADING = -1, ROW_BLANK = -2 };

static int default_on(int id) { return fix_info(id)->tag == LOM_FIX_CONVENIENCE; }

/* The fixes that change how the game plays come last, under a heading that is repeated on each of their pages. */
static int fix_rows(int *rows)
{
    int n = 0, under_heading = 0;
    for (int tag = LOM_FIX_CONVENIENCE; tag <= LOM_FIX_BALANCE; tag++)
        for (int i = 0; i < fix_count(); i++) {
            if ((int)fix_info(i)->tag != tag) continue;
            if (tag == LOM_FIX_BALANCE && (!under_heading || n % FIX_ROWS == 0)) {
                if (n % FIX_ROWS == FIX_ROWS - 1) rows[n++] = ROW_BLANK;
                if (n % FIX_ROWS != 0) rows[n++] = ROW_BLANK;
                if (n % FIX_ROWS == FIX_ROWS - 1) rows[n++] = ROW_BLANK;
                rows[n++] = ROW_HEADING;
                under_heading = 1;
            }
            rows[n++] = i;
        }
    return n;
}

static int *new_fix_rows(int *count)
{
    int *rows = SDL_malloc(((size_t)fix_count() * 2 + FIX_ROWS) * sizeof *rows);
    *count = rows ? fix_rows(rows) : 0;
    return rows;
}

static void describe_choices(const int *rows, int n)
{
    lom_mods_say("/om_fix[");
    for (int r = 0; r < n; r++) {
        int i = rows[r];
        lom_mods_say_number(i < 0 ? 0 : i < LOM_FIX_COUNT ? lom_fix_choice((lom_fix_id)i) : default_on(i));
    }
    lom_mods_say("]def\r\n/om_fno[");
    for (int r = 0; r < n; r++) lom_mods_say_number(rows[r] >= 0 && lom_mods_fix_unavailable(rows[r]));
    lom_mods_say("]def\r\n");
}

/* The game's scripts have not run when the menu's data is written, so the Fixes screen asks again. */
void lom_mods_write_fixes(const char *path)
{
    int n;
    int *rows = new_fix_rows(&n);
    lom_mods_text_len = 0;
    describe_choices(rows, n);
    SDL_free(rows);
    SDL_CreateDirectory(lom_mods_dir);
    if (!SDL_SaveFile(path, lom_mods_text, lom_mods_text_len)) SDL_Log("mods: cannot write %s", path);
}

/* The mode and the fixes are read each time, because the screen changes them without a restart. */
static void describe_fixes(void)
{
    int n;
    int *rows = new_fix_rows(&n);
    lom_mods_say("/om_mode ");
    lom_mods_say_number(lom_mode_get() == LOM_MODE_ENHANCED);
    lom_mods_say("def\r\n/om_fixes ");
    lom_mods_say_number(n);
    lom_mods_say("def\r\n/om_fpages ");
    lom_mods_say_number((n + FIX_ROWS - 1) / FIX_ROWS);
    lom_mods_say("def\r\n/om_fixid[");
    for (int r = 0; r < n; r++) lom_mods_say_number(rows[r] < 0 ? -1 : rows[r]);
    lom_mods_say("]def\r\n");
    describe_choices(rows, n);
    lom_mods_say("/om_fixname[");
    for (int r = 0; r < n; r++) {
        if (rows[r] >= 0) lom_mods_say_cut(fix_info(rows[r])->title, FIX_SHOWN, 0);
        else lom_mods_say(rows[r] == ROW_HEADING ? "\"Changes how the game plays - off by default\"" : "\"\"");
        lom_mods_say("\r\n");
    }
    lom_mods_say("]def\r\n");
    SDL_free(rows);
}

void lom_mods_screen_fake_fixes(const lom_fix_info *fixes, int count)
{
    g_fake_fixes = fixes;
    g_nfake = count;
}

/* Whether each mod brings a main menu that differs from the game's; unknown counts as different. */
static void describe_menus(void)
{
    lom_storm_pack *pack = lom_storm_pack_open("gs.mpq");
    size_t game_len = 0;
    uint8_t *game = lom_storm_pack_read(pack, "gs\\dlg\\newdlg.gs", &game_len);
    lom_storm_pack_close(pack);
    lom_mods_say("/om_ownmenu[");
    for (int i = 0; i < lom_mods_count; i++) {
        size_t len = 0;
        uint8_t *menu = lom_mods_rows[i].broken || lom_mods_rows[i].fixed ? 0 : lom_mods_menu_file(lom_mods_dir, lom_mods_rows[i].info.id, &len);
        lom_mods_say_number(menu && (!game || len != game_len || memcmp(menu, game, len)));
        free(menu);
    }
    lom_mods_say("]def\r\n");
    free(game);
}

void lom_mods_describe(void)
{
    lom_mods_text_len = 0;
    lom_mods_say("/om_n ");
    lom_mods_say_number(lom_mods_count);
    lom_mods_say("def\r\n");
    EACH("om_name", lom_mods_say_cut(r->info.name[0] ? r->info.name : r->info.id, SHOWN, 0));
    EACH("om_short", lom_mods_say_cut(r->info.name[0] ? r->info.name : r->info.id, SHORT, 0));
    EACH("om_info", {
        char t[320];
        snprintf(t, sizeof t, "%s%s%s%s", r->info.author, r->info.author[0] && r->info.version[0] ? ", " : "",
                 r->info.version[0] ? "version " : "", r->info.version);
        lom_mods_say_cut(t, LINE, 0);
    });
    EACH("om_desc1", lom_mods_say_line(r->info.description, 0));
    EACH("om_desc2", lom_mods_say_line(r->info.description, 1));
    EACH("om_problem1", lom_mods_say_line(r->problem, 0));
    EACH("om_problem2", lom_mods_say_line(r->problem, 1));
    EACH("om_broken", lom_mods_say_number(r->broken));
    EACH("om_fixed", lom_mods_say_number(r->fixed));
    EACH("om_going", lom_mods_say_number(lom_mods_dir[0] && lom_mods_marked(lom_mods_dir, r->info.id)));
    EACH("om_total", lom_mods_say_number(r->total));
    EACH("om_own", lom_mods_say_number(r->own));
    EACH("om_needs", say_mask(r->needs));
    EACH("om_after", say_mask(r->needs | r->after));
    EACH("om_rank", lom_mods_say_number(0));
    EACH("om_done", lom_mods_say_number(0));
    EACH("om_clash", say_mask(r->clash));
    EACH("om_same", say_mask(r->same));
    EACH("om_on0", lom_mods_say_number(r->on || r->fixed));
    EACH("om_on", lom_mods_say_number(r->on || r->fixed));
    EACH("om_order", lom_mods_say_number(i));
    lom_mods_say("/om_hasget ");
    lom_mods_say_number(lom_mods_dir[0] && lom_shop_offered());
    lom_mods_say("def\r\n/om_files ");
    lom_mods_say_number(lom_known_state()->using_copy ? 2 : lom_known_state()->game.kind != LOM_FILES_ORIGINAL);
    lom_mods_say("def\r\n");
    describe_menus();
    describe_fixes();
}

/* The screen's data again, with what to tell the player, for the menu script to run. */
void lom_mods_write_again(const char *told, const char *warn)
{
    char path[LOM_PATH_N + 16];
    lom_mods_describe();
    lom_mods_say("/om_told1 ");
    lom_mods_say_line(told, 0);
    lom_mods_say("def\r\n/om_told2 ");
    if (warn[0]) lom_mods_say_line(warn, 0);
    else lom_mods_say_line(told, 1);
    lom_mods_say("def\r\n");
    snprintf(path, sizeof path, "%s/.screen.gs", lom_mods_dir);
    if (!SDL_SaveFile(path, lom_mods_text, lom_mods_text_len)) SDL_Log("mods: cannot write %s", path);
}

#define EACH_GET(name, ...)                      \
    lom_mods_say("/" name "[");                           \
    for (int i = 0; i < s->list.count; i++) {    \
        const lom_list_entry *e = &s->list.mods[i]; \
        (void)e;                                 \
        __VA_ARGS__;                             \
    }                                            \
    lom_mods_say("]def\r\n")

/* The Get mods screen's data, which its script runs after each step. */
void lom_mods_write_shop(const char *path)
{
    const lom_shop *s = lom_shop_state();
    lom_mods_text_len = 0;
    lom_mods_say("/om_gn ");
    lom_mods_say_number(s->list.count);
    lom_mods_say("def\r\n/om_gbusy ");
    lom_mods_say_number(s->busy);
    lom_mods_say("def\r\n/om_gtold1 ");
    lom_mods_say_line(s->told1, 0);
    lom_mods_say("def\r\n/om_gtold2 ");
    if (s->told2[0]) lom_mods_say_cut(s->told2, LINE, 0);
    else lom_mods_say_line(s->told1, 1);
    lom_mods_say("def\r\n");
    EACH_GET("om_gwhy1", {
        const char *one = "", *two = "";
        lom_known_blocks(e->id, &one, &two);
        lom_mods_say_cut(one, LINE, 0);
    });
    EACH_GET("om_gwhy2", {
        const char *one = "", *two = "";
        lom_known_blocks(e->id, &one, &two);
        lom_mods_say_cut(two, LINE, 0);
    });
    EACH_GET("om_gname", lom_mods_say_cut(e->name, SHOWN, 0));
    EACH_GET("om_gtag", {
        int have = s->state[i] == LOM_SHOP_HAVE || (s->state[i] == LOM_SHOP_IN_FILES && !strcmp(e->id, lom_known_state()->game.id));
        lom_mods_say(have ? "\"Have\"" : s->state[i] == LOM_SHOP_UPDATE ? "\"New\"" : "\"\"");
    });
    EACH_GET("om_gby", {
        char t[320];
        snprintf(t, sizeof t, "%s%sversion %s", e->author, e->author[0] ? ", " : "", e->version);
        lom_mods_say_cut(t, LINE, 0);
    });
    EACH_GET("om_gcredit", lom_mods_say_cut(e->credit, LINE, 0));
    EACH_GET("om_gsize", {
        char t[96];
        snprintf(t, sizeof t, "Download %.1f MB, takes %.0f MB", (double)e->size / 1e6, (double)e->installed_size / 1e6);
        lom_mods_say_cut(t, LINE, 0);
    });
    EACH_GET("om_gcan", lom_mods_say_number(s->state[i]));
    EACH_GET("om_gsite", lom_mods_say_number(e->site[0] != 0));
    if (!SDL_SaveFile(path, lom_mods_text, lom_mods_text_len)) SDL_Log("mods: cannot write %s", path);
}

/* The Original files screen: up to eight lines, and the label of its one button or an empty string. */
void lom_mods_write_originals(const char *path, const char *told)
{
    const lom_files_state *files = lom_known_state();
    char line[8][LINE + 1] = {{0}}, size[64];
    const char *button = "";
    int n = 0;
    SDL_CreateDirectory(lom_mods_dir);
#define LINE_OF(...) snprintf(line[n++], sizeof line[0], __VA_ARGS__)
    if (told) {
        LINE_OF("%s", told);
        LINE_OF("Close the game and open it again,");
        LINE_OF("or press Restart.");
        button = "Restart";
    } else if (files->using_copy) {
        LINE_OF("openlom reads its own copies of the");
        LINE_OF("original files, so mods can be switched");
        LINE_OF("on and off. Your game folder is not");
        LINE_OF("changed.");
        button = "Stop";
    } else {
        lom_known_find();
        if (files->found_gs[0]) {
            snprintf(size, sizeof size, "The copies take %.0f MB.", (double)files->found_bytes / 1e6);
            LINE_OF("The untouched originals were found.");
            LINE_OF("openlom can copy them into its own");
            LINE_OF("folder, so mods can be switched on and");
            LINE_OF("off. Your game folder is not changed.");
            LINE_OF("Games saved with this mod need it on.");
            LINE_OF("Its maps stay listed without it.");
            LINE_OF("%s", size);
            button = "Use them";
        } else {
            LINE_OF("No untouched originals were found.");
            LINE_OF("To get them back:");
            LINE_OF("Steam: right-click the game, then");
            LINE_OF("Properties, Installed Files, Verify.");
            LINE_OF("GOG: repair or reinstall the game.");
            LINE_OF("Then add the mod from Get mods.");
        }
    }
#undef LINE_OF
    lom_mods_text_len = 0;
    for (int i = 0; i < 8; i++) {
        lom_mods_say("/om_ol");
        lom_mods_say_number(i);
        lom_mods_say_cut(line[i], LINE, 0);
        lom_mods_say("def\r\n");
    }
    lom_mods_say("/om_ob ");
    lom_mods_say_cut(button, LINE, 0);
    lom_mods_say("def\r\n");
    if (!SDL_SaveFile(path, lom_mods_text, lom_mods_text_len)) SDL_Log("mods: cannot write %s", path);
}
