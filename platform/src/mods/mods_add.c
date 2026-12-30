#include "mods.h"
#include "mods_known.h"
#include "mods_pack.h"
#include "lom_mods.h"
#include "mods_zip.h"
#include "lom_platform.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { FILES = 20000, INI = 65536 };
static const uint64_t ONE = 1ull << 30, ALL = 4ull << 30;
static const size_t RECIPE_MAX = 16u << 20, CHANGES_MAX = 256u << 20;
static char g_game[LOM_PATH_N];
typedef struct {
    const char *id, *version;
    int in_use, added;
} listed;


void lom_mods_add_game(const char *dir)
{
    snprintf(g_game, sizeof g_game, "%s", dir ? dir : "");
}

typedef struct {
    char *source;
    int dir, entry;
} item;

typedef struct {
    item *items;
    int count, cap;
    uint64_t bytes;
    char *why;
    size_t why_n;
} tree;

typedef struct {
    tree *t;
    char rel[LOM_PATH_N];
    int depth;
} walk;

static int refuse(char *why, size_t n, const char *what, const char *name)
{
    snprintf(why, n, "%s%s%.60s", what, name ? ": " : "", name ? name : "");
    return 0;
}

/* A name has to be usable on every system the game runs on, whichever one the mod was made on. */
int lom_mod_name_ok(const char *name)
{
    static const char *const reserved[] = {"con", "prn", "aux", "nul"};
    size_t n = strlen(name), stem = strcspn(name, ".");
    if (!n || n > 200 || name[n - 1] == '.' || name[n - 1] == ' ') return 0;
    for (size_t i = 0; i < n; i++)
        if ((unsigned char)name[i] < 32 || strchr("\\/:*?\"<>|", name[i])) return 0;
    while (stem && name[stem - 1] == ' ') stem--;
    for (size_t i = 0; i < SDL_arraysize(reserved); i++)
        if (stem == 3 && !SDL_strncasecmp(name, reserved[i], 3)) return 0;
    if (stem == 4 && (!SDL_strncasecmp(name, "com", 3) || !SDL_strncasecmp(name, "lpt", 3)) && name[3] >= '0' && name[3] <= '9')
        return 0;
    return 1;
}

static int add_item(tree *t, const char *rel, int dir, int entry)
{
    if (t->count == t->cap) {
        int cap = t->cap ? t->cap * 2 : 256;
        item *items = realloc(t->items, (size_t)cap * sizeof *items);
        if (!items) return 0;
        t->items = items;
        t->cap = cap;
    }
    item *it = &t->items[t->count];
    it->source = SDL_strdup(rel);
    it->dir = dir;
    it->entry = entry;
    if (!it->source) return 0;
    t->count++;
    return 1;
}

static void free_tree(tree *t)
{
    for (int i = 0; i < t->count; i++) SDL_free(t->items[i].source);
    free(t->items);
}

/* Hidden files are left behind: they are the system's or a tool's, and the game never reads them. */
static SDL_EnumerationResult SDLCALL look(void *user, const char *dirname, const char *name)
{
    walk *w = user;
    tree *t = w->t;
    char path[LOM_PATH_N], rel[LOM_PATH_N];
    SDL_PathInfo info;
    if (name[0] == '.') return SDL_ENUM_CONTINUE;
    if (snprintf(path, sizeof path, "%s%s", dirname, name) >= (int)sizeof path ||
        snprintf(rel, sizeof rel, "%s%s", w->rel, name) >= (int)sizeof rel - 1) {
        refuse(t->why, t->why_n, "A file path is too long", name);
        return SDL_ENUM_FAILURE;
    }
    if (!lom_mod_name_ok(name)) refuse(t->why, t->why_n, "A file name cannot be used", name);
    else if (lom_path_is_link(path)) refuse(t->why, t->why_n, "It holds a link, not a file", name);
    else if (!SDL_GetPathInfo(path, &info) || (info.type != SDL_PATHTYPE_FILE && info.type != SDL_PATHTYPE_DIRECTORY))
        refuse(t->why, t->why_n, "A file cannot be read", name);
    else if (t->count >= FILES) refuse(t->why, t->why_n, "It has too many files", NULL);
    else if (info.type == SDL_PATHTYPE_FILE && (info.size > ONE || (t->bytes += info.size) > ALL))
        refuse(t->why, t->why_n, "It is too big", NULL);
    else if (!add_item(t, rel, info.type == SDL_PATHTYPE_DIRECTORY, -1)) refuse(t->why, t->why_n, "Not enough memory", NULL);
    else if (info.type == SDL_PATHTYPE_FILE) return SDL_ENUM_CONTINUE;
    else if (w->depth == LOM_MOD_DEPTH) refuse(t->why, t->why_n, "Its folders go too deep", NULL);
    else {
        walk *below = malloc(sizeof *below);
        if (below) {
            below->t = t;
            below->depth = w->depth + 1;
            snprintf(below->rel, sizeof below->rel, "%s/", rel);
            int ok = SDL_EnumerateDirectory(path, look, below);
            free(below);
            if (ok) return SDL_ENUM_CONTINUE;
        }
        if (!t->why[0]) refuse(t->why, t->why_n, "A folder cannot be read", name);
    }
    return SDL_ENUM_FAILURE;
}

