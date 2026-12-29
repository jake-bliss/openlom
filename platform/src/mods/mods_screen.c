#include "lom_enhanced.h"
#include "lom_mods.h"
#include "lom_storm.h"
#include "mods.h"
#include "mods_known.h"
#include "mods_shop.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { PATH_N = 1024, SHOWN = 34, SHORT = 24, FIX_SHOWN = 40, LINE = 40 };

typedef struct {
    lom_mod info;
    int on, broken, total, own;
    /* A mod that is part of the game files: shown on, and not switchable. */
    int fixed;
    uint64_t needs, after, clash, same;
    char problem[2 * LINE + 8];
} row;

typedef struct {
    char *key;
    int mod;
} member;

static char g_folder[PATH_N];
static row g_rows[LOM_MOD_LIMIT];
static int g_count;
static member *g_keys;
static size_t g_nkeys, g_capkeys;
static char *g_data;
static size_t g_len, g_cap;
static const lom_fix_info *g_fake_fixes;
static int g_nfake;
static int g_menu_dialog = -1, g_mods_dialog = -1;

static void say(const char *s)
{
    size_t n = strlen(s);
    if (g_len + n + 1 > g_cap) {
        size_t cap = (g_len + n + 1) * 2;
        char *t = realloc(g_data, cap);
        if (!t) return;
        g_data = t;
        g_cap = cap;
    }
    memcpy(g_data + g_len, s, n + 1);
    g_len += n;
}

static void say_number(int v)
{
    char t[16];
    snprintf(t, sizeof t, "%d ", v);
    say(t);
}

/* Mod text is untrusted and ends up inside a script string: printable ASCII with no quote or backslash. */
static void clean(char *out, size_t cap, const char *in)
{
    size_t n = 0;
    for (; *in && n + 1 < cap; in++) {
        unsigned char c = (unsigned char)*in;
        if (c >= 0x80 && c < 0xc0) continue;
        out[n++] = c == '"' ? '\'' : c == '\\' ? '/' : c >= 32 && c < 127 ? (char)c : '?';
    }
    out[n] = 0;
}

/* One quoted line of at most `width` characters, ending in "..." when text was left out. */
static void say_cut(const char *s, size_t width, int more)
{
    char t[1024];
    clean(t, sizeof t, s);
    if (width > LINE) width = LINE;
    if (strlen(t) > width || more) {
        size_t n = strlen(t);
        if (n > width - 3) n = width - 3;
        strcpy(t + n, "...");
    }
    say("\"");
    say(t);
    say("\"");
}

/* Where the next line starts: after the last space that fits. */
static size_t line_end(const char *s)
{
    size_t n = strlen(s);
    if (n <= LINE) return n;
    for (size_t i = LINE; i > LINE / 2; i--)
        if (s[i] == ' ') return i;
    return LINE;
}

static void say_line(const char *text, int second)
{
    char t[1024], first[LINE + 1];
    clean(t, sizeof t, text);
    size_t end = line_end(t);
    snprintf(first, sizeof first, "%.*s", (int)end, t);
    if (!second) {
        say_cut(first, LINE, 0);
        return;
    }
    const char *rest = t + end;
    say_cut(rest + strspn(rest, " "), LINE, 0);
}

static int find(const char *id)
{
    for (int i = 0; i < g_count; i++)
        if (!strcmp(g_rows[i].info.id, id)) return i;
    return -1;
}

static void note_key(void *user, const char *key)
{
    size_t n = strlen(key);
    if (!n || key[n - 1] == '\\') return;
    if (g_nkeys == g_capkeys) {
        size_t cap = g_capkeys ? g_capkeys * 2 : 256;
        member *t = realloc(g_keys, cap * sizeof *t);
        if (!t) return;
        g_keys = t;
        g_capkeys = cap;
    }
    g_keys[g_nkeys].key = SDL_strdup(key);
    g_keys[g_nkeys].mod = *(const int *)user;
    if (g_keys[g_nkeys].key) g_nkeys++;
}

