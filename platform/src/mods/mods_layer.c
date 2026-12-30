#include "lom_mods.h"
#include "lom_enhanced_game.h"
#include "lom_platform.h"
#include "lom_storm.h"
#include "mods.h"
#include "mods_known.h"
#include "mods_sha256.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { KEY_CAP = 320, PATH_CAP = 1024, FILE_LIMIT = 20000, DEPTH_LIMIT = 16, APPEND_FLAG = 1 };

static const char *const ARCHIVES[] = {"gs.mpq", "pic.mpq", "imp.mpq", "sndfx.mpq", "special.mpq"};

typedef struct {
    char *key, *path;
    int mod, rank, append;
} entry;

static entry *g_entries;
static size_t g_count, g_cap;
static char g_ids[LOM_MOD_LIMIT][LOM_MOD_ID + 1];
static int g_menu;
static char *g_probe;
static size_t g_probe_len;
static char *g_files[LOM_MOD_LIMIT + 1];
static char g_root[PATH_CAP], g_setup[128], g_names[400];
static const char *g_layers[LOM_MOD_LIMIT];
static lom_mod_plan g_plan;

static struct {
    char id[LOM_MOD_ID + 1], name[128], version[32];
} g_applied[LOM_MOD_LIMIT];
static lom_mod_label g_labels[LOM_MOD_LIMIT];
static char g_hex[65];
static lom_mods_print g_print = {g_hex, 0, g_labels, ""};

/* A mod's override.mpq and patch.mpq, strongest first. */
enum { PACKS = 2, ARCHIVE_COUNT = sizeof ARCHIVES / sizeof *ARCHIVES };
static const char *const PACK_NAMES[PACKS] = {"override.mpq", "patch.mpq"};
static char *g_pack_path[LOM_MOD_LIMIT + 1][PACKS];
static lom_storm_pack *g_pack[LOM_MOD_LIMIT][PACKS];
static int g_order[LOM_MOD_LIMIT + 1];

/* The highest mod's whole replacement of each game archive. */
static struct {
    const char *path;
    lom_storm_pack *pack;
    int rank;
} g_swaps[ARCHIVE_COUNT];

static void fold(char *s)
{
    for (; *s; s++) *s = *s == '/' ? '\\' : *s >= 'A' && *s <= 'Z' ? (char)(*s + 32) : *s;
}

static int is_archive(const char *name)
{
    char low[32];
    snprintf(low, sizeof low, "%s", name);
    fold(low);
    for (size_t i = 0; i < sizeof ARCHIVES / sizeof *ARCHIVES; i++)
        if (!strcmp(low, ARCHIVES[i])) return 1;
    return 0;
}

typedef struct {
    lom_mod *mod;
    const char *root;
    int index, append, loose, depth, files;
    char archive[32], member[KEY_CAP];
} scan;

static void refuse(lom_mod *m, const char *what, const char *detail)
{
    if (!m->problem[0]) snprintf(m->problem, sizeof m->problem, "%s: %.100s", what, detail);
}

/* A link inside a mod must not serve a file from outside the mods folder. */
static int held(lom_mod *m, const char *root, const char *path, const char *name)
{
    if (lom_path_inside(path, root)) return 1;
    refuse(m, "links to a file outside the mods folder", name);
    return 0;
}

static void push_entry(const char *key, const char *path, int mod, int append)
{
    if (g_count == g_cap) {
        size_t cap = g_cap ? g_cap * 2 : 256;
        entry *e = realloc(g_entries, cap * sizeof *e);
        if (!e) return;
        g_entries = e;
        g_cap = cap;
    }
    entry *e = &g_entries[g_count];
    e->key = SDL_strdup(key);
    e->path = SDL_strdup(path);
    e->mod = mod;
    e->rank = 0;
    e->append = append;
    if (e->key && e->path) g_count++;
}

static int ends_with(const char *s, const char *tail)
{
    size_t n = strlen(s), t = strlen(tail);
    return n > t && !strcmp(s + n - t, tail);
}

static void add_entry(scan *s, const char *path)
{
    char key[KEY_CAP + 40];
    snprintf(key, sizeof key, "%s/%s", s->archive, s->member);
    fold(key + strlen(s->archive) + 1);
    for (char *p = key; *p && *p != '/'; p++)
        if (*p >= 'A' && *p <= 'Z') *p += 32;
    size_t n = strlen(key);
    if (s->loose && (ends_with(key, ".mpq") || ends_with(key, ".exe") || ends_with(key, ".dll"))) {
        refuse(s->mod, "cannot be a loose file", s->member);
        return;
    }
    if (s->append && (n < 3 || strcmp(key + n - 3, ".gs"))) {
        refuse(s->mod, "only scripts can be added to", s->member);
        return;
    }
    push_entry(key, path, s->index, s->append);
}