typedef struct {
    const char *path;
    size_t len;
    int dir;
} seen;

/* ASCII only: the C library's tolower may change bytes inside a UTF-8 letter. */
static int small(unsigned char c) { return c >= 'A' && c <= 'Z' ? c + 'a' - 'A' : c; }

static int fold(const seen *a, const seen *b)
{
    for (size_t i = 0; i < a->len && i < b->len; i++) {
        int d = small((unsigned char)a->path[i]) - small((unsigned char)b->path[i]);
        if (d) return d;
    }
    return (a->len > b->len) - (a->len < b->len);
}

static int by_fold(const void *a, const void *b) { return fold(a, b); }
static int by_source(const void *a, const void *b) { return strcmp(((const item *)a)->source, ((const item *)b)->source); }

/* Every path and every folder above it: two of them must not be one file on a system that ignores capitals. */
static int distinct(const tree *t)
{
    seen *all = NULL;
    int count = 0, cap = 0, ok = 1;
    for (int i = 0; ok && i < t->count; i++) {
        const char *path = t->items[i].source;
        size_t len = strlen(path);
        for (size_t end = 1; ok && end <= len; end++) {
            if (end < len && path[end] != '/') continue;
            if (count == cap) {
                int more = cap ? cap * 2 : 512;
                seen *next = realloc(all, (size_t)more * sizeof *all);
                if (!next) {
                    ok = refuse(t->why, t->why_n, "Not enough memory", NULL);
                    break;
                }
                all = next;
                cap = more;
            }
            all[count++] = (seen){path, end, end < len || t->items[i].dir};
        }
    }
    if (ok && count) qsort(all, (size_t)count, sizeof *all, by_fold);
    for (int i = 1; ok && i < count; i++) {
        const seen *a = &all[i - 1], *b = &all[i];
        if (fold(a, b)) continue;
        char name[61];
        snprintf(name, sizeof name, "%.*s", (int)(b->len < sizeof name ? b->len : sizeof name - 1), b->path);
        if (memcmp(a->path, b->path, a->len)) ok = refuse(t->why, t->why_n, "Two names differ only in capitals", name);
        else if (!a->dir || !b->dir) ok = refuse(t->why, t->why_n, "A file is listed twice", name);
    }
    free(all);
    return ok;
}

typedef struct {
    char **names;
    int count, cap;
} listing;

static SDL_EnumerationResult SDLCALL list(void *user, const char *dirname, const char *name)
{
    listing *l = user;
    (void)dirname;
    if (l->count == l->cap) {
        int cap = l->cap ? l->cap * 2 : 64;
        char **names = realloc(l->names, (size_t)cap * sizeof *names);
        if (!names) return SDL_ENUM_FAILURE;
        l->names = names;
        l->cap = cap;
    }
    l->names[l->count] = SDL_strdup(name);
    if (!l->names[l->count]) return SDL_ENUM_FAILURE;
    l->count++;
    return SDL_ENUM_CONTINUE;
}

/* Only ever called on folders this program staged or was asked to remove. A link in it is removed, not followed. The names are
   listed before any is deleted, since deleting while reading a folder can skip entries. */