static void add_row(const char *id, int on)
{
    if (g_count && g_rows[0].fixed && !strcmp(g_rows[0].info.id, id)) g_rows[0].on |= on;
    if (g_count == LOM_MOD_LIMIT || find(id) >= 0) return;
    int i = g_count++;
    row *r = &g_rows[i];
    memset(r, 0, sizeof *r);
    lom_mods_examine(g_folder, id, &r->info, note_key, &i);
    r->on = on;
}

static int by_name(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

/* What the game folder already holds gets a row of its own. `on` stays what the player's list says of that mod. */
static void add_files_row(void)
{
    const lom_files_state *files = lom_known_state();
    if (files->using_copy || files->game.kind == LOM_FILES_ORIGINAL) return;
    row *r = &g_rows[g_count++];
    memset(r, 0, sizeof *r);
    r->fixed = 1;
    lom_mod *m = &r->info;
    /* GS5R3 binds the keys itself, so both key parts are left out on it. */
    snprintf(m->description, sizeof m->description, "%s",
             !strcmp(files->game.id, "gs5r3") ? "It has its own keys, so the Enhanced key fixes do nothing with it."
                                              : "Some Enhanced fixes may not apply to these files.");
    if (files->game.kind == LOM_FILES_CHANGED) {
        snprintf(m->name, sizeof m->name, "Changed game files");
        return;
    }
    snprintf(m->id, sizeof m->id, "%s", files->game.id);
    snprintf(m->author, sizeof m->author, "Mantera");
    if (files->game.exact) snprintf(m->name, sizeof m->name, "%s: already in your game files", files->game.name);
    else snprintf(m->name, sizeof m->name, "%s (or another version of it)", files->game.name);
}

/* With `keep`, the mods already shown stay at their numbers, so choices not yet applied still fit them. */
static void scan(int keep)
{
    char ids[LOM_MOD_LIMIT][LOM_MOD_ID + 2];
    int was[LOM_MOD_LIMIT];
    int listed = keep ? g_count : lom_mods_read_list(g_folder, ids);
    for (int i = 0; keep && i < listed; i++) {
        snprintf(ids[i], sizeof ids[i], "%s", g_rows[i].info.id);
        was[i] = g_rows[i].on;
    }
    g_count = 0;
    add_files_row();
    for (int i = 0; i < listed; i++) add_row(ids[i], keep ? was[i] : 1);
    int n = 0;
    char **found = SDL_GlobDirectory(g_folder, "*", 0, &n);
    if (found) qsort(found, (size_t)n, sizeof *found, by_name);
    for (int i = 0; i < n; i++) {
        char path[PATH_N + LOM_MOD_ID + 8];
        SDL_PathInfo info;
        if (found[i][0] == '.' || strchr(found[i], '/') || strchr(found[i], '\\')) continue;
        snprintf(path, sizeof path, "%s/%s", g_folder, found[i]);
        if (SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY) add_row(found[i], 0);
    }
    SDL_free(found);
}

static int by_member(const void *a, const void *b)
{
    const member *x = a, *y = b;
    int c = strcmp(x->key, y->key);
    return c ? c : x->mod - y->mod;
}

static void relate_list(row *r, const char *list, uint64_t *mask, int needed)
{
    while (*list) {
        char id[LOM_MOD_ID + 1];
        size_t n = strcspn(list, ", \t");
        snprintf(id, sizeof id, "%.*s", (int)(n > LOM_MOD_ID ? LOM_MOD_ID : n), list);
        int j = n ? find(id) : -1;
        if (j >= 0) *mask |= 1ull << j;
        else if (n && needed && !r->broken) {
            r->broken = 1;
            snprintf(r->problem, sizeof r->problem, "Needs %.32s, which is not here", id);
        }
        list += n;
        list += strspn(list, ", \t");
    }
}

static void relate(void)
{
    for (int i = 0; i < g_count; i++) {
        row *r = &g_rows[i];
        if (r->fixed) continue;
        const char *why = lom_known_refuses(r->info.id, r->info.kind == LOM_MOD_TOTAL);
        if (why) {
            r->broken = 1;
            snprintf(r->problem, sizeof r->problem, "%s", why);
            continue;
        }
        if (r->info.problem[0]) {
            r->broken = 1;
            snprintf(r->problem, sizeof r->problem, "Cannot load: %.90s", r->info.problem);
            continue;
        }
        r->total = r->info.kind == LOM_MOD_TOTAL;
        r->own = r->info.own_saves;
        relate_list(r, r->info.requires_ids, &r->needs, 1);
        relate_list(r, r->info.conflicts, &r->clash, 0);
        relate_list(r, r->info.after, &r->after, 0);
    }
    for (int i = 0; i < g_count; i++)
        for (int j = 0; j < g_count; j++)
            if (g_rows[i].clash & (1ull << j)) g_rows[j].clash |= 1ull << i;
    if (g_nkeys) qsort(g_keys, g_nkeys, sizeof *g_keys, by_member);
    for (size_t first = 0, i = 1; i < g_nkeys; i++) {
        if (strcmp(g_keys[first].key, g_keys[i].key)) {
            first = i;
            continue;
        }
        for (size_t j = first; j < i; j++) {
            int a = g_keys[j].mod, b = g_keys[i].mod;
            if (a == b) continue;
            g_rows[a].same |= 1ull << b;
            g_rows[b].same |= 1ull << a;
        }
    }
    while (g_nkeys) SDL_free(g_keys[--g_nkeys].key);
}

static void say_mask(uint64_t mask)
{
    say("[");
    for (int j = 0; j < g_count; j++)
        if (mask & (1ull << j)) say_number(j);
    say("]");
}

#define EACH(name, ...)                \
    say("/" name "[");                 \
    for (int i = 0; i < g_count; i++) { \
        const row *r = &g_rows[i];     \
        (void)r;                       \
        __VA_ARGS__;                   \
    }                                  \
    say("]def\r\n")

static int fix_count(void) { return g_fake_fixes ? g_nfake : LOM_FIX_COUNT; }

static const lom_fix_info *fix_info(int id) { return g_fake_fixes ? &g_fake_fixes[id] : lom_fix_describe((lom_fix_id)id); }

static int unavailable(int i) { return !g_fake_fixes && lom_fix_unavailable((lom_fix_id)i) != NULL; }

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
    say("/om_fix[");
    for (int r = 0; r < n; r++) {
        int i = rows[r];
        say_number(i < 0 ? 0 : i < LOM_FIX_COUNT ? lom_fix_choice((lom_fix_id)i) : default_on(i));
    }
    say("]def\r\n/om_fno[");
    for (int r = 0; r < n; r++) say_number(rows[r] >= 0 && unavailable(rows[r]));
    say("]def\r\n");
}

