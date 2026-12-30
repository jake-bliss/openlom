#include "mods_known.h"
#include "lom_copy.h"
#include "lom_storm.h"
#include "mods_sha256.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t name1, name2;
    uint8_t digest[8];
} known_member;

#ifdef LOM_KNOWN_TABLE
#include LOM_KNOWN_TABLE
#else
#include "mods_known_table.h"
#endif

enum { FOUND_DEPTH = 2, LOOKED_MAX = 4000 };

static const struct {
    const char *id, *name;
} MODS[] = {{"gs5r3", "GS5R3"}, {"gsz", "GSZ"}};

const char *lom_known_name(const char *id)
{
    for (size_t i = 0; i < SDL_arraysize(MODS); i++)
        if (!strcmp(MODS[i].id, id)) return MODS[i].name;
    return NULL;
}

static lom_files_state g_state = {{LOM_FILES_ORIGINAL, 0, "", ""}, 0, "", "", 0};
static char g_game[LOM_PATH_N], g_user[LOM_PATH_N], g_copy[2][LOM_PATH_N], g_setup[96];
static lom_mod_plan g_plan;
static int g_settled;
#define BORROWED "originals.net"
#define BORROW_ENV "LOM_NET_ORIGINALS"
static int g_borrow, g_borrowed;
static char g_skipped[256];
static void (*g_others)(lom_known_visit, void *);

void lom_known_others(void (*list)(lom_known_visit, void *)) { g_others = list; }

const lom_files_state *lom_known_state(void) { return &g_state; }

typedef struct {
    const char *want;
    char *out;
    size_t n;
} named;

static SDL_EnumerationResult SDLCALL same_name(void *ud, const char *dir, const char *name)
{
    named *f = ud;
    if (SDL_strcasecmp(name, f->want)) return SDL_ENUM_CONTINUE;
    snprintf(f->out, f->n, "%s%s", dir, name);
    return SDL_ENUM_SUCCESS;
}

/* The file or folder of this name in `dir`, whatever its capitals. */
static int child(const char *dir, const char *name, char *out, size_t n)
{
    named f = {name, out, n};
    out[0] = 0;
    SDL_EnumerateDirectory(dir, same_name, &f);
    return out[0] != 0;
}

static int hash_file(const char *path, uint8_t out[32])
{
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    lom_sha256 s;
    uint8_t buf[65536];
    lom_sha256_init(&s);
    for (size_t got; (got = fread(buf, 1, sizeof buf, f)) != 0;) lom_sha256_add(&s, buf, got);
    int ok = !ferror(f);
    fclose(f);
    lom_sha256_end(&s, out);
    return ok;
}

/* Whether every member a mod package builds from is stored as the original game stores it. Stops at the first that is not. */
static int original(const char *path, const known_member *members, size_t count)
{
    lom_storm_pack *pack = lom_storm_pack_open(path);
    int ok = pack != NULL;
    for (size_t i = 0; ok && i < count; i++) {
        size_t len = 0;
        uint32_t size = 0, flags = 0;
        uint8_t *data = lom_storm_pack_stored(pack, members[i].name1, members[i].name2, LOM_STORM_ANY_SHIFT, &len, &size, &flags);
        lom_sha256 s;
        uint8_t got[32];
        ok = data != NULL;
        if (ok) {
            lom_sha256_init(&s);
            lom_sha256_add(&s, data, len);
            lom_sha256_end(&s, got);
            ok = !memcmp(got, members[i].digest, sizeof members[i].digest);
        }
        free(data);
    }
    lom_storm_pack_close(pack);
    return ok;
}