static SDL_EnumerationResult SDLCALL walk(void *user, const char *dir, const char *name)
{
    scan *s = user;
    char path[PATH_CAP];
    SDL_PathInfo info;
    if (name[0] == '.') return SDL_ENUM_CONTINUE;
    size_t used = strlen(s->member);
    if (snprintf(path, sizeof path, "%s%s", dir, name) >= (int)sizeof path ||
        used + strlen(name) + 2 > sizeof s->member || ++s->files > FILE_LIMIT) {
        refuse(s->mod, "too many files or too long a name", name);
        return SDL_ENUM_FAILURE;
    }
    if (!SDL_GetPathInfo(path, &info) || !held(s->mod, s->root, path, name)) return SDL_ENUM_CONTINUE;
    snprintf(s->member + used, sizeof s->member - used, "%s%s", used ? "\\" : "", name);
    if (info.type == SDL_PATHTYPE_DIRECTORY) {
        if (s->loose) {
            size_t end = strlen(s->member);
            snprintf(s->member + end, sizeof s->member - end, "\\");
            add_entry(s, path);
            s->member[end] = 0;
        }
        if (++s->depth > DEPTH_LIMIT) refuse(s->mod, "folders nested too deeply", name);
        else SDL_EnumerateDirectory(path, walk, s);
        s->depth--;
    } else if (info.type == SDL_PATHTYPE_FILE) {
        add_entry(s, path);
    }
    s->member[used] = 0;
    return SDL_ENUM_CONTINUE;
}

/* pic.mpq also holds terrain rules (.til), so an art mod may ship only these. */
static int is_art(const entry *e)
{
    static const struct {
        const char *archive, *type;
    } art[] = {{"pic.mpq/", ".lbm"}, {"imp.mpq/", ".imp"}, {"imp.mpq/", ".h"}, {"sndfx.mpq/", ".wav"}, {"special.mpq/", ".wav"},
               {"files/", ".wav"}, {"files/", ".smk"}, {"files/", ".lbm"}, {"files/", ".imp"}, {"files/", "\\"}};
    if (e->append) return 0;
    for (size_t i = 0; i < sizeof art / sizeof *art; i++)
        if (!strncmp(e->key, art[i].archive, strlen(art[i].archive)) && ends_with(e->key, art[i].type)) return 1;
    return 0;
}

static int by_member(const void *a, const void *b)
{
    const entry *x = a, *y = b;
    int c = strcmp(x->key, y->key);
    return c ? c : x->append - y->append;
}

static void check_entries(lom_mod *m, size_t from)
{
    size_t n = g_count - from;
    if (n > 1) qsort(g_entries + from, n, sizeof *g_entries, by_member);
    for (size_t i = from; i < g_count; i++) {
        const entry *e = &g_entries[i];
        if (m->kind == LOM_MOD_ART && !is_art(e)) refuse(m, "an art mod may hold only pictures and sounds, not", e->key);
        if (i > from && !by_member(e - 1, e)) refuse(m, "two files are the same member", e->key);
    }
}

/* The engine reads a sound from special.mpq before sndfx.mpq, so a mod's sndfx sound stands for both unless it ships its own. */
static void share_sounds(size_t from)
{
    size_t end = g_count;
    for (size_t i = from; i < end; i++) {
        char key[KEY_CAP + 40];
        int own = 0;
        if (strncmp(g_entries[i].key, "sndfx.mpq/", 10)) continue;
        snprintf(key, sizeof key, "special.mpq/%s", g_entries[i].key + 10);
        for (size_t j = from; j < end; j++)
            own |= g_entries[j].append == g_entries[i].append && !strcmp(g_entries[j].key, key);
        if (!own) push_entry(key, g_entries[i].path, g_entries[i].mod, g_entries[i].append);
    }
}

static void walk_archive(scan *s, const char *path, const char *archive, int append)
{
    snprintf(s->archive, sizeof s->archive, "%s", archive);
    s->member[0] = 0;
    s->append = append;
    s->loose = !strcmp(archive, "files");
    s->depth = 0;
    SDL_EnumerateDirectory(path, walk, s);
}