/* The game's scripts have not run when the menu's data is written, so the Fixes screen asks again. */
static void write_fixes(const char *path)
{
    int n;
    int *rows = new_fix_rows(&n);
    g_len = 0;
    describe_choices(rows, n);
    SDL_free(rows);
    SDL_CreateDirectory(g_folder);
    if (!SDL_SaveFile(path, g_data, g_len)) SDL_Log("mods: cannot write %s", path);
}

/* The mode and the fixes are read each time, because the screen changes them without a restart. */
static void describe_fixes(void)
{
    int n;
    int *rows = new_fix_rows(&n);
    say("/om_mode ");
    say_number(lom_mode_get() == LOM_MODE_ENHANCED);
    say("def\r\n/om_fixes ");
    say_number(n);
    say("def\r\n/om_fpages ");
    say_number((n + FIX_ROWS - 1) / FIX_ROWS);
    say("def\r\n/om_fixid[");
    for (int r = 0; r < n; r++) say_number(rows[r] < 0 ? -1 : rows[r]);
    say("]def\r\n");
    describe_choices(rows, n);
    say("/om_fixname[");
    for (int r = 0; r < n; r++) {
        if (rows[r] >= 0) say_cut(fix_info(rows[r])->title, FIX_SHOWN, 0);
        else say(rows[r] == ROW_HEADING ? "\"Changes how the game plays - off by default\"" : "\"\"");
        say("\r\n");
    }
    say("]def\r\n");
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
    say("/om_ownmenu[");
    for (int i = 0; i < g_count; i++) {
        size_t len = 0;
        uint8_t *menu = g_rows[i].broken || g_rows[i].fixed ? 0 : lom_mods_menu_file(g_folder, g_rows[i].info.id, &len);
        say_number(menu && (!game || len != game_len || memcmp(menu, game, len)));
        free(menu);
    }
    say("]def\r\n");
    free(game);
}