static void discard(const char *path, int depth)
{
    SDL_PathInfo info;
    if (depth <= LOM_MOD_DEPTH + 1 && !lom_path_is_link(path) && SDL_GetPathInfo(path, &info) &&
        info.type == SDL_PATHTYPE_DIRECTORY) {
        listing l = {0};
        SDL_EnumerateDirectory(path, list, &l);
        for (int i = 0; i < l.count; i++) {
            char below[LOM_PATH_N];
            if (snprintf(below, sizeof below, "%s/%s", path, l.names[i]) < (int)sizeof below) discard(below, depth + 1);
            SDL_free(l.names[i]);
        }
        free(l.names);
    }
    SDL_RemovePath(path);
}

typedef struct {
    char name[256];
    int count, dirs;
} only;

static SDL_EnumerationResult SDLCALL find_only(void *user, const char *dirname, const char *name)
{
    only *o = user;
    char path[LOM_PATH_N];
    SDL_PathInfo info;
    if (name[0] == '.' || !strcmp(name, "__MACOSX")) return SDL_ENUM_CONTINUE;
    o->count++;
    if (snprintf(path, sizeof path, "%s%s", dirname, name) < (int)sizeof path && SDL_GetPathInfo(path, &info) &&
        info.type == SDL_PATHTYPE_DIRECTORY && !lom_path_is_link(path)) {
        o->dirs++;
        snprintf(o->name, sizeof o->name, "%s", name);
    }
    return SDL_ENUM_CONTINUE;
}

static int exists(const char *path)
{
    SDL_PathInfo info;
    return SDL_GetPathInfo(path, &info) || lom_path_is_link(path);
}

static int clear_staging(const char *staging)
{
    discard(staging, 0);
    return !exists(staging);
}

/* The folder that holds mod.ini: the chosen one, or the single folder inside it. */
static int mod_root(const char *chosen, char *out, size_t n)
{
    char path[LOM_PATH_N];
    if (snprintf(out, n, "%s", chosen) >= (int)n) return 0;
    size_t len = strlen(out);
    while (len > 1 && (out[len - 1] == '/' || out[len - 1] == '\\')) out[--len] = 0;
    for (int again = 0; again < 2; again++) {
        if (snprintf(path, sizeof path, "%s/mod.ini", out) >= (int)sizeof path) return 0;
        if (exists(path)) return !lom_path_is_link(path);
        only o = {{0}, 0, 0};
        if (again || !SDL_EnumerateDirectory(out, find_only, &o) || o.count != 1 || o.dirs != 1) return 0;
        len = strlen(out);
        if (snprintf(out + len, n - len, "/%s", o.name) >= (int)(n - len)) return 0;
    }
    return 0;
}

static int put_bytes(void *io, const void *data, size_t n) { return SDL_WriteIO(io, data, n) == n; }

/* Never writes over a file, so two names this system takes for one cannot lose either. */
static SDL_IOStream *create(const char *path, int *clash)
{
    SDL_IOStream *io = SDL_IOFromFile(path, "wbx");
    if (!io && exists(path)) *clash = 1;
    return io;
}

/* Not SDL_CopyFile: it writes over files, and on Windows carries a read-only mark onto the copy. */
static int copy_new(const char *from, const char *to, int *clash)
{
    char buf[16384];
    SDL_IOStream *in = SDL_IOFromFile(from, "rb");
    SDL_IOStream *out = in ? create(to, clash) : NULL;
    int ok = out != NULL;
    while (ok) {
        size_t got = SDL_ReadIO(in, buf, sizeof buf);
        if (got) ok = SDL_WriteIO(out, buf, got) == got;
        else {
            ok = SDL_GetIOStatus(in) == SDL_IO_STATUS_EOF;
            break;
        }
    }
    if (out && !SDL_CloseIO(out)) ok = 0;
    if (in) SDL_CloseIO(in);
    return ok;
}

static int make_parents(char *path)
{
    char *slash = strrchr(path, '/');
    if (!slash) return 0;
    *slash = 0;
    int ok = SDL_CreateDirectory(path);
    *slash = '/';
    return ok;
}

typedef struct {
    uint8_t *data;
    size_t len, cap;
} blob;

static int fill(void *user, const void *data, size_t n)
{
    blob *b = user;
    if (n > b->cap - b->len) return 0;
    memcpy(b->data + b->len, data, n);
    b->len += n;
    return 1;
}

static int find_entry(const lom_zip *z, const char *name);

static int take_entry(lom_zip *z, const char *name, size_t max, blob *b)
{
    int i = find_entry(z, name);
    if (i < 0 || lom_zip_at(z, i)->size > max) return 0;
    b->len = 0;
    b->cap = lom_zip_at(z, i)->size;
    b->data = malloc(b->cap ? b->cap : 1);
    return b->data && lom_zip_read(z, i, fill, b) && b->len == b->cap;
}