static int original_gs(const char *path) { return original(path, KNOWN_GS, SDL_arraysize(KNOWN_GS)); }
/* Reading every picture takes a while, so the answer is kept until the file's size or time changes. */
static int original_pic(const char *path)
{
    char note[LOM_PATH_N], line[LOM_PATH_N + 64];
    SDL_PathInfo info;
    int keep = g_user[0] && SDL_GetPathInfo(path, &info) &&
               snprintf(note, sizeof note, "%s/original-pictures.txt", g_user) < (int)sizeof note;
    if (keep) {
        snprintf(line, sizeof line, "%llu %lld %s\n", (unsigned long long)info.size, (long long)info.modify_time, path);
        char *was = SDL_LoadFile(note, NULL);
        int same = was && !strcmp(was, line);
        SDL_free(was);
        if (same) return 1;
    }
    int ok = original(path, KNOWN_PIC, SDL_arraysize(KNOWN_PIC));
    if (ok && keep) SDL_SaveFile(note, line, strlen(line));
    return ok;
}

static void is_mod(lom_files_kind *out, const char *id, int exact)
{
    for (size_t i = 0; i < SDL_arraysize(MODS); i++)
        if (!strcmp(MODS[i].id, id)) *out = (lom_files_kind){LOM_FILES_MOD, exact, MODS[i].id, MODS[i].name};
}

/* Another version of a mod keeps most of the file names that only that mod adds. */
static const char *by_names(const char *gs)
{
    lom_storm_pack *pack = lom_storm_pack_open(gs);
    const char *found = NULL;
    for (size_t m = 0; pack && !found && m < SDL_arraysize(KNOWN_MARK); m++) {
        int have = 0;
        for (int i = 0; i < KNOWN_MARKS; i++) {
            size_t len = 0;
            uint32_t size = 0, flags = 0;
            uint8_t *data = lom_storm_pack_stored(pack, KNOWN_MARK[m].name[i][0], KNOWN_MARK[m].name[i][1], LOM_STORM_ANY_SHIFT,
                                                  &len, &size, &flags);
            have += data != NULL;
            free(data);
        }
        if (have >= KNOWN_MARKS / 2) found = KNOWN_MARK[m].mod;
    }
    lom_storm_pack_close(pack);
    return found;
}

void lom_known_look(const char *game, lom_files_kind *out)
{
    char gs[LOM_PATH_N], pic[LOM_PATH_N];
    uint8_t sha[32];
    *out = (lom_files_kind){LOM_FILES_ORIGINAL, 0, "", ""};
    if (!game || !game[0] || !child(game, "gs.mpq", gs, sizeof gs)) return;
    if (hash_file(gs, sha))
        for (size_t i = 0; i < SDL_arraysize(KNOWN_WHOLE); i++)
            if (!strcmp(KNOWN_WHOLE[i].archive, "gs.mpq") && !memcmp(sha, KNOWN_WHOLE[i].sha256, 32)) {
                is_mod(out, KNOWN_WHOLE[i].mod, 1);
                return;
            }
    int gs_ok = original_gs(gs);
    if (!gs_ok) {
        const char *id = by_names(gs);
        if (id) {
            is_mod(out, id, 0);
            return;
        }
    }
    if (!gs_ok || (child(game, "pic.mpq", pic, sizeof pic) && !original_pic(pic))) out->kind = LOM_FILES_CHANGED;
}

int lom_known_blocks(const char *id, const char **one, const char **two)
{
    size_t i = 0;
    while (i < SDL_arraysize(MODS) && strcmp(MODS[i].id, id)) i++;
    if (i == SDL_arraysize(MODS) || g_state.using_copy || g_state.game.kind == LOM_FILES_ORIGINAL) return 0;
    *two = "See Originals on the Mods screen.";
    if (g_state.game.kind == LOM_FILES_CHANGED) *one = "Your game files are changed.";
    else if (strcmp(g_state.game.id, id))
        *one = strcmp(g_state.game.id, "gsz") ? "Your game files already hold GS5R3." : "Your game files already hold GSZ.";
    else if (g_state.game.exact) {
        *one = "You already have this.";
        *two = "It is part of your game files.";
    } else {
        *one = "You have a version of it in your";
        *two = "game files.";
    }
    return 1;
}

static int user_path(char *out, const char *rest);