/* The dialog to open for the key that reaches the Mods screen, given the top one, or -1. */
int lom_mods_key_dialog(int top)
{
    return top != -1 && top == g_menu_dialog ? g_mods_dialog : -1;
}

static void describe(void)
{
    g_len = 0;
    say("/om_n ");
    say_number(g_count);
    say("def\r\n");
    EACH("om_name", say_cut(r->info.name[0] ? r->info.name : r->info.id, SHOWN, 0));
    EACH("om_short", say_cut(r->info.name[0] ? r->info.name : r->info.id, SHORT, 0));
    EACH("om_info", {
        char t[320];
        snprintf(t, sizeof t, "%s%s%s%s", r->info.author, r->info.author[0] && r->info.version[0] ? ", " : "",
                 r->info.version[0] ? "version " : "", r->info.version);
        say_cut(t, LINE, 0);
    });
    EACH("om_desc1", say_line(r->info.description, 0));
    EACH("om_desc2", say_line(r->info.description, 1));
    EACH("om_problem1", say_line(r->problem, 0));
    EACH("om_problem2", say_line(r->problem, 1));
    EACH("om_broken", say_number(r->broken));
    EACH("om_fixed", say_number(r->fixed));
    EACH("om_going", say_number(g_folder[0] && lom_mods_marked(g_folder, r->info.id)));
    EACH("om_total", say_number(r->total));
    EACH("om_own", say_number(r->own));
    EACH("om_needs", say_mask(r->needs));
    EACH("om_after", say_mask(r->needs | r->after));
    EACH("om_rank", say_number(0));
    EACH("om_done", say_number(0));
    EACH("om_clash", say_mask(r->clash));
    EACH("om_same", say_mask(r->same));
    EACH("om_on0", say_number(r->on || r->fixed));
    EACH("om_on", say_number(r->on || r->fixed));
    EACH("om_order", say_number(i));
    say("/om_hasget ");
    say_number(g_folder[0] && lom_shop_offered());
    say("def\r\n/om_files ");
    say_number(lom_known_state()->using_copy ? 2 : lom_known_state()->game.kind != LOM_FILES_ORIGINAL);
    say("def\r\n");
    describe_menus();
    describe_fixes();
}

void lom_mods_screen_folder(const char *folder)
{
    g_folder[0] = 0;
    g_count = 0;
    if (folder && folder[0]) {
        int rooted = folder[0] == '/' || folder[0] == '\\' || folder[1] == ':';
        char *cwd = rooted ? NULL : SDL_GetCurrentDirectory();
        int n = snprintf(g_folder, sizeof g_folder, "%s%s", cwd ? cwd : "", folder);
        SDL_free(cwd);
        if (n >= (int)sizeof g_folder) g_folder[0] = 0;
    }
    if (g_folder[0]) scan(0);
    relate();
    describe();
}

const char *lom_mods_screen_data(size_t *len)
{
    describe();
    *len = g_len;
    return g_data ? g_data : "";
}

/* The list file is replaced whole, keeping the player's own comment lines. */
static int write_list(const int *order, int count)
{
    char path[PATH_N + 16], next[PATH_N + 24];
    size_t len = 0;
    snprintf(path, sizeof path, "%s/enabled.txt", g_folder);
    snprintf(next, sizeof next, "%s.new", path);
    g_len = 0;
    say("");
    char *old = SDL_LoadFile(path, &len);
    for (char *line = old; line && *line;) {
        size_t n = strcspn(line, "\r\n");
        char *end = line + n + strspn(line + n, "\r\n");
        line[n] = 0;
        if (line[strspn(line, " \t")] == '#') {
            say(line);
            say("\n");
        }
        line = end;
    }
    SDL_free(old);
    for (int i = 0; i < count; i++) {
        if (g_rows[order[i]].fixed && !(g_rows[order[i]].on && g_rows[order[i]].info.id[0])) continue;
        say(g_rows[order[i]].info.id);
        say("\n");
    }
    int ok = SDL_CreateDirectory(g_folder) && SDL_SaveFile(next, g_data, g_len) && SDL_RenamePath(next, path);
    describe();
    return ok;
}