typedef struct {
    const char *want;
    char path[LOM_PATH_N];
} game_file;

static SDL_EnumerationResult SDLCALL match(void *user, const char *dirname, const char *name)
{
    game_file *g = user;
    if (SDL_strcasecmp(name, g->want)) return SDL_ENUM_CONTINUE;
    snprintf(g->path, sizeof g->path, "%s%s", dirname, name);
    return SDL_ENUM_SUCCESS;
}

/* A package's recipes, each with its changes, become whole archives in the new mod's replace folder. */
static int build_packs(const char *mod_dir, lom_zip *z, const char *skip, char *why, size_t n)
{
    static const char *const archives[] = {"gs.mpq", "pic.mpq", "imp.mpq", "sndfx.mpq", "special.mpq"};
    for (size_t a = 0; a < SDL_arraysize(archives); a++) {
        char name[LOM_PATH_N], out[LOM_PATH_N];
        snprintf(name, sizeof name, "%srecipe/%s.rcp", skip, archives[a]);
        if (find_entry(z, name) < 0) continue;
        game_file g = {archives[a], ""};
        const char *copy = lom_known_copy(archives[a]);
        if (copy) snprintf(g.path, sizeof g.path, "%s", copy);
        else if (!g_game[0] || !SDL_EnumerateDirectory(g_game, match, &g) || !g.path[0])
            return refuse(why, n, "Cannot find your game's file", archives[a]);
        blob recipe = {0}, changes = {0};
        int ok = take_entry(z, name, RECIPE_MAX, &recipe);
        snprintf(name, sizeof name, "%srecipe/%s.zst", skip, archives[a]);
        ok = ok && take_entry(z, name, CHANGES_MAX, &changes);
        if (!ok) refuse(why, n, "The package is damaged", archives[a]);
        snprintf(out, sizeof out, "%s/replace", mod_dir);
        ok = ok && SDL_CreateDirectory(out) && snprintf(out, sizeof out, "%s/replace/%s", mod_dir, archives[a]) < (int)sizeof out &&
             lom_mods_pack_archive(g.path, recipe.data, recipe.len, changes.data, changes.len, out, why, n);
        free(recipe.data);
        free(changes.data);
        const lom_files_state *files = lom_known_state();
        if (!ok && !copy && files->game.kind == LOM_FILES_MOD && !strncmp(why, "Your game files", 15))
            snprintf(why, n, "Your game files already hold %s. See Originals.", files->game.name);
        if (!ok) return why[0] ? 0 : refuse(why, n, "It could not be built", archives[a]);
    }
    return 1;
}

static int mod_path(char *out, const char *mods, const char *prefix, const char *id)
{
    return snprintf(out, LOM_PATH_N, "%s/%s%s", mods, prefix, id) < LOM_PATH_N;
}

/* The folder is renamed aside whole first: if a file in it is held, nothing of the mod is lost. */
static int take_away(const char *mods, const char *id)
{
    char dir[LOM_PATH_N], aside[LOM_PATH_N];
    if (!mod_path(dir, mods, "", id) || !mod_path(aside, mods, ".removed-", id)) return 0;
    discard(aside, 0);
    if (exists(aside) || !SDL_RenamePath(dir, aside)) return 0;
    discard(aside, 0);
    return 1;
}

static int finish_update(const char *mods, const char *id)
{
    char dir[LOM_PATH_N], next[LOM_PATH_N];
    if (!mod_path(dir, mods, "", id) || !mod_path(next, mods, ".update-", id)) return 0;
    if (exists(dir) && !take_away(mods, id)) return 0;
    return SDL_RenamePath(next, dir);
}

/* The new copy waits whole under its own name, so a stop part way through leaves a copy to finish with. */
static int put_in_place(const char *mods, const char *built, const char *id, listed *want)
{
    int wait = want->in_use;
    char next[LOM_PATH_N];
    if (!mod_path(next, mods, ".update-", id)) return 0;
    discard(next, 0);
    if (exists(next) || !SDL_RenamePath(built, next)) return 0;
    if (wait) return 1;
    if (finish_update(mods, id)) return 1;
    char dir[LOM_PATH_N];
    if (mod_path(dir, mods, "", id) && !exists(dir)) {
        want->added = LOM_ADD_WAITS;
        return 1;
    }
    discard(next, 0);
    return 0;
}