const char *lom_known_refuses(const char *id, int whole_game)
{
    const char *one, *two;
    if (lom_known_blocks(id, &one, &two)) return one;
    if (!whole_game || g_state.using_copy || g_state.game.kind != LOM_FILES_MOD) return NULL;
    return strcmp(g_state.game.id, "gsz") ? "Your game files already hold GS5R3." : "Your game files already hold GSZ.";
}

void lom_known_skipped(const char *name)
{
    size_t used = strlen(g_skipped);
    snprintf(g_skipped + used, sizeof g_skipped - used, "%s%.60s", used ? ", " : "", name);
}

int lom_known_notice(char *out, size_t n)
{
    char told[LOM_PATH_N], now[320];
    if (!g_user[0] || !user_path(told, "mods-not-loaded.txt")) return 0;
    if (!g_skipped[0]) {
        SDL_RemovePath(told);
        return 0;
    }
    snprintf(now, sizeof now, "%s|%s\n", g_skipped, g_state.game.id);
    size_t len = 0;
    char *was = SDL_LoadFile(told, &len);
    int same = was && !strcmp(was, now);
    SDL_free(was);
    if (same) return 0;
    SDL_SaveFile(told, now, strlen(now));
    if (g_state.game.kind == LOM_FILES_MOD)
        snprintf(out, n, "Not loaded: %s. Your game files already hold %s, so the game starts with those. "
                 "See Originals on the Mods screen.", g_skipped, g_state.game.name);
    else
        snprintf(out, n, "Not loaded: %s. Your game files are changed, so the game starts with those. "
                 "See Originals on the Mods screen.", g_skipped);
    return 1;
}

void lom_known_line(const char *game, char *out, size_t n)
{
    lom_files_kind k;
    lom_known_look(game, &k);
    out[0] = 0;
    if (k.kind == LOM_FILES_MOD)
        snprintf(out, n, "These game files already have %s%s in them. It will run as it is.", k.exact ? "" : "a version of ", k.name);
    else if (k.kind == LOM_FILES_CHANGED)
        snprintf(out, n, "These game files have been changed. The game will run with them as they are.");
}

static int user_path(char *out, const char *rest) { return snprintf(out, LOM_PATH_N, "%s/%s", g_user, rest) < LOM_PATH_N; }

static int is_dir(const char *path)
{
    SDL_PathInfo info;
    return SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_DIRECTORY;
}

/* Only ever our own copies, by name. */
static void drop_copies(const char *folder)
{
    static const char *const names[] = {"gs.mpq", "pic.mpq"};
    char path[LOM_PATH_N], rel[64];
    for (size_t i = 0; i < 2; i++) {
        snprintf(rel, sizeof rel, "%s/%s", folder, names[i]);
        if (user_path(path, rel)) SDL_RemovePath(path);
    }
    if (user_path(path, folder)) SDL_RemovePath(path);
}

int lom_known_stop_using(void)
{
    char path[LOM_PATH_N];
    if (!g_user[0] || !user_path(path, "originals")) return 0;
    drop_copies("originals");
    return !is_dir(path);
}

const char *lom_known_copy(const char *archive)
{
    if (!g_state.using_copy) return NULL;
    if (!SDL_strcasecmp(archive, "gs.mpq")) return g_copy[0];
    if (!SDL_strcasecmp(archive, "pic.mpq")) return g_copy[1];
    return NULL;
}

/* Never writes over a save, and a save only appears under its name once it is whole. */
typedef struct {
    const char *from, *to, *folder;
    char *deleted;
    int ok;
} seeding;

static int listed(const char *deleted, const char *folder, const char *name)
{
    char want[LOM_PATH_N];
    size_t n = (size_t)snprintf(want, sizeof want, "%s/%s", folder, name);
    for (const char *line = deleted; line && *line; line += strcspn(line, "\n"), line += *line == '\n')
        if (strcspn(line, "\r\n") == n && !SDL_strncasecmp(line, want, n)) return 1;
    return 0;
}