static void apply(const char *p)
{
    int order[LOM_MOD_LIMIT], n = 0;
    while (*p == '-' && n < LOM_MOD_LIMIT) {
        char *end;
        long i = strtol(p + 1, &end, 10);
        if (end == p + 1 || i < 0 || i >= g_count) return;
        order[n++] = (int)i;
        p = end;
    }
    if (strcmp(p, ".gs") || !g_folder[0]) return;
    if (!write_list(order, n)) {
        SDL_Log("mods: cannot write the list in %s", g_folder);
        if (!lom_mods_unattended())
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Lords of Magic", "The list of mods could not be saved.", NULL);
    }
    lom_mods_restart();
}

static void open_folder(void)
{
    static uint64_t last;
    if (!g_folder[0] || !SDL_CreateDirectory(g_folder)) return;
    uint64_t now = SDL_GetTicks();
    if (last && now - last < 1000) return;
    last = now;
    char url[PATH_N * 3 + 16] = "file://";
    size_t n = strlen(url);
    if (g_folder[0] != '/') url[n++] = '/';
    for (const char *p = g_folder; *p; p++) {
        unsigned char c = (unsigned char)*p;
        if (SDL_isalnum(c) || strchr("-_.~/:", c)) url[n++] = (char)c;
        else if (c == '\\') url[n++] = '/';
        else n += (size_t)snprintf(url + n, 4, "%%%02X", c);
    }
    url[n] = 0;
    SDL_Log("mods: opening %s", url);
    if (!lom_mods_unattended() && !SDL_OpenURL(url)) SDL_Log("mods: cannot open the folder: %s", SDL_GetError());
}

static void open_help(void)
{
    static const char page[] = "https://lordsofmagic.net/modding/mods";
    SDL_Log("mods: opening %s", page);
    if (!lom_mods_unattended() && !SDL_OpenURL(page)) SDL_Log("mods: cannot open the help page: %s", SDL_GetError());
}

/* The screen says "Saved" only if the question it asked names a file that exists. */
static const char *saved(int ok)
{
    static char path[PATH_N + 16];
    if (!ok || !g_folder[0] || !SDL_CreateDirectory(g_folder)) return NULL;
    snprintf(path, sizeof path, "%s/.saved", g_folder);
    return SDL_SaveFile(path, "1\n", 2) ? path : NULL;
}

/* Whether the last change only begins at the next start. */
static int g_waits;

static const char *set_mode(const char *p)
{
    if ((*p != '0' && *p != '1') || strcmp(p + 1, ".gs")) return NULL;
    int ok = lom_mode_set(*p == '1' ? LOM_MODE_ENHANCED : LOM_MODE_CLASSIC);
    if (!ok) SDL_Log("mods: cannot save the mode");
    g_waits = 0;
    for (int i = 0; ok && i < LOM_FIX_COUNT; i++) g_waits |= lom_fix_waits((lom_fix_id)i);
    return saved(ok);
}

static const char *set_defaults(void)
{
    int ok = 1;
    g_waits = 0;
    for (int i = 0; ok && i < LOM_FIX_COUNT; i++) {
        ok = lom_fix_set((lom_fix_id)i, lom_fix_describe((lom_fix_id)i)->tag == LOM_FIX_CONVENIENCE);
        g_waits |= ok && lom_fix_waits((lom_fix_id)i);
    }
    if (!ok) SDL_Log("mods: cannot save the fixes");
    return saved(ok);
}

static const char *set_fix(const char *p)
{
    char *end;
    long i = strtol(p, &end, 10);
    if (end == p || i < 0 || i >= LOM_FIX_COUNT || *end != '-' || unavailable((int)i)) return NULL;
    if ((end[1] != '0' && end[1] != '1') || strcmp(end + 2, ".gs")) return NULL;
    int ok = lom_fix_set((lom_fix_id)i, end[1] == '1');
    if (!ok) SDL_Log("mods: cannot save the fix");
    g_waits = ok && lom_fix_waits((lom_fix_id)i);
    return saved(ok);
}