/* Reads the manifest, refuses what cannot be added, then copies beside the mods folder and renames into place. */
static int bring_in(const char *mods, tree *t, const char *root, lom_zip *z, const char *skip, const char *text, size_t len,
                    lom_mod *mod, listed *want)
{
    char staging[LOM_PATH_N], dest[LOM_PATH_N], from[LOM_PATH_N], to[LOM_PATH_N];
    char *why = t->why;
    size_t n = t->why_n;
    lom_mod_parse(text, len, NULL, mod);
    if (mod->problem[0]) return refuse(why, n, "Cannot add it", mod->problem);
    if (!lom_mod_name_ok(mod->id)) return refuse(why, n, "Cannot add it: its id cannot be a folder name", NULL);
    if (snprintf(dest, sizeof dest, "%s/%s", mods, mod->id) >= (int)sizeof dest ||
        snprintf(staging, sizeof staging, "%s/.adding", mods) >= (int)sizeof staging)
        return refuse(why, n, "The mods folder path is too long", NULL);
    int replace = 0;
    if (want) {
        if (strcmp(mod->id, want->id) || strcmp(mod->version, want->version))
            return refuse(why, n, "The package is not what the list says", NULL);
        replace = exists(dest);
        want->added = !replace ? LOM_ADD_NEW : want->in_use ? LOM_ADD_WAITS : LOM_ADD_SWAPPED;
    } else if (exists(dest)) {
        return refuse(why, n, "Already in the mods folder", mod->id);
    }
    if (!distinct(t)) return 0;
    if (t->count) qsort(t->items, (size_t)t->count, sizeof *t->items, by_source);

    if (!clear_staging(staging)) return refuse(why, n, "The mods folder has leftovers that cannot be removed", NULL);
    snprintf(to, sizeof to, "%s/%s", staging, mod->id);
    int ok = SDL_CreateDirectory(to), clash = 0;
    for (int i = 0; ok && i < t->count; i++) {
        const item *it = &t->items[i];
        if (snprintf(to, sizeof to, "%s/%s/%s", staging, mod->id, it->source) >= (int)sizeof to) ok = 0;
        else if (it->dir) ok = SDL_CreateDirectory(to);
        else if (!z) ok = snprintf(from, sizeof from, "%s/%s", root, it->source) < (int)sizeof from && copy_new(from, to, &clash);
        else {
            SDL_IOStream *io = make_parents(to) ? create(to, &clash) : NULL;
            ok = io && lom_zip_read(z, it->entry, put_bytes, io);
            if (io && !SDL_CloseIO(io)) ok = 0;
        }
    }
    snprintf(to, sizeof to, "%s/%s", staging, mod->id);
    ok = ok && (!skip || build_packs(to, z, skip, why, n));
    ok = ok && (replace ? put_in_place(mods, to, mod->id, want) : SDL_RenamePath(to, dest));
    if (ok && !replace && mod_path(from, mods, ".update-", mod->id)) discard(from, 0);
    clear_staging(staging);
    if (!ok && clash) refuse(why, n, "Two of its names are one file on this computer", NULL);
    else if (!ok && !why[0]) refuse(why, n, z ? "It could not be unpacked. The zip may be damaged" : "It could not be copied", NULL);
    return ok;
}

static int add_folder(const char *mods, const char *chosen, lom_mod *mod, char *why, size_t n, listed *want)
{
    char root[LOM_PATH_N], path[LOM_PATH_N];
    size_t len = 0;
    if (!mod_root(chosen, root, sizeof root)) return refuse(why, n, "No mod.ini there. Choose the mod's own folder", NULL);
    snprintf(path, sizeof path, "%s/mod.ini", root);
    SDL_PathInfo info;
    char *text = SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE && info.size <= INI ? SDL_LoadFile(path, &len) : NULL;
    if (!text) return refuse(why, n, "Its mod.ini cannot be read", NULL);

    tree t = {0};
    t.why = why;
    t.why_n = n;
    walk *w = malloc(sizeof *w);
    int ok = w != NULL;
    if (ok) {
        w->t = &t;
        w->rel[0] = 0;
        w->depth = 0;
        snprintf(path, sizeof path, "%s/", root);
        ok = SDL_EnumerateDirectory(path, look, w);
        free(w);
    }
    if (!ok && !why[0]) refuse(why, n, "The folder cannot be read", NULL);
    ok = ok && bring_in(mods, &t, root, NULL, NULL, text, len, mod, want);
    free_tree(&t);
    SDL_free(text);
    return ok;
}