static SDL_EnumerationResult SDLCALL append_top(void *user, const char *dir, const char *name)
{
    scan *s = user;
    char path[PATH_CAP];
    if (name[0] == '.') return SDL_ENUM_CONTINUE;
    if (!is_archive(name)) refuse(s->mod, "unknown archive under append", name);
    else if (snprintf(path, sizeof path, "%s%s", dir, name) < (int)sizeof path && held(s->mod, s->root, path, name))
        walk_archive(s, path, name, APPEND_FLAG);
    return SDL_ENUM_CONTINUE;
}

static void drop_packs(int mod)
{
    for (int k = 0; k < PACKS; k++) {
        SDL_free(g_pack_path[mod][k]);
        g_pack_path[mod][k] = 0;
    }
}

/* A damaged archive refuses its mod before the game starts, so it never runs half modded. */
static int sound_archive(lom_mod *m, const char *root, const char *path, const char *name)
{
    SDL_PathInfo info;
    if (!held(m, root, path, name)) return 0;
    lom_storm_pack *pack = SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE ? lom_storm_pack_open(path) : 0;
    if (!pack) refuse(m, "damaged archive", name);
    else if (m->kind == LOM_MOD_ART) refuse(m, "an art mod may hold only pictures and sounds, not", name);
    else {
        lom_storm_pack_close(pack);
        return 1;
    }
    lom_storm_pack_close(pack);
    return 0;
}

static SDL_EnumerationResult SDLCALL replace_top(void *user, const char *dir, const char *name)
{
    scan *s = user;
    char path[PATH_CAP], key[64];
    if (name[0] == '.') return SDL_ENUM_CONTINUE;
    if (!is_archive(name)) refuse(s->mod, "unknown archive under replace", name);
    else if (snprintf(path, sizeof path, "%s%s", dir, name) < (int)sizeof path && sound_archive(s->mod, s->root, path, name)) {
        snprintf(key, sizeof key, "replace/%s", name);
        fold(key + 8);
        push_entry(key, path, s->index, 0);
    }
    return SDL_ENUM_CONTINUE;
}

static SDL_EnumerationResult SDLCALL mod_top(void *user, const char *dir, const char *name)
{
    scan *s = user;
    char path[PATH_CAP], low[64];
    SDL_PathInfo info;
    snprintf(low, sizeof low, "%s", name);
    fold(low);
    if (snprintf(path, sizeof path, "%s%s", dir, name) >= (int)sizeof path || !SDL_GetPathInfo(path, &info))
        return SDL_ENUM_CONTINUE;
    if (info.type == SDL_PATHTYPE_DIRECTORY && !held(s->mod, s->root, path, name)) return SDL_ENUM_CONTINUE;
    for (int k = 0; k < PACKS; k++) {
        if (strcmp(low, PACK_NAMES[k])) continue;
        if (g_pack_path[s->index][k]) refuse(s->mod, "two archives of one name", name);
        else if (sound_archive(s->mod, s->root, path, name)) g_pack_path[s->index][k] = SDL_strdup(path);
        return SDL_ENUM_CONTINUE;
    }
    if (info.type != SDL_PATHTYPE_DIRECTORY) {
        if (!strcmp(low, "replace")) refuse(s->mod, "replace must be a folder", name);
        return SDL_ENUM_CONTINUE;
    }
    if (!strcmp(low, "replace"))
        SDL_EnumerateDirectory(path, replace_top, s);
    else if (!strcmp(low, "files")) {
        if (g_files[s->index]) refuse(s->mod, "two files folders", name);
        else if ((g_files[s->index] = SDL_strdup(path))) walk_archive(s, path, "files", 0);
    } else if (!strcmp(low, "append"))
        SDL_EnumerateDirectory(path, append_top, s);
    else if (is_archive(name))
        walk_archive(s, path, name, 0);
    else if (strlen(low) > 4 && !strcmp(low + strlen(low) - 4, ".mpq"))
        refuse(s->mod, "unknown archive", name);
    return SDL_ENUM_CONTINUE;
}

static void drop_entries(size_t from)
{
    while (g_count > from) {
        g_count--;
        SDL_free(g_entries[g_count].key);
        SDL_free(g_entries[g_count].path);
    }
}