typedef struct {
    SDL_AtomicInt done;
    char path[PATH_N];
} picked;

static void SDLCALL took(void *user, const char *const *files, int filter)
{
    picked *p = user;
    (void)filter;
    if (!files) SDL_Log("mods: the file picker failed: %s", SDL_GetError());
    else if (files[0]) SDL_strlcpy(p->path, files[0], sizeof p->path);
    SDL_SetAtomicInt(&p->done, 1);
}

/* Unattended runs never open a picker; they name the folder in LOM_MODS_ADD. */
static const char *pick_mod(void)
{
    static picked p;
    SDL_zero(p);
    if (lom_mods_unattended()) {
        const char *v = getenv("LOM_MODS_ADD");
        return v ? v : "";
    }
    int n = 0;
    SDL_Window **windows = SDL_GetWindows(&n);
    static const SDL_DialogFileFilter filters[] = {{"Mods (zip, lompack or mod.ini)", "zip;lompack;ini"}};
    SDL_ShowOpenFileDialog(took, &p, n ? windows[0] : NULL, filters, 1, NULL, false);
    SDL_free(windows);
    while (!SDL_GetAtomicInt(&p.done)) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    return p.path;
}

/* The screen's data again, with what to tell the player, for the menu script to run. */
static void write_again(const char *told, const char *warn)
{
    char path[PATH_N + 16];
    describe();
    say("/om_told1 ");
    say_line(told, 0);
    say("def\r\n/om_told2 ");
    if (warn[0]) say_line(warn, 0);
    else say_line(told, 1);
    say("def\r\n");
    snprintf(path, sizeof path, "%s/.screen.gs", g_folder);
    if (!SDL_SaveFile(path, g_data, g_len)) SDL_Log("mods: cannot write %s", path);
}

static void add_mod(void)
{
    char told[256] = "", warn[64] = "", why[160];
    lom_mod mod;
    if (!g_folder[0] || !SDL_CreateDirectory(g_folder)) return;
    const char *chosen = pick_mod();
    if (!chosen[0]) {
    } else if (g_count == LOM_MOD_LIMIT) {
        snprintf(told, sizeof told, "No room for more mods");
    } else if (lom_mods_add(g_folder, chosen, &mod, why, sizeof why)) {
        snprintf(told, sizeof told, "Added %.40s", mod.name);
        snprintf(warn, sizeof warn, "Only add mods from people you trust");
        scan(1);
        relate();
    } else {
        snprintf(told, sizeof told, "%s", why);
    }
    if (told[0]) SDL_Log("mods: %s", told);
    write_again(told, warn);
}

static void remove_mod(const char *p)
{
    char *end, told[256] = "", warn[64] = "", why[160];
    long i = strtol(p, &end, 10);
    if (end == p || i < 0 || i >= g_count || strcmp(end, ".gs") || !g_folder[0] || g_rows[i].fixed) return;
    row gone = g_rows[i];
    const char *name = gone.info.name[0] ? gone.info.name : gone.info.id;
    int did = lom_mods_remove(g_folder, gone.info.id, lom_mods_in_use(gone.info.id), why, sizeof why);
    if (did == LOM_MOD_REMOVED) {
        snprintf(told, sizeof told, "Removed %.40s", name);
        if (gone.own) snprintf(warn, sizeof warn, "Its saved games are kept");
        memmove(g_rows + i, g_rows + i + 1, (size_t)(g_count - i - 1) * sizeof *g_rows);
        g_count--;
        scan(1);
        relate();
    } else if (did == LOM_MOD_MARKED) {
        snprintf(told, sizeof told, "Will be removed the next time you start the game");
    } else if (did == LOM_MOD_UNMARKED) {
        snprintf(told, sizeof told, "Kept %.40s", name);
    } else {
        snprintf(told, sizeof told, "%s", why);
    }
    SDL_Log("mods: %s", told);
    write_again(told, warn);
}