static SDL_EnumerationResult SDLCALL seed_one(void *ud, const char *dir, const char *name)
{
    seeding *s = ud;
    char from[LOM_PATH_N], to[LOM_PATH_N], part[LOM_PATH_N], there[LOM_PATH_N];
    SDL_PathInfo info;
    (void)dir;
    snprintf(from, sizeof from, "%s/%s", s->from, name);
    if (!SDL_GetPathInfo(from, &info) || info.type != SDL_PATHTYPE_FILE || listed(s->deleted, s->folder, name) ||
        child(s->to, name, there, sizeof there))
        return SDL_ENUM_CONTINUE;
    snprintf(to, sizeof to, "%s/%s", s->to, name);
    snprintf(part, sizeof part, "%s/.seeding", s->to);
    if (!lom_copy_file(from, part) || !SDL_RenamePath(part, to)) {
        SDL_RemovePath(part);
        s->ok = 0;
        return SDL_ENUM_FAILURE;
    }
    return SDL_ENUM_CONTINUE;
}

/* A folder that already holds a mod has saves made with it in the normal setup and in the game folder. The mod's own
   setup gets a copy of them once. The marker is written last, so a copy that was stopped is finished at the next start. */
static void seed(const char *setup)
{
    static const char *const folders[] = {"savegame", "Multisav"};
    char marker[LOM_PATH_N], layer[LOM_PATH_N], normal[LOM_PATH_N], rel[160], deleted[LOM_PATH_N];
    SDL_PathInfo info;
    snprintf(rel, sizeof rel, "setups/%s/.seeded", setup);
    if (!user_path(marker, rel) || SDL_GetPathInfo(marker, &info)) return;
    snprintf(rel, sizeof rel, "setups/%s/game", setup);
    if (!user_path(layer, rel) || !user_path(normal, "game") || !user_path(deleted, "game.deleted")) return;
    char *gone = SDL_LoadFile(deleted, NULL);
    int ok = 1;
    for (size_t i = 0; ok && i < SDL_arraysize(folders); i++) {
        char to[LOM_PATH_N], from[LOM_PATH_N];
        snprintf(to, sizeof to, "%s/%s", layer, folders[i]);
        ok = SDL_CreateDirectory(to);
        /* The normal setup's copy of a save is newer than the game folder's, so it goes first. */
        const char *roots[] = {normal, g_game};
        for (int r = 0; ok && r < 2; r++) {
            if (!child(roots[r], folders[i], from, sizeof from) || !is_dir(from)) continue;
            seeding s = {from, to, folders[i], r ? gone : NULL, 1};
            ok = SDL_EnumerateDirectory(from, seed_one, &s) && s.ok;
        }
    }
    SDL_free(gone);
    if (ok && !SDL_SaveFile(marker, "1\n", 2)) ok = 0;
    if (!ok) SDL_Log("mods: not every save could be copied to %s; trying again at the next start", layer);
}

void lom_known_settle(const char *game, const char *player_mods)
{
    memset(&g_state, 0, sizeof g_state);
    g_borrowed = 0;
    g_state.game.id = g_state.game.name = "";
    g_game[0] = g_user[0] = g_skipped[0] = 0;
    g_settled = 1;
    if (!game || !game[0] || !player_mods || !player_mods[0]) return;
    snprintf(g_game, sizeof g_game, "%s", game);
    snprintf(g_user, sizeof g_user, "%s", player_mods);
    char *slash = strrchr(g_user, '/');
    if (!slash) return;
    *slash = 0;
    SDL_CreateDirectory(g_user);
    lom_known_look(game, &g_state.game);
    drop_copies("originals.new");
    /* Asked for by the run before, for this run only. */
    if (SDL_getenv(BORROW_ENV)) {
        g_borrow = 1;
        SDL_unsetenv_unsafe(BORROW_ENV);
    }
    char folder[LOM_PATH_N];
    if (!g_borrow) drop_copies(BORROWED);
    else if (g_state.game.kind != LOM_FILES_ORIGINAL && user_path(folder, BORROWED) &&
             child(folder, "gs.mpq", g_copy[0], LOM_PATH_N) && child(folder, "pic.mpq", g_copy[1], LOM_PATH_N) &&
             original_gs(g_copy[0]) && original_pic(g_copy[1])) {
        g_state.using_copy = g_borrowed = 1;
        return;
    }
    if (!user_path(folder, "originals")) return;
    if (g_state.game.kind == LOM_FILES_ORIGINAL) {
        /* Verified or reinstalled: the copies have done their work. */
        if (is_dir(folder)) drop_copies("originals");
        return;
    }
    g_state.using_copy = child(folder, "gs.mpq", g_copy[0], LOM_PATH_N) && child(folder, "pic.mpq", g_copy[1], LOM_PATH_N) &&
                         original_gs(g_copy[0]) && original_pic(g_copy[1]);
}