typedef struct {
    char *text;
    size_t len;
} held;

static int hold(void *user, const void *data, size_t n)
{
    held *h = user;
    if (n > INI - h->len) return 0;
    memcpy(h->text + h->len, data, n);
    h->len += n;
    return 1;
}

static int find_entry(const lom_zip *z, const char *name)
{
    for (int i = 0; i < lom_zip_count(z); i++)
        if (!lom_zip_at(z, i)->dir && !strcmp(lom_zip_at(z, i)->name, name)) return i;
    return -1;
}

/* The mod is at the top of the zip, or in the one folder that holds everything in it. */
static int add_zip(const char *mods, const char *chosen, int pack, lom_mod *mod, char *why, size_t n, listed *want)
{
    lom_zip *z = lom_zip_open(chosen, why, n);
    if (!z) return 0;
    char top[LOM_PATH_N] = "";
    size_t skip = 0;
    int count = lom_zip_count(z), ini = find_entry(z, "mod.ini"), ok = 0;
    if (ini < 0 && count) {
        const char *first = lom_zip_at(z, 0)->name;
        skip = strcspn(first, "/");
        snprintf(top, sizeof top, "%.*s/mod.ini", (int)skip, first);
        ini = find_entry(z, top);
        for (int i = 0; ini >= 0 && i < count; i++) {
            const lom_zip_entry *e = lom_zip_at(z, i);
            if (strncmp(e->name, first, skip) || (e->name[skip] != '/' && (e->name[skip] || !e->dir))) ini = -1;
        }
        skip++;
    }
    held h = {malloc(INI), 0};
    tree t = {0};
    t.why = why;
    t.why_n = n;
    if (ini < 0) refuse(why, n, "No mod.ini in that zip", NULL);
    else if (!h.text || lom_zip_at(z, ini)->size > INI || !lom_zip_read(z, ini, hold, &h)) refuse(why, n, "Its mod.ini cannot be read", NULL);
    else {
        ok = 1;
        for (int i = 0; ok && i < count; i++) {
            const lom_zip_entry *e = lom_zip_at(z, i);
            if (strlen(e->name) <= skip) continue;
            /* A package's recipes are read, not copied into the mod. */
            if (pack && (!strncmp(e->name + skip, "recipe/", 7) || !strncmp(e->name + skip, "replace/", 8))) continue;
            int folders = e->dir;
            for (const char *c = e->name + skip; *c; c++) folders += *c == '/';
            if (folders > LOM_MOD_DEPTH) ok = refuse(why, n, "Its folders go too deep", NULL);
            else if (!add_item(&t, e->name + skip, e->dir, i)) ok = refuse(why, n, "Not enough memory", NULL);
        }
        char prefix[LOM_PATH_N] = "";
        if (skip) snprintf(prefix, sizeof prefix, "%.*s", (int)skip, top);
        ok = ok && bring_in(mods, &t, NULL, z, pack ? prefix : NULL, h.text, h.len, mod, want);
    }
    free_tree(&t);
    free(h.text);
    lom_zip_close(z);
    return ok;
}

int lom_mods_marked(const char *mods, const char *id)
{
    char mark[LOM_PATH_N];
    return lom_mod_id_ok(id) && mod_path(mark, mods, ".remove-", id) && exists(mark);
}

/* Drops the mod's line from the list, leaving every other line as the player wrote it. */
static void unlist(const char *mods, const char *id)
{
    char path[LOM_PATH_N], next[LOM_PATH_N];
    if (!mod_path(path, mods, "", "enabled.txt") || !mod_path(next, mods, "", "enabled.txt.new")) return;
    size_t len = 0, n = 0;
    char *old = SDL_LoadFile(path, &len), *kept = old ? malloc(len + 1) : NULL;
    for (const char *line = old; kept && line < old + len;) {
        size_t text = strcspn(line, "\r\n"), whole = text + strspn(line + text, "\r\n");
        const char *word = line + strspn(line, " \t");
        size_t word_len = strcspn(word, " \t\r\n");
        if (word_len != strlen(id) || SDL_strncasecmp(word, id, word_len)) {
            memcpy(kept + n, line, whole);
            n += whole;
        }
        line += whole ? whole : 1;
    }
    if (kept && (!SDL_SaveFile(next, kept, n) || !SDL_RenamePath(next, path))) SDL_Log("mods: cannot write %s", path);
    free(kept);
    SDL_free(old);
}