static void load_mod(const char *root, const char *id, int index, lom_mod *m)
{
    char path[PATH_CAP], dir[PATH_CAP];
    size_t len = 0, before = g_count;
    void *text = 0;
    if (lom_mod_id_ok(id) && snprintf(dir, sizeof dir, "%s/%s", root, id) < (int)sizeof dir &&
        snprintf(path, sizeof path, "%s/mod.ini", dir) < (int)sizeof path) {
        memset(m, 0, sizeof *m);
        snprintf(m->id, sizeof m->id, "%.*s", LOM_MOD_ID, id);
        if (!held(m, root, dir, id) || !held(m, root, path, "mod.ini")) return;
        text = SDL_LoadFile(path, &len);
    }
    if (!text) {
        memset(m, 0, sizeof *m);
        snprintf(m->id, sizeof m->id, "%.*s", LOM_MOD_ID, id);
        snprintf(m->problem, sizeof m->problem, "no mod.ini in the mods folder");
        return;
    }
    lom_mod_parse(text, len, id, m);
    SDL_free(text);
    if (m->problem[0]) return;
    scan s;
    memset(&s, 0, sizeof s);
    s.mod = m;
    s.root = root;
    s.index = index;
    if (!SDL_EnumerateDirectory(dir, mod_top, &s)) refuse(m, "cannot read the folder", id);
    if (!m->problem[0]) check_entries(m, before);
    if (m->problem[0]) {
        drop_entries(before);
        drop_packs(index);
    } else share_sounds(before);
}

static int by_key(const void *a, const void *b)
{
    const entry *x = a, *y = b;
    int c = strcmp(x->key, y->key);
    return c ? c : x->rank - y->rank;
}

/* What the loader makes of one mod, listed or not, leaving the loaded mods as they are. */
void lom_mods_examine(const char *root, const char *id, lom_mod *out, lom_mod_key fn, void *user)
{
    size_t before = g_count;
    load_mod(root, id, LOM_MOD_LIMIT, out);
    for (size_t i = before; i < g_count; i++)
        if (!g_entries[i].append) fn(user, g_entries[i].key);
    drop_entries(before);
    SDL_free(g_files[LOM_MOD_LIMIT]);
    g_files[LOM_MOD_LIMIT] = 0;
    drop_packs(LOM_MOD_LIMIT);
}

int lom_mods_read_list(const char *root, char ids[][LOM_MOD_ID + 2])
{
    char path[PATH_CAP];
    size_t len = 0;
    int count = 0;
    if (snprintf(path, sizeof path, "%s/enabled.txt", root) >= (int)sizeof path) return 0;
    char *text = SDL_LoadFile(path, &len);
    if (!text) return 0;
    for (char *line = text; *line;) {
        size_t n = strcspn(line, "\r\n");
        char *next = line + n + strspn(line + n, "\r\n");
        line[n] = 0;
        line += strspn(line, " \t");
        n = strlen(line);
        while (n && (line[n - 1] == ' ' || line[n - 1] == '\t')) line[--n] = 0;
        if (n && *line != '#') {
            if (count == LOM_MOD_LIMIT) {
                SDL_Log("mods: only the first %d listed mods are read", LOM_MOD_LIMIT);
                break;
            }
            snprintf(ids[count++], LOM_MOD_ID + 2, "%.*s", LOM_MOD_ID + 1, line);
        }
        line = next;
    }
    SDL_free(text);
    return count;
}

static int by_id(const void *a, const void *b) { return strcmp(*(const char *const *)a, *(const char *const *)b); }

/* One save folder for each set of mods that changes what a saved game holds. */
static void name_setup(const lom_mod *mods, int count, const int *rank)
{
    const char *ids[LOM_MOD_LIMIT];
    char all[LOM_MOD_LIMIT * (LOM_MOD_ID + 1)];
    size_t len = 0;
    uint32_t hash = 2166136261u;
    int n = 0;
    g_setup[0] = 0;
    for (int i = 0; i < count; i++)
        if (rank[i] && mods[i].own_saves) ids[n++] = mods[i].id;
    if (!n) return;
    qsort(ids, (size_t)n, sizeof *ids, by_id);
    for (int i = 0; i < n; i++) len += (size_t)snprintf(all + len, sizeof all - len, "%s%s", i ? "+" : "", ids[i]);
    if (len < 100) {
        snprintf(g_setup, sizeof g_setup, "%s", all);
        return;
    }
    for (const char *p = all; *p; p++) hash = (hash ^ (uint8_t)*p) * 16777619u;
    snprintf(g_setup, sizeof g_setup, "%.60s+%d-%08x", ids[0], n - 1, (unsigned)hash);
}