const lom_mod_plan *lom_known_apply(const char *game, const char *player_mods, const lom_mod_plan *plan)
{
    static char base[LOM_PATH_N];
    if (!g_settled) lom_known_settle(game, player_mods);
    g_settled = 0;
    if (!plan) return plan;
    g_plan = *plan;
    if (!game || !game[0] || !g_user[0] || g_state.game.kind == LOM_FILES_ORIGINAL) return plan;
    if (g_state.using_copy) {
        if (!user_path(base, g_borrowed ? BORROWED : "originals")) return plan;
        g_plan.base = base;
        SDL_Log("mods: reading the original files openlom copied, over the game folder");
        return &g_plan;
    }
    SDL_Log("mods: the game files hold %s", g_state.game.kind == LOM_FILES_MOD ? g_state.game.name : "changes");
    if (g_state.game.kind == LOM_FILES_MOD && !g_plan.setup[0]) {
        snprintf(g_setup, sizeof g_setup, "%s%s", g_state.game.id, g_state.game.exact ? "" : "-files");
        seed(g_setup);
        g_plan.setup = g_setup;
    }
    return &g_plan;
}

/* A game saved while a mod was in the game files loads wrong without it, and nothing in the save says which it is. */
int lom_known_warning(char *out, size_t n)
{
    static const char *const setups[][2] = {{"gs5r3", "GS5R3"}, {"gs5r3-files", "GS5R3"}, {"gsz", "GSZ"}, {"gsz-files", "GSZ"}};
    if (!g_user[0] || g_borrowed || (g_plan.setup && g_plan.setup[0])) return 0;
    if (g_state.game.kind != LOM_FILES_ORIGINAL && !g_state.using_copy) return 0;
    for (size_t i = 0; i < SDL_arraysize(setups); i++) {
        char seeded[LOM_PATH_N], told[LOM_PATH_N], rel[96];
        SDL_PathInfo info;
        snprintf(rel, sizeof rel, "setups/%s/.seeded", setups[i][0]);
        if (!user_path(seeded, rel) || !SDL_GetPathInfo(seeded, &info)) continue;
        snprintf(rel, sizeof rel, "setups/%s/.told", setups[i][0]);
        if (!user_path(told, rel) || SDL_GetPathInfo(told, &info)) continue;
        SDL_SaveFile(told, "1\n", 2);
        snprintf(out, n, "Saved games made while %s was in your game files will not load right without it. "
                 "Add %s from Get mods to play them.", setups[i][1], setups[i][1]);
        return 1;
    }
    return 0;
}

typedef struct {
    int looked, depth;
} hunt;

static uint64_t size_of(const char *path)
{
    SDL_PathInfo info;
    return SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE ? info.size : 0;
}

static int may_be_archive(const char *name)
{
    const char *dot = strrchr(name, '.');
    return SDL_strcasestr(name, "mpq") || (dot && (!SDL_strcasecmp(dot, ".bak") || !SDL_strcasecmp(dot, ".old") ||
                                                   !SDL_strcasecmp(dot, ".orig")));
}