#define EACH_GET(name, ...)                      \
    say("/" name "[");                           \
    for (int i = 0; i < s->list.count; i++) {    \
        const lom_list_entry *e = &s->list.mods[i]; \
        (void)e;                                 \
        __VA_ARGS__;                             \
    }                                            \
    say("]def\r\n")

/* The Get mods screen's data, which its script runs after each step. */
static void write_shop(const char *path)
{
    const lom_shop *s = lom_shop_state();
    g_len = 0;
    say("/om_gn ");
    say_number(s->list.count);
    say("def\r\n/om_gbusy ");
    say_number(s->busy);
    say("def\r\n/om_gtold1 ");
    say_line(s->told1, 0);
    say("def\r\n/om_gtold2 ");
    if (s->told2[0]) say_cut(s->told2, LINE, 0);
    else say_line(s->told1, 1);
    say("def\r\n");
    EACH_GET("om_gwhy1", {
        const char *one = "", *two = "";
        lom_known_blocks(e->id, &one, &two);
        say_cut(one, LINE, 0);
    });
    EACH_GET("om_gwhy2", {
        const char *one = "", *two = "";
        lom_known_blocks(e->id, &one, &two);
        say_cut(two, LINE, 0);
    });
    EACH_GET("om_gname", say_cut(e->name, SHOWN, 0));
    EACH_GET("om_gtag", {
        int have = s->state[i] == LOM_SHOP_HAVE || (s->state[i] == LOM_SHOP_IN_FILES && !strcmp(e->id, lom_known_state()->game.id));
        say(have ? "\"Have\"" : s->state[i] == LOM_SHOP_UPDATE ? "\"New\"" : "\"\"");
    });
    EACH_GET("om_gby", {
        char t[320];
        snprintf(t, sizeof t, "%s%sversion %s", e->author, e->author[0] ? ", " : "", e->version);
        say_cut(t, LINE, 0);
    });
    EACH_GET("om_gcredit", say_cut(e->credit, LINE, 0));
    EACH_GET("om_gsize", {
        char t[96];
        snprintf(t, sizeof t, "Download %.1f MB, takes %.0f MB", (double)e->size / 1e6, (double)e->installed_size / 1e6);
        say_cut(t, LINE, 0);
    });
    EACH_GET("om_gcan", say_number(s->state[i]));
    EACH_GET("om_gsite", say_number(e->site[0] != 0));
    if (!SDL_SaveFile(path, g_data, g_len)) SDL_Log("mods: cannot write %s", path);
}

/* The Original files screen: up to eight lines, and the label of its one button or an empty string. */
static void write_originals(const char *path, const char *told)
{
    const lom_files_state *files = lom_known_state();
    char line[8][LINE + 1] = {{0}}, size[64];
    const char *button = "";
    int n = 0;
    SDL_CreateDirectory(g_folder);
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
    g_len = 0;
    for (int i = 0; i < 8; i++) {
        say("/om_ol");
        say_number(i);
        say_cut(line[i], LINE, 0);
        say("def\r\n");
    }
    say("/om_ob ");
    say_cut(button, LINE, 0);
    say("def\r\n");
    if (!SDL_SaveFile(path, g_data, g_len)) SDL_Log("mods: cannot write %s", path);
}

/* What the last press did: a message to show, after which the button restarts the game. */
static const char *g_changed;
static char g_why[96];

static void change_originals(void)
{
    if (g_changed) {
        lom_mods_restart();
        return;
    }
    if (lom_known_state()->using_copy) {
        g_changed = lom_known_stop_using() ? "The copies are removed." : "The copies could not be removed.";
    } else if (lom_known_use_found(g_why, sizeof g_why)) {
        g_changed = "The files are copied.";
    } else {
        g_changed = "Not copied. Is the disk full?";
    }
    SDL_Log("mods: %s", g_changed);
}

/* Esc or closing the window stops a download. Esc is taken, so that it does not also close the screen. */
static int cancel_pressed(void)
{
    SDL_Event events[32];
    SDL_PumpEvents();
    int n = SDL_PeepEvents(events, 32, SDL_PEEKEVENT, SDL_EVENT_KEY_DOWN, SDL_EVENT_KEY_DOWN), esc = 0;
    for (int i = 0; i < n; i++) esc |= events[i].key.key == SDLK_ESCAPE;
    if (esc) SDL_FlushEvent(SDL_EVENT_KEY_DOWN);
    return esc || SDL_HasEvent(SDL_EVENT_QUIT);
}