static const char *swap_for(const char *name)
{
    for (int i = 0; i < ARCHIVE_COUNT; i++)
        if (!SDL_strcasecmp(name, ARCHIVES[i])) return g_swaps[i].path;
    return 0;
}

static void open_packs(const int *apply, int on)
{
    for (int i = 0; i < on; i++) {
        int mod = apply[i];
        g_order[i + 1] = mod;
        for (int k = 0; k < PACKS; k++) {
            if (!g_pack_path[mod][k]) continue;
            g_pack[mod][k] = lom_storm_pack_open(g_pack_path[mod][k]);
            if (!g_pack[mod][k]) SDL_Log("mods: cannot open %s", g_pack_path[mod][k]);
        }
    }
    /* Sorted by key and then rank, so the last of each is the highest. */
    for (size_t j = 0; j < g_count; j++) {
        if (strncmp(g_entries[j].key, "replace/", 8)) continue;
        for (int i = 0; i < ARCHIVE_COUNT; i++) {
            if (strcmp(g_entries[j].key + 8, ARCHIVES[i])) continue;
            g_swaps[i].path = g_entries[j].path;
            g_swaps[i].rank = g_entries[j].rank;
        }
    }
    for (int i = 0; i < ARCHIVE_COUNT; i++) {
        if (!g_swaps[i].path) continue;
        g_swaps[i].pack = lom_storm_pack_open(g_swaps[i].path);
        SDL_Log("mods: %s is read from %s", ARCHIVES[i], g_swaps[i].path);
    }
}

static void close_packs(void)
{
    lom_storm_set_swap(0);
    for (int i = 0; i < ARCHIVE_COUNT; i++) {
        lom_storm_pack_close(g_swaps[i].pack);
        memset(&g_swaps[i], 0, sizeof g_swaps[i]);
    }
    for (int i = 0; i <= LOM_MOD_LIMIT; i++) {
        drop_packs(i);
        for (int k = 0; i < LOM_MOD_LIMIT && k < PACKS; k++) {
            lom_storm_pack_close(g_pack[i][k]);
            g_pack[i][k] = 0;
        }
    }
}

/* The list online play asked for, for this run only; the player's own enabled.txt is not touched. */
static char g_over[LOM_MOD_LIMIT * (LOM_MOD_ID + 1) + 2];
static int g_overridden;

int lom_mods_overridden(void) { return g_overridden; }

static void take_override(void)
{
    const char *v = SDL_getenv("LOM_NET_MODS");
    if (!v) return;
    g_overridden = SDL_strlcpy(g_over, v, sizeof g_over) < sizeof g_over;
    SDL_unsetenv_unsafe("LOM_NET_MODS");
}

static int override_list(char ids[][LOM_MOD_ID + 2])
{
    int count = 0;
    for (const char *p = g_over; *p && count < LOM_MOD_LIMIT; p += strcspn(p, ","), p += *p == ',') {
        snprintf(ids[count], LOM_MOD_ID + 2, "%.*s", (int)strcspn(p, ","), p);
        count += lom_mod_id_ok(ids[count]) != 0;
    }
    return count;
}