static void take(const char *path)
{
    uint64_t size = size_of(path);
    if (!size) return;
    if (!g_state.found_gs[0] && original_gs(path)) snprintf(g_state.found_gs, LOM_PATH_N, "%s", path);
    else if (!g_state.found_pic[0] && original_pic(path)) snprintf(g_state.found_pic, LOM_PATH_N, "%s", path);
}

static int found_both(void) { return g_state.found_gs[0] && g_state.found_pic[0]; }

static SDL_EnumerationResult SDLCALL search(void *ud, const char *dir, const char *name)
{
    hunt *h = ud;
    char path[LOM_PATH_N];
    SDL_PathInfo info;
    if (name[0] == '.' || ++h->looked > LOOKED_MAX || snprintf(path, sizeof path, "%s%s", dir, name) >= (int)sizeof path ||
        !SDL_GetPathInfo(path, &info))
        return SDL_ENUM_CONTINUE;
    if (info.type == SDL_PATHTYPE_DIRECTORY && h->depth < FOUND_DEPTH) {
        h->depth++;
        SDL_EnumerateDirectory(path, search, h);
        h->depth--;
    } else if (info.type == SDL_PATHTYPE_FILE && may_be_archive(name)) {
        take(path);
    }
    return found_both() ? SDL_ENUM_SUCCESS : SDL_ENUM_CONTINUE;
}

static int another(void *ud, const char *dir)
{
    char path[LOM_PATH_N];
    (void)ud;
    if (child(dir, "gs.mpq", path, sizeof path)) take(path);
    if (child(dir, "pic.mpq", path, sizeof path)) take(path);
    return found_both();
}

void lom_known_find(void)
{
    static char done[LOM_PATH_N];
    if (!g_game[0] || g_state.game.kind == LOM_FILES_ORIGINAL || g_state.using_copy) return;
    if (found_both() && !strcmp(done, g_game)) return;
    g_state.found_gs[0] = g_state.found_pic[0] = 0;
    g_state.found_bytes = 0;
    snprintf(done, sizeof done, "%s", g_game);
    hunt h = {0, 0};
    SDL_EnumerateDirectory(g_game, search, &h);
    if (!found_both() && g_others) g_others(another, NULL);
    if (found_both()) g_state.found_bytes = size_of(g_state.found_gs) + size_of(g_state.found_pic);
    else g_state.found_gs[0] = g_state.found_pic[0] = 0;
}

static int copy_checked(const char *from, const char *to, int (*check)(const char *))
{
    uint8_t a[32], b[32];
    return lom_copy_file(from, to) && hash_file(from, a) && hash_file(to, b) && !memcmp(a, b, 32) && check(to);
}

static int copy_found(const char *into, char *why, size_t n)
{
    char next[LOM_PATH_N], gs[LOM_PATH_N], pic[LOM_PATH_N], done[LOM_PATH_N];
    snprintf(why, n, "The files could not be copied. Is the disk full?");
    if (!found_both() || !user_path(next, "originals.new") || !user_path(gs, "originals.new/gs.mpq") ||
        !user_path(pic, "originals.new/pic.mpq") || !user_path(done, into))
        return 0;
    drop_copies("originals.new");
    /* The folder takes its name only when both copies in it are whole. */
    int ok = SDL_CreateDirectory(next) && copy_checked(g_state.found_gs, gs, original_gs) &&
             copy_checked(g_state.found_pic, pic, original_pic);
    if (ok) {
        drop_copies(into);
        ok = SDL_RenamePath(next, done);
    }
    if (!ok) drop_copies("originals.new");
    return ok;
}

int lom_known_use_found(char *why, size_t n) { return copy_found("originals", why, n); }

int lom_known_borrow_found(char *why, size_t n)
{
    if (!copy_found(BORROWED, why, n)) return 0;
    SDL_setenv_unsafe(BORROW_ENV, "1", 1);
    return 1;
}

int lom_known_borrowed(void) { return g_borrowed; }

void lom_known_keep_borrowed(void)
{
    if (g_borrowed) SDL_setenv_unsafe(BORROW_ENV, "1", 1);
}