static void visit(const char *p)
{
    char *end;
    long i = strtol(p, &end, 10);
    const lom_shop *s = lom_shop_state();
    if (end == p || strcmp(end, ".gs") || i < 0 || i >= s->list.count || !s->list.mods[i].site[0]) return;
    SDL_Log("mods: opening %s", s->list.mods[i].site);
    if (!lom_mods_unattended() && !SDL_OpenURL(s->list.mods[i].site)) SDL_Log("mods: cannot open it: %s", SDL_GetError());
}

/* Mods installed or updated on the Get mods screen join the list without moving the ones shown. */
static void refresh(void)
{
    if (!g_folder[0]) return;
    scan(1);
    relate();
    write_again("", "");
}

/* The menu script reports what was pressed by asking whether a file of that name exists. */
const char *lom_mods_asked(const char *name)
{
    static char again[PATH_N + 16];
    if (!strncmp(name, "net", 3)) return lom_mods_net_asked ? lom_mods_net_asked(name) : NULL;
    if (!strcmp(name, "screen.gs")) {
        snprintf(again, sizeof again, "%s/.screen.gs", g_folder);
        return g_folder[0] ? again : NULL;
    }
    if (!strcmp(name, "get.gs")) {
        if (!g_folder[0]) return NULL;
        snprintf(again, sizeof again, "%s/.get.gs", g_folder);
        write_shop(again);
        return again;
    }
    if (!strcmp(name, "originals.gs")) {
        if (!g_folder[0]) return NULL;
        snprintf(again, sizeof again, "%s/.originals.gs", g_folder);
        write_originals(again, g_changed);
        return again;
    }
    /* Named only so the script knows the game is about to restart. */
    if (!strcmp(name, "do-originals.gs")) {
        int restart = g_changed != NULL;
        change_originals();
        return restart ? saved(1) : NULL;
    }
    if (!strcmp(name, "fixes.gs")) {
        if (!g_folder[0]) return NULL;
        snprintf(again, sizeof again, "%s/.fixes.gs", g_folder);
        write_fixes(again);
        return again;
    }
    if (!strcmp(name, "ready.gs")) lom_mods_ready();
    else if (!strcmp(name, "hooked.gs")) lom_mods_hooked();
    else if (!strncmp(name, "ids-", 4))
        sscanf(name + 4, "%d-%d", &g_menu_dialog, &g_mods_dialog);
    else if (!strcmp(name, "nomenu.gs"))
        SDL_Log("mods: this main menu script differs from the one openlom knows; the Mods button and mode switch are left out");
    else if (!strcmp(name, "nosysmenu.gs"))
        SDL_Log("mods: this system menu script differs from the one openlom knows; Game mode is left out of it");
    else if (!strcmp(name, "do-add.gs")) add_mod();
    else if (!strncmp(name, "do-remove-", 10)) remove_mod(name + 10);
    else if (!strcmp(name, "do-refresh.gs")) refresh();
    else if (!strcmp(name, "do-get.gs") && g_folder[0]) lom_shop_open(g_folder);
    else if (!strncmp(name, "do-install-", 11)) lom_shop_install(atoi(name + 11));
    else if (!strcmp(name, "do-step.gs")) lom_shop_step(cancel_pressed());
    else if (!strncmp(name, "do-site-", 8)) visit(name + 8);
    else if (!strncmp(name, "do-apply", 8)) apply(name + 8);
    else if (!strcmp(name, "do-folder.gs")) open_folder();
    else if (!strcmp(name, "do-help.gs")) open_help();
    else if (!strncmp(name, "do-mode-", 8)) return set_mode(name + 8);
    else if (!strncmp(name, "do-fix-", 7)) return set_fix(name + 7);
    else if (!strcmp(name, "do-defaults.gs")) return set_defaults();
    else if (!strcmp(name, "waits.gs")) return saved(g_waits);
    return NULL;
}