static void load_folder(const char *folder)
{
    char root[PATH_CAP], ids[LOM_MOD_LIMIT][LOM_MOD_ID + 2];
    int apply[LOM_MOD_LIMIT], rank[LOM_MOD_LIMIT] = {0};
    int rooted = folder[0] == '/' || folder[0] == '\\' || (folder[0] && folder[1] == ':');
    char *cwd = rooted ? 0 : SDL_GetCurrentDirectory();
    int n = snprintf(root, sizeof root, "%s%s", cwd ? cwd : "", folder);
    SDL_free(cwd);
    if (n >= (int)sizeof root) return;
    int count = g_overridden ? override_list(ids) : lom_mods_read_list(root, ids);
    lom_mod *mods = count ? calloc((size_t)count, sizeof *mods) : 0;
    if (!mods) return;
    for (int i = 0; i < count; i++) {
        load_mod(root, ids[i], i, &mods[i]);
        snprintf(g_ids[i], sizeof g_ids[i], "%s", mods[i].id);
        const char *why = mods[i].problem[0] ? NULL : lom_known_refuses(mods[i].id, mods[i].kind == LOM_MOD_TOTAL);
        if (why) {
            snprintf(mods[i].problem, sizeof mods[i].problem, "%s", why);
            lom_known_skipped(mods[i].name);
        }
    }
    int on = lom_mods_resolve(mods, count, apply);
    for (int i = 0; i < on; i++) rank[apply[i]] = i + 1;
    name_setup(mods, count, rank);
    snprintf(g_root, sizeof g_root, "%s", root);
    g_plan.on = on;
    for (int i = 0; i < on; i++) {
        size_t used = strlen(g_names);
        snprintf(g_names + used, sizeof g_names - used, "%s%s", used ? ", " : "", mods[apply[i]].name);
        snprintf(g_applied[i].id, sizeof g_applied[i].id, "%s", mods[apply[i]].id);
        snprintf(g_applied[i].name, sizeof g_applied[i].name, "%s", mods[apply[i]].name);
        snprintf(g_applied[i].version, sizeof g_applied[i].version, "%s", mods[apply[i]].version);
    }
    for (int i = on - 1; i >= 0; i--)
        if (g_files[apply[i]]) g_layers[g_plan.layers++] = g_files[apply[i]];
    size_t kept = 0;
    for (size_t i = 0; i < g_count; i++) {
        if (rank[g_entries[i].mod]) {
            g_entries[i].rank = rank[g_entries[i].mod];
            g_entries[kept++] = g_entries[i];
        } else {
            SDL_free(g_entries[i].key);
            SDL_free(g_entries[i].path);
        }
    }
    g_count = kept;
    if (g_count) qsort(g_entries, g_count, sizeof *g_entries, by_key);
    open_packs(apply, on);
    for (int i = 0; i < count; i++)
        SDL_Log("mods: %s %s%s", mods[i].id, mods[i].problem[0] ? "not loaded, " : "on", mods[i].problem);
    for (size_t i = 1; i < g_count; i++) {
        const entry *low = &g_entries[i - 1], *high = &g_entries[i];
        if (!low->append && !high->append && !strcmp(low->key, high->key) && !ends_with(high->key, "\\"))
            SDL_Log("mods: %s replaces %s over %s", g_ids[high->mod], high->key, g_ids[low->mod]);
    }
    free(mods);
}

int lom_mods_in_use(const char *id)
{
    for (int i = 0; i < g_plan.on; i++)
        if (!SDL_strcasecmp(g_applied[i].id, id)) return 1;
    return 0;
}

/* A file's own digest keeps one file's bytes from reading as the next record. */
static void print_file(lom_sha256 *all, const char *path)
{
    lom_sha256 one;
    uint8_t part[4096], digest[32];
    size_t n;
    SDL_IOStream *in = SDL_IOFromFile(path, "rb");
    if (!in) {
        lom_sha256_add(all, "?", 1);
        return;
    }
    lom_sha256_init(&one);
    while ((n = SDL_ReadIO(in, part, sizeof part)) > 0) lom_sha256_add(&one, part, n);
    int whole = SDL_GetIOStatus(in) == SDL_IO_STATUS_EOF;
    SDL_CloseIO(in);
    lom_sha256_end(&one, digest);
    lom_sha256_add(all, whole ? "=" : "?", 1);
    lom_sha256_add(all, digest, sizeof digest);
}

/* Files a system drops into folders by itself. */
static int is_clutter(const char *key)
{
    const char *name = key + strlen(key);
    while (name > key && name[-1] != '\\' && name[-1] != '/') name--;
    return !strcmp(name, "desktop.ini") || !strcmp(name, "thumbs.db");
}

static void print_mod(lom_sha256 *all, int rank)
{
    int mod = g_order[rank];
    lom_sha256_add(all, "M", 1);
    for (int k = 0; k < PACKS; k++) {
        if (!g_pack_path[mod][k]) continue;
        lom_sha256_add(all, PACK_NAMES[k], strlen(PACK_NAMES[k]) + 1);
        print_file(all, g_pack_path[mod][k]);
    }
    for (size_t i = 0; i < g_count; i++) {
        const entry *e = &g_entries[i];
        if (e->rank != rank || is_clutter(e->key)) continue;
        lom_sha256_add(all, e->append ? "A" : "E", 1);
        lom_sha256_add(all, e->key, strlen(e->key) + 1);
        if (!ends_with(e->key, "\\")) print_file(all, e->path);
    }
}

