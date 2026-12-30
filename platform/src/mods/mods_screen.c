#include "lom_enhanced.h"
#include "lom_mods.h"
#include "lom_storm.h"
#include "mods.h"
#include "mods_known.h"
#include "mods_screen_internal.h"
#include "mods_shop.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *key;
    int mod;
} member;

char lom_mods_dir[LOM_PATH_N];
row lom_mods_rows[LOM_MOD_LIMIT];
int lom_mods_count;
static member *g_keys;
static size_t g_nkeys, g_capkeys;
static int g_menu_dialog = -1, g_mods_dialog = -1;

static int find(const char *id)
{
    for (int i = 0; i < lom_mods_count; i++)
        if (!strcmp(lom_mods_rows[i].info.id, id)) return i;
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
    if (lom_mods_count && lom_mods_rows[0].fixed && !strcmp(lom_mods_rows[0].info.id, id)) lom_mods_rows[0].on |= on;
    if (lom_mods_count == LOM_MOD_LIMIT || find(id) >= 0) return;
    int i = lom_mods_count++;
    row *r = &lom_mods_rows[i];
    memset(r, 0, sizeof *r);
    lom_mods_examine(lom_mods_dir, id, &r->info, note_key, &i);
    r->on = on;
}

static int by_name(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

/* What the game folder already holds gets a row of its own. `on` stays what the player's list says of that mod. */
static void add_files_row(void)
{
    const lom_files_state *files = lom_known_state();
    if (files->using_copy || files->game.kind == LOM_FILES_ORIGINAL) return;
    row *r = &lom_mods_rows[lom_mods_count++];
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
    int listed = keep ? lom_mods_count : lom_mods_read_list(lom_mods_dir, ids);
    for (int i = 0; keep && i < listed; i++) {
        snprintf(ids[i], sizeof ids[i], "%s", lom_mods_rows[i].info.id);
        was[i] = lom_mods_rows[i].on;
    }
    lom_mods_count = 0;
    add_files_row();
    for (int i = 0; i < listed; i++) add_row(ids[i], keep ? was[i] : 1);
    int n = 0;
    char **found = SDL_GlobDirectory(lom_mods_dir, "*", 0, &n);
    if (found) qsort(found, (size_t)n, sizeof *found, by_name);
    for (int i = 0; i < n; i++) {
        char path[LOM_PATH_N + LOM_MOD_ID + 8];
        SDL_PathInfo info;
        if (found[i][0] == '.' || strchr(found[i], '/') || strchr(found[i], '\\')) continue;
        snprintf(path, sizeof path, "%s/%s", lom_mods_dir, found[i]);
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
    for (int i = 0; i < lom_mods_count; i++) {
        row *r = &lom_mods_rows[i];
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
    for (int i = 0; i < lom_mods_count; i++)
        for (int j = 0; j < lom_mods_count; j++)
            if (lom_mods_rows[i].clash & (1ull << j)) lom_mods_rows[j].clash |= 1ull << i;
    if (g_nkeys) qsort(g_keys, g_nkeys, sizeof *g_keys, by_member);
    for (size_t first = 0, i = 1; i < g_nkeys; i++) {
        if (strcmp(g_keys[first].key, g_keys[i].key)) {
            first = i;
            continue;
        }
        for (size_t j = first; j < i; j++) {
            int a = g_keys[j].mod, b = g_keys[i].mod;
            if (a == b) continue;
            lom_mods_rows[a].same |= 1ull << b;
            lom_mods_rows[b].same |= 1ull << a;
        }
    }
    while (g_nkeys) SDL_free(g_keys[--g_nkeys].key);
}

/* The dialog to open for the key that reaches the Mods screen, given the top one, or -1. */
int lom_mods_key_dialog(int top)
{
    return top != -1 && top == g_menu_dialog ? g_mods_dialog : -1;
}

void lom_mods_screen_folder(const char *folder)
{
    lom_mods_dir[0] = 0;
    lom_mods_count = 0;
    if (folder && folder[0]) {
        int rooted = folder[0] == '/' || folder[0] == '\\' || folder[1] == ':';
        char *cwd = rooted ? NULL : SDL_GetCurrentDirectory();
        int n = snprintf(lom_mods_dir, sizeof lom_mods_dir, "%s%s", cwd ? cwd : "", folder);
        SDL_free(cwd);
        if (n >= (int)sizeof lom_mods_dir) lom_mods_dir[0] = 0;
    }
    if (lom_mods_dir[0]) scan(0);
    relate();
    lom_mods_describe();
}

const char *lom_mods_screen_data(size_t *len)
{
    lom_mods_describe();
    *len = lom_mods_text_len;
    return lom_mods_text ? lom_mods_text : "";
}

/* The list file is replaced whole, keeping the player's own comment lines. */
static int write_list(const int *order, int count)
{
    char path[LOM_PATH_N + 16], next[LOM_PATH_N + 24];
    size_t len = 0;
    snprintf(path, sizeof path, "%s/enabled.txt", lom_mods_dir);
    snprintf(next, sizeof next, "%s.new", path);
    lom_mods_text_len = 0;
    lom_mods_say("");
    char *old = SDL_LoadFile(path, &len);
    for (char *line = old; line && *line;) {
        size_t n = strcspn(line, "\r\n");
        char *end = line + n + strspn(line + n, "\r\n");
        line[n] = 0;
        if (line[strspn(line, " \t")] == '#') {
            lom_mods_say(line);
            lom_mods_say("\n");
        }
        line = end;
    }
    SDL_free(old);
    for (int i = 0; i < count; i++) {
        if (lom_mods_rows[order[i]].fixed && !(lom_mods_rows[order[i]].on && lom_mods_rows[order[i]].info.id[0])) continue;
        lom_mods_say(lom_mods_rows[order[i]].info.id);
        lom_mods_say("\n");
    }
    int ok = SDL_CreateDirectory(lom_mods_dir) && SDL_SaveFile(next, lom_mods_text, lom_mods_text_len) && SDL_RenamePath(next, path);
    lom_mods_describe();
    return ok;
}

static void apply(const char *p)
{
    int order[LOM_MOD_LIMIT], n = 0;
    while (*p == '-' && n < LOM_MOD_LIMIT) {
        char *end;
        long i = strtol(p + 1, &end, 10);
        if (end == p + 1 || i < 0 || i >= lom_mods_count) return;
        order[n++] = (int)i;
        p = end;
    }
    if (strcmp(p, ".gs") || !lom_mods_dir[0]) return;
    if (!write_list(order, n)) {
        SDL_Log("mods: cannot write the list in %s", lom_mods_dir);
        if (!lom_mods_unattended())
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Lords of Magic", "The list of mods could not be saved.", NULL);
    }
    lom_mods_restart();
}

static void open_folder(void)
{
    static uint64_t last;
    if (!lom_mods_dir[0] || !SDL_CreateDirectory(lom_mods_dir)) return;
    uint64_t now = SDL_GetTicks();
    if (last && now - last < 1000) return;
    last = now;
    char url[LOM_PATH_N * 3 + 16] = "file://";
    size_t n = strlen(url);
    if (lom_mods_dir[0] != '/') url[n++] = '/';
    for (const char *p = lom_mods_dir; *p; p++) {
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
    static char path[LOM_PATH_N + 16];
    if (!ok || !lom_mods_dir[0] || !SDL_CreateDirectory(lom_mods_dir)) return NULL;
    snprintf(path, sizeof path, "%s/.saved", lom_mods_dir);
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
    if (end == p || i < 0 || i >= LOM_FIX_COUNT || *end != '-' || lom_mods_fix_unavailable((int)i)) return NULL;
    if ((end[1] != '0' && end[1] != '1') || strcmp(end + 2, ".gs")) return NULL;
    int ok = lom_fix_set((lom_fix_id)i, end[1] == '1');
    if (!ok) SDL_Log("mods: cannot save the fix");
    g_waits = ok && lom_fix_waits((lom_fix_id)i);
    return saved(ok);
}

typedef struct {
    SDL_AtomicInt done;
    char path[LOM_PATH_N];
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

static void add_mod(void)
{
    char told[256] = "", warn[64] = "", why[160];
    lom_mod mod;
    if (!lom_mods_dir[0] || !SDL_CreateDirectory(lom_mods_dir)) return;
    const char *chosen = pick_mod();
    if (!chosen[0]) {
    } else if (lom_mods_count == LOM_MOD_LIMIT) {
        snprintf(told, sizeof told, "No room for more mods");
    } else if (lom_mods_add(lom_mods_dir, chosen, &mod, why, sizeof why)) {
        snprintf(told, sizeof told, "Added %.40s", mod.name);
        snprintf(warn, sizeof warn, "Only add mods from people you trust");
        scan(1);
        relate();
    } else {
        snprintf(told, sizeof told, "%s", why);
    }
    if (told[0]) SDL_Log("mods: %s", told);
    lom_mods_write_again(told, warn);
}

static void remove_mod(const char *p)
{
    char *end, told[256] = "", warn[64] = "", why[160];
    long i = strtol(p, &end, 10);
    if (end == p || i < 0 || i >= lom_mods_count || strcmp(end, ".gs") || !lom_mods_dir[0] || lom_mods_rows[i].fixed) return;
    row gone = lom_mods_rows[i];
    const char *name = gone.info.name[0] ? gone.info.name : gone.info.id;
    int did = lom_mods_remove(lom_mods_dir, gone.info.id, lom_mods_in_use(gone.info.id), why, sizeof why);
    if (did == LOM_MOD_REMOVED) {
        snprintf(told, sizeof told, "Removed %.40s", name);
        if (gone.own) snprintf(warn, sizeof warn, "Its saved games are kept");
        memmove(lom_mods_rows + i, lom_mods_rows + i + 1, (size_t)(lom_mods_count - i - 1) * sizeof *lom_mods_rows);
        lom_mods_count--;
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
    lom_mods_write_again(told, warn);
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
    if (!lom_mods_dir[0]) return;
    scan(1);
    relate();
    lom_mods_write_again("", "");
}

/* The menu script reports what was pressed by asking whether a file of that name exists. */
const char *lom_mods_asked(const char *name)
{
    static char again[LOM_PATH_N + 16];
    if (!strncmp(name, "net", 3)) return lom_mods_net_asked ? lom_mods_net_asked(name) : NULL;
    if (!strcmp(name, "screen.gs")) {
        snprintf(again, sizeof again, "%s/.screen.gs", lom_mods_dir);
        return lom_mods_dir[0] ? again : NULL;
    }
    if (!strcmp(name, "get.gs")) {
        if (!lom_mods_dir[0]) return NULL;
        snprintf(again, sizeof again, "%s/.get.gs", lom_mods_dir);
        lom_mods_write_shop(again);
        return again;
    }
    if (!strcmp(name, "originals.gs")) {
        if (!lom_mods_dir[0]) return NULL;
        snprintf(again, sizeof again, "%s/.originals.gs", lom_mods_dir);
        lom_mods_write_originals(again, g_changed);
        return again;
    }
    /* Named only so the script knows the game is about to restart. */
    if (!strcmp(name, "do-originals.gs")) {
        int restart = g_changed != NULL;
        change_originals();
        return restart ? saved(1) : NULL;
    }
    if (!strcmp(name, "fixes.gs")) {
        if (!lom_mods_dir[0]) return NULL;
        snprintf(again, sizeof again, "%s/.fixes.gs", lom_mods_dir);
        lom_mods_write_fixes(again);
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
    else if (!strcmp(name, "do-get.gs") && lom_mods_dir[0]) lom_shop_open(lom_mods_dir);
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