int lom_mods_remove(const char *mods, const char *id, int in_use, char *why, size_t n)
{
    char mark[LOM_PATH_N];
    if (n) why[0] = 0;
    if (!lom_mod_id_ok(id) || !mod_path(mark, mods, ".remove-", id)) return refuse(why, n, "Cannot remove that mod", NULL);
    if (lom_mods_marked(mods, id))
        return SDL_RemovePath(mark) ? LOM_MOD_UNMARKED : refuse(why, n, "Cannot change that. Is the folder read only?", NULL);
    if (in_use)
        return SDL_SaveFile(mark, "1\n", 2) ? LOM_MOD_MARKED : refuse(why, n, "Cannot change that. Is the folder read only?", NULL);
    if (!take_away(mods, id)) return refuse(why, n, "Cannot remove it. Close what is using its files", NULL);
    char next[LOM_PATH_N];
    if (mod_path(next, mods, ".update-", id)) discard(next, 0);
    unlist(mods, id);
    return LOM_MOD_REMOVED;
}

static void finish_updates(const char *mods)
{
    listing l = {0};
    SDL_EnumerateDirectory(mods, list, &l);
    for (int i = 0; i < l.count; i++) {
        const char *name = l.names[i];
        if (!strncmp(name, ".update-", 8) && lom_mod_id_ok(name + 8) && !finish_update(mods, name + 8))
            SDL_Log("mods: cannot finish updating %s", name + 8);
        SDL_free(l.names[i]);
    }
    free(l.names);
}

void lom_mods_finish_removals(const char *mods)
{
    listing l = {0};
    SDL_EnumerateDirectory(mods, list, &l);
    for (int i = 0; i < l.count; i++) {
        const char *name = l.names[i];
        char path[LOM_PATH_N];
        if (!strncmp(name, ".remove-", 8) && lom_mod_id_ok(name + 8) && mod_path(path, mods, "", name + 8)) {
            char next[LOM_PATH_N];
            if (mod_path(next, mods, ".update-", name + 8)) discard(next, 0);
            if (!exists(path) || take_away(mods, name + 8)) {
                unlist(mods, name + 8);
                if (mod_path(path, mods, "", name)) SDL_RemovePath(path);
            }
        } else if (!strncmp(name, ".removed-", 9) && mod_path(path, mods, "", name)) {
            discard(path, 0);
        }
        SDL_free(l.names[i]);
    }
    free(l.names);
    finish_updates(mods);
}

static int add_chosen(const char *mods, const char *chosen, lom_mod *mod, char *why, size_t n, listed *want)
{
    char path[LOM_PATH_N];
    SDL_PathInfo info;
    why[0] = 0;
    if (snprintf(path, sizeof path, "%s", chosen) >= (int)sizeof path) return refuse(why, n, "A file path is too long", NULL);
    if (SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE) {
        char *name = path + strlen(path);
        while (name > path && name[-1] != '/' && name[-1] != '\\') name--;
        size_t len = strlen(name);
        if (len > 4 && !SDL_strcasecmp(name + len - 4, ".zip")) return add_zip(mods, path, 0, mod, why, n, want);
        if (len > 8 && !SDL_strcasecmp(name + len - 8, ".lompack")) return add_zip(mods, path, 1, mod, why, n, want);
        if (strcmp(name, "mod.ini") || name == path) return refuse(why, n, "Choose a mod's zip file, or its mod.ini", NULL);
        name[-1] = 0;
    }
    return add_folder(mods, path, mod, why, n, want);
}

int lom_mods_add(const char *mods, const char *chosen, lom_mod *mod, char *why, size_t n)
{
    return add_chosen(mods, chosen, mod, why, n, NULL);
}

int lom_mods_add_listed(const char *mods, const char *chosen, const char *id, const char *version, int in_use, char *why, size_t n)
{
    listed want = {id, version, in_use, 0};
    int ok = add_chosen(mods, chosen, &(lom_mod){0}, why, n, &want);
    return ok ? want.added : 0;
}