const lom_mods_print *lom_mods_fingerprint(void)
{
    const lom_files_state *files = lom_known_state();
    g_print.files = files->using_copy || files->game.kind == LOM_FILES_ORIGINAL ? ""
                    : files->game.kind == LOM_FILES_MOD && files->game.id            ? files->game.id
                                                                                     : "-";
    g_print.count = g_plan.on;
    if (g_hex[0]) return &g_print;
    static uint8_t each[LOM_MOD_LIMIT][32];
    lom_sha256 all;
    uint8_t digest[32];
    lom_sha256_init(&all);
    lom_sha256_add(&all, "openlom mods 1", 15);
    for (int rank = 1; rank <= g_plan.on; rank++) {
        lom_sha256 one;
        lom_sha256_init(&one);
        print_mod(&one, rank);
        lom_sha256_end(&one, each[rank - 1]);
        print_mod(&all, rank);
        g_labels[rank - 1] =
            (lom_mod_label){g_applied[rank - 1].name, g_applied[rank - 1].version, g_applied[rank - 1].id, each[rank - 1]};
    }
    lom_sha256_end(&all, digest);
    for (int i = 0; i < 32; i++) snprintf(g_hex + 2 * i, 3, "%02x", digest[i]);
    return &g_print;
}

static int grow(lom_storm_layer *out, const char *p, size_t n)
{
    char *t = realloc(out->tail, out->tail_len + n + 1);
    if (!t) return 0;
    memcpy(t + out->tail_len, p, n);
    out->tail = t;
    out->tail_len += n;
    return 1;
}

static uint8_t *load_copy(const char *path, size_t *len)
{
    void *data = SDL_LoadFile(path, len);
    uint8_t *copy = data ? malloc(*len ? *len : 1) : 0;
    if (copy) memcpy(copy, data, *len);
    else SDL_Log("mods: cannot read %s", path);
    SDL_free(data);
    return copy;
}

/* One mod's own main menu script, or NULL: the caller frees it. */
uint8_t *lom_mods_menu_file(const char *root, const char *id, size_t *len)
{
    static const char member[] = "gs\\dlg\\newdlg.gs";
    lom_mod m;
    size_t before = g_count;
    uint8_t *data = 0;
    const char *whole = 0;
    load_mod(root, id, LOM_MOD_LIMIT, &m);
    for (size_t i = before; i < g_count; i++) {
        if (g_entries[i].append) continue;
        if (!data && !strcmp(g_entries[i].key, "gs.mpq/gs\\dlg\\newdlg.gs")) data = load_copy(g_entries[i].path, len);
        else if (!strcmp(g_entries[i].key, "replace/gs.mpq")) whole = g_entries[i].path;
    }
    for (int k = 0; k <= PACKS && !data; k++) {
        const char *path = k < PACKS ? g_pack_path[LOM_MOD_LIMIT][k] : whole;
        if (!path) continue;
        lom_storm_pack *pack = lom_storm_pack_open(path);
        if (lom_storm_pack_has(pack, member)) data = lom_storm_pack_read(pack, member, len);
        lom_storm_pack_close(pack);
    }
    drop_entries(before);
    SDL_free(g_files[LOM_MOD_LIMIT]);
    g_files[LOM_MOD_LIMIT] = 0;
    drop_packs(LOM_MOD_LIMIT);
    return data;
}

/* Some mods keep their main menu in a numbered copy of the script, such as newdlg5.gs. */
#ifdef LOM_XP
static const char NO_NET[] =
    "\r\ntrue[/newdlg /getdialogdict]{knownanywhere? and}forall{newdlg type /integertype eq{\r\n"
    "newdlg getdialogdict type /dicttype eq{newdlg getdialogdict /newgame_additems known{\r\n"
    "userdict /openlom_nonet 4 dict put openlom_nonet /items newdlg getdialogdict /newgame_additems get put\r\n"
    "newdlg getdialogdict /newgame_additems{openlom_nonet /items get exec userdict /selectserviceprovider{startmenudialog\r\n"
    "\"Online play is not available in the Windows XP version\"storydict begin open_messagebox_dialog end}put}put\r\n"
    "}if}if}if}if\r\n";
#endif

static int is_menu_script(const char *key)
{
    static const char stem[] = "gs.mpq/gs\\dlg\\newdlg";
    if (strncmp(key, stem, sizeof stem - 1)) return 0;
    const char *p = key + sizeof stem - 1;
    while (*p >= '0' && *p <= '9') p++;
    return !strcmp(p, ".gs");
}

static void layer(const char *archive, const char *member, lom_storm_layer *out)
{
    char key[KEY_CAP + 40];
    if (snprintf(key, sizeof key, "%s/%s", archive, member) >= (int)sizeof key) return;
    char *slash = strchr(key, '/');
    fold(slash + 1);
    for (char *p = key; p < slash; p++)
        if (*p >= 'A' && *p <= 'Z') *p += 32;
    size_t lo = 0, hi = g_count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (strcmp(g_entries[mid].key, key) < 0) lo = mid + 1;
        else hi = mid;
    }
    size_t end = lo;
    while (end < g_count && !strcmp(g_entries[end].key, key)) end++;
    /* A mod's whole archive wins over every mod below it for the members it holds. */
    int floor = 1;
    for (int i = 0; i < ARCHIVE_COUNT; i++)
        if (!SDL_strcasecmp(archive, ARCHIVES[i]) && lom_storm_pack_has(g_swaps[i].pack, member)) floor = g_swaps[i].rank;
    for (int rank = g_plan.on; rank >= floor && !out->data; rank--) {
        int mod = g_order[rank];
        for (size_t i = lo; i < end && !out->data; i++)
            if (g_entries[i].rank == rank && !g_entries[i].append) out->data = load_copy(g_entries[i].path, &out->size);
        for (int k = 0; k < PACKS && !out->data; k++) {
            if (!lom_storm_pack_has(g_pack[mod][k], member)) continue;
            out->data = lom_storm_pack_read(g_pack[mod][k], member, &out->size);
            if (!out->data) SDL_Log("mods: %s: cannot read %s from %s", g_ids[mod], member, PACK_NAMES[k]);
        }
    }
    for (size_t i = lo; i < end; i++) {
        size_t len = 0;
        if (!g_entries[i].append) continue;
        uint8_t *text = load_copy(g_entries[i].path, &len);
        if (text && grow(out, "\r\n", 2)) grow(out, (const char *)text, len);
        free(text);
    }
    size_t fix_len = 0;
    const char *fix = lom_enhanced_append(archive, member, &fix_len);
    if (fix) grow(out, fix, fix_len);
#ifdef LOM_TEST_HOOKS
    const char *at = getenv("LOM_MODS_PROBE_AT");
    if (at && g_probe_len && !strcmp(slash + 1, at) && grow(out, "\r\n", 2)) grow(out, g_probe, g_probe_len);
#endif
    if (g_menu && !strcmp(key, "gs.mpq/gs\\dlg\\sysdlg.gs")) out->closing = lom_mods_game_script(&out->closing_len);
    if (!is_menu_script(key)) return;
    if (g_menu) {
        size_t len = 0;
        const char *script = lom_mods_menu_script(&len);
        grow(out, script, len);
        if (lom_mods_net_script) {
            script = lom_mods_net_script(&len);
            grow(out, script, len);
        }
#ifdef LOM_XP
        else grow(out, NO_NET, sizeof NO_NET - 1);
#endif
    }
    if (g_probe_len && !getenv("LOM_MODS_PROBE_AT") && grow(out, "\r\n", 2)) grow(out, g_probe, g_probe_len);
}

const lom_mod_plan *lom_mods_init(const char *player_mods)
{
    close_packs();
    drop_entries(0);
    for (int i = 0; i < LOM_MOD_LIMIT; i++) {
        SDL_free(g_files[i]);
        g_files[i] = 0;
    }
    g_setup[0] = g_root[0] = g_names[0] = g_hex[0] = 0;
    g_plan = (lom_mod_plan){0, 0, g_setup, g_root, g_layers, g_names, NULL};
    SDL_free(g_probe);
    g_probe = 0;
    g_probe_len = 0;
    g_menu = lom_mods_menu_wanted();
    take_override();
#ifdef LOM_TEST_HOOKS
    const char *probe = getenv("LOM_MODS_PROBE");
    if (probe && probe[0]) g_probe = SDL_LoadFile(probe, &g_probe_len);
#endif
    const char *folder = getenv("LOM_MODS_DIR");
    if (!folder || !folder[0]) folder = player_mods;
    if (folder && folder[0]) {
        lom_mods_finish_removals(folder);
        load_folder(folder);
    }
    int packs = 0, swaps = 0;
    for (int i = 0; i < LOM_MOD_LIMIT; i++)
        for (int k = 0; k < PACKS; k++) packs |= g_pack[i][k] != 0;
    for (int i = 0; i < ARCHIVE_COUNT; i++) swaps |= g_swaps[i].path != 0;
    lom_storm_set_swap(swaps ? swap_for : 0);
    lom_storm_set_layer(g_menu || g_probe_len || g_count || packs || lom_enhanced_possible() ? layer : 0);
    return &g_plan;
}
