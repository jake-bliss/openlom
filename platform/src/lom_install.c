#include "lom_install.h"
#include "lom_platform.h"
#include "lom_copy.h"
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#ifndef RRF_SUBKEY_WOW6432KEY
#define RRF_SUBKEY_WOW6432KEY 0x00020000
#endif
#else
#include <limits.h>
#include <unistd.h>
#endif

#ifndef LOM_FIND_INSTALL
#define LOM_FIND_INSTALL 0
#endif

#define PATH_N 1024
#define MAX_CHILDREN 2048
#define STEAM_APP "404040"

#if defined(SDL_PLATFORM_WINDOWS)
#define HOST_OS LOM_OS_WINDOWS
#elif defined(SDL_PLATFORM_APPLE)
#define HOST_OS LOM_OS_MAC
#else
#define HOST_OS LOM_OS_LINUX
#endif

typedef struct walk {
    int os, automatic;
    const lom_install_env *env;
    lom_install_visit visit;
    void *ud;
} walk;

static const char *const required[] = {"lomse.exe", "gs.mpq", "imp.mpq", "pic.mpq", "sndfx.mpq", "map/"};

static void join(char *out, size_t n, const char *dir, const char *rel)
{
    char raw[PATH_N];
    size_t l = SDL_strlen(dir);
    while (l > 1 && (dir[l - 1] == '/' || dir[l - 1] == '\\')) l--;
    SDL_snprintf(raw, sizeof raw, "%.*s%s%s", (int)l, dir, *rel ? "/" : "", rel);
    if (lom_path_resolve(raw, out, n) != LOM_OK) SDL_strlcpy(out, raw, n);
#ifdef SDL_PLATFORM_WINDOWS
    SDL_strlcpy(out, raw, n);
#endif
    if (out[0] && out[1] == ':' && !out[2]) SDL_strlcat(out, "/", n);
}

static int kind_of(const char *path)
{
    SDL_PathInfo pi;
    return SDL_GetPathInfo(path, &pi) ? (int)pi.type : (int)SDL_PATHTYPE_NONE;
}

static int has_file(const char *dir, const char *name)
{
    char p[PATH_N];
    join(p, sizeof p, dir, name);
    return kind_of(p) == SDL_PATHTYPE_FILE;
}

static int has_dir(const char *dir, const char *name)
{
    char p[PATH_N];
    join(p, sizeof p, dir, name);
    return kind_of(p) == SDL_PATHTYPE_DIRECTORY;
}

int lom_install_check(const char *dir, char *missing, size_t n)
{
    int ok = 1;
    if (missing && n) missing[0] = 0;
    for (size_t i = 0; i < sizeof required / sizeof *required; i++) {
        char name[64];
        SDL_strlcpy(name, required[i], sizeof name);
        size_t l = SDL_strlen(name);
        int folder = l && name[l - 1] == '/';
        if (folder) name[l - 1] = 0;
        if (folder ? has_dir(dir, name) : has_file(dir, name)) continue;
        if (missing && n) {
            if (!ok) SDL_strlcat(missing, ", ", n);
            SDL_strlcat(missing, name, n);
            if (folder) SDL_strlcat(missing, " (folder)", n);
        }
        ok = 0;
    }
    return ok;
}

static int guarded(const walk *w, const char *dir)
{
    static const char *const fenced[] = {"Documents", "Desktop", "Downloads", "Library/Containers", "Library/Group Containers",
                                         "Library/Mobile Documents", "Library/CloudStorage", "Pictures", "Movies", "Music"};
    if (!w->automatic || w->os != LOM_OS_MAC || !w->env || !w->env->home) return 0;
    char real[PATH_N * 4];
    SDL_strlcpy(real, dir, sizeof real);
#ifndef SDL_PLATFORM_WINDOWS
    char link[PATH_MAX];
    if (realpath(dir, link)) SDL_strlcpy(real, link, sizeof real);
#endif
    for (size_t i = 0; i < sizeof fenced / sizeof *fenced; i++) {
        char bad[PATH_N];
        SDL_snprintf(bad, sizeof bad, "%s%s/%s", w->env->root, w->env->home, fenced[i]);
        size_t l = SDL_strlen(bad);
        const char *both[2] = {dir, real};
        for (int k = 0; k < 2; k++)
            if (!SDL_strncasecmp(both[k], bad, l) && (!both[k][l] || both[k][l] == '/')) return 1;
    }
    return 0;
}

typedef struct names {
    char **v;
    int n, cap;
} names;

static SDL_EnumerationResult SDLCALL collect(void *ud, const char *dir, const char *name)
{
    names *a = ud;
    (void)dir;
    if (a->n >= MAX_CHILDREN) return SDL_ENUM_SUCCESS;
    if (a->n == a->cap) {
        int nc = a->cap ? a->cap * 2 : 64;
        char **t = SDL_realloc(a->v, (size_t)nc * sizeof *t);
        if (!t) return SDL_ENUM_FAILURE;
        a->v = t;
        a->cap = nc;
    }
    char *s = SDL_strdup(name);
    if (s) a->v[a->n++] = s;
    return SDL_ENUM_CONTINUE;
}

static int by_name(const void *x, const void *y)
{
    const char *a = *(char *const *)x, *b = *(char *const *)y;
    int ea = SDL_strcasecmp(a, "English") != 0, eb = SDL_strcasecmp(b, "English") != 0;
    if (ea != eb) return ea - eb;
    int c = SDL_strcasecmp(a, b);
    return c ? c : SDL_strcmp(a, b);
}

static int ours(const char *name)
{
    static const char *const marks[] = {"lords of magic", "lordsofmagic", "lords_of_magic", "lords.of.magic", "lomse", "lom se"};
    for (size_t i = 0; i < sizeof marks / sizeof *marks; i++)
        if (SDL_strcasestr(name, marks[i])) return 1;
    return !SDL_strcasecmp(name, "lom") || !SDL_strcasecmp(name, "lom.app");
}

typedef int (*child_fn)(walk *w, const char *path, const char *name);

static int children(walk *w, const char *dir, child_fn fn)
{
    if (guarded(w, dir) || kind_of(dir) != SDL_PATHTYPE_DIRECTORY) return 0;
    names a = {0};
    SDL_EnumerateDirectory(dir, collect, &a);
    if (a.n) SDL_qsort(a.v, (size_t)a.n, sizeof *a.v, by_name);
    int stop = 0;
    for (int i = 0; i < a.n; i++) {
        char p[PATH_N];
        SDL_snprintf(p, sizeof p, "%s/%s", dir, a.v[i]);
        if (!stop) stop = fn(w, p, a.v[i]);
        SDL_free(a.v[i]);
    }
    SDL_free(a.v);
    return stop;
}

static int offer(walk *w, const char *dir)
{
    if (guarded(w, dir) || !has_file(dir, "lomse.exe")) return 0;
    return w->visit(w->ud, dir);
}

static int offer_child(walk *w, const char *path, const char *name)
{
    (void)name;
    return kind_of(path) == SDL_PATHTYPE_DIRECTORY ? offer(w, path) : 0;
}

static int game_at(walk *w, const char *dir)
{
    if (offer(w, dir)) return 1;
    return children(w, dir, offer_child);
}

static int named_child(walk *w, const char *path, const char *name)
{
    return ours(name) ? game_at(w, path) : 0;
}

static int named_in(walk *w, const char *base, const char *rel)
{
    char p[PATH_N];
    join(p, sizeof p, base, rel);
    return children(w, p, named_child);
}

static int quoted(const char **s, char *out, size_t n)
{
    const char *p = *s;
    size_t k = 0;
    if (*p != '"') return 0;
    for (p++; *p && *p != '"'; p++) {
        if (*p == '\\' && p[1]) p++;
        if (k + 1 < n) out[k++] = *p;
    }
    out[k] = 0;
    *s = *p ? p + 1 : p;
    return 1;
}

static int vdf_values(const char *file, const char *key, int numbered, int (*fn)(void *ud, const char *value), void *ud)
{
    size_t sz = 0;
    char *text = SDL_LoadFile(file, &sz);
    int stop = 0;
    for (char *line = text, *next; line && !stop; line = next) {
        next = SDL_strchr(line, '\n');
        if (next) *next++ = 0;
        const char *p = line;
        char k[128], v[PATH_N];
        while (*p == ' ' || *p == '\t') p++;
        if (!quoted(&p, k, sizeof k)) continue;
        while (*p == ' ' || *p == '\t') p++;
        if (!quoted(&p, v, sizeof v)) continue;
        int number = numbered && *k && strspn(k, "0123456789") == SDL_strlen(k) && SDL_strpbrk(v, "/\\");
        if (!SDL_strcasecmp(k, key) || number) stop = fn(ud, v);
    }
    SDL_free(text);
    return stop;
}

typedef struct steam {
    walk *w;
    const char *prefix;
    char lib[PATH_N];
} steam;

static int steam_installdir(void *ud, const char *value)
{
    steam *s = ud;
    char rel[PATH_N], p[PATH_N];
    SDL_snprintf(rel, sizeof rel, "steamapps/common/%s", value);
    join(p, sizeof p, s->lib, rel);
    return game_at(s->w, p);
}

static int steam_library(steam *s, const char *lib)
{
    char p[PATH_N];
    if (guarded(s->w, lib)) return 0;
    SDL_strlcpy(s->lib, lib, sizeof s->lib);
    join(p, sizeof p, lib, "steamapps/appmanifest_" STEAM_APP ".acf");
    if (vdf_values(p, "installdir", 0, steam_installdir, s)) return 1;
    return named_in(s->w, lib, "steamapps/common");
}

static void windows_path(const char *prefix, const char *win, char *out, size_t n)
{
    char rel[PATH_N];
    if (!prefix || !win[0] || win[1] != ':') {
        SDL_strlcpy(out, win, n);
        return;
    }
    char letter = (char)SDL_tolower(win[0]);
    const char *rest = win + 2;
    while (*rest == '\\' || *rest == '/') rest++;
    if (letter == 'c') SDL_snprintf(rel, sizeof rel, "drive_c/%s", rest);
    else SDL_snprintf(rel, sizeof rel, "dosdevices/%c:/%s", letter, rest);
    if (letter == 'c') join(out, n, prefix, rel);
    else SDL_snprintf(out, n, "%s/%s", prefix, rel);
    for (char *c = out; *c; c++)
        if (*c == '\\') *c = '/';
}

static int steam_listed(void *ud, const char *value)
{
    steam *s = ud;
    char lib[PATH_N];
    windows_path(s->prefix, value, lib, sizeof lib);
    return steam_library(s, lib);
}

static int steam_root(walk *w, const char *root, const char *prefix)
{
    steam s = {.w = w, .prefix = prefix};
    char p[PATH_N];
    if (guarded(w, root) || kind_of(root) != SDL_PATHTYPE_DIRECTORY) return 0;
    if (steam_library(&s, root)) return 1;
    join(p, sizeof p, root, "steamapps/libraryfolders.vdf");
    if (vdf_values(p, "path", 1, steam_listed, &s)) return 1;
    join(p, sizeof p, root, "config/libraryfolders.vdf");
    return vdf_values(p, "path", 1, steam_listed, &s);
}

static int wine_prefix(walk *w, const char *prefix)
{
    static const char *const places[] = {"", "GOG Games", "Games", "Sierra", "Program Files", "Program Files (x86)",
                                         "Program Files/GOG.com", "Program Files (x86)/GOG.com",
                                         "Program Files/GOG Galaxy/Games", "Program Files (x86)/GOG Galaxy/Games",
                                         "Program Files/Sierra", "Program Files (x86)/Sierra", "Program Files/Sierra On-Line",
                                         "Program Files (x86)/Sierra On-Line"};
    static const char *const steams[] = {"drive_c/Program Files (x86)/Steam", "drive_c/Program Files/Steam"};
    char c[PATH_N], p[PATH_N];
    if (guarded(w, prefix) || !has_dir(prefix, "drive_c")) return 0;
    join(c, sizeof c, prefix, "drive_c");
    for (size_t i = 0; i < sizeof places / sizeof *places; i++)
        if (named_in(w, c, places[i])) return 1;
    for (size_t i = 0; i < sizeof steams / sizeof *steams; i++) {
        join(p, sizeof p, prefix, steams[i]);
        if (steam_root(w, p, prefix)) return 1;
    }
    return 0;
}

static int wrapper(walk *w, const char *app)
{
    static const char *const inside[] = {"Contents/SharedSupport/prefix", "Contents/SharedSupport/wineprefix", "Contents/Resources"};
    char p[PATH_N];
    for (size_t i = 0; i < sizeof inside / sizeof *inside; i++) {
        join(p, sizeof p, app, inside[i]);
        if (wine_prefix(w, p)) return 1;
    }
    return 0;
}

static int app_child(walk *w, const char *path, const char *name)
{
    size_t l = SDL_strlen(name);
    if (l < 4 || SDL_strcasecmp(name + l - 4, ".app")) return 0;
    if (wrapper(w, path)) return 1;
    if (!ours(name)) return 0;
    static const char *const inside[] = {"Contents/Resources", "Contents/Resources/game", "Contents/Resources/Game"};
    for (size_t i = 0; i < sizeof inside / sizeof *inside; i++) {
        char p[PATH_N];
        join(p, sizeof p, path, inside[i]);
        if (game_at(w, p) || children(w, p, named_child)) return 1;
    }
    return 0;
}

static int prefix_child(walk *w, const char *path, const char *name)
{
    (void)name;
    return wine_prefix(w, path);
}

static int proton_child(walk *w, const char *path, const char *name)
{
    char p[PATH_N];
    (void)name;
    join(p, sizeof p, path, "pfx");
    return wine_prefix(w, p);
}

static void under_home(const lom_install_env *e, const char *rel, char *out, size_t n)
{
    char h[PATH_N];
    SDL_snprintf(h, sizeof h, "%s%s", e->root, e->home);
    join(out, n, h, rel);
}

static void under_root(const lom_install_env *e, const char *abs, char *out, size_t n)
{
    SDL_snprintf(out, n, "%s%s", e->root, abs);
}

#define EACH(list, i) for (size_t i = 0; i < sizeof(list) / sizeof *(list); i++)

static int search_mac(walk *w)
{
    static const char *const apps[] = {"Applications", "Applications/Wineskin", "Applications/Sikarugir", "Applications/Kegworks",
                                       "Applications/CrossOver"};
    char p[PATH_N];
    under_home(w->env, "Library/Application Support/Steam", p, sizeof p);
    if (steam_root(w, p, NULL)) return 1;
    under_root(w->env, "/Applications", p, sizeof p);
    if (children(w, p, named_child)) return 1;
    under_home(w->env, "Applications", p, sizeof p);
    if (children(w, p, named_child)) return 1;
    under_home(w->env, "GOG Games", p, sizeof p);
    if (children(w, p, named_child)) return 1;
    under_home(w->env, "Games", p, sizeof p);
    if (children(w, p, named_child)) return 1;
    under_root(w->env, "/Applications", p, sizeof p);
    if (children(w, p, app_child)) return 1;
    EACH(apps, i) {
        under_home(w->env, apps[i], p, sizeof p);
        if (children(w, p, app_child)) return 1;
    }
    under_home(w->env, ".wine", p, sizeof p);
    if (wine_prefix(w, p)) return 1;
    under_home(w->env, "Library/Application Support/CrossOver/Bottles", p, sizeof p);
    return children(w, p, prefix_child);
}

static int search_linux(walk *w)
{
    static const char *const steams[] = {".local/share/Steam", ".steam/steam", ".steam/root", ".steam/debian-installation",
                                         ".var/app/com.valvesoftware.Steam/.local/share/Steam",
                                         "snap/steam/common/.local/share/Steam"};
    static const char *const games[] = {"GOG Games", "Games", "Games/Heroic"};
    static const char *const prefixes[] = {".wine"};
    static const char *const holders[] = {".local/share/wineprefixes", "Games", "Games/Heroic/Prefixes",
                                          "Games/Heroic/Prefixes/default", ".cxoffice", ".PlayOnLinux/wineprefix",
                                          ".local/share/bottles/bottles",
                                          ".var/app/com.usebottles.bottles/data/bottles/bottles"};
    char p[PATH_N], q[PATH_N];
    EACH(steams, i) {
        under_home(w->env, steams[i], p, sizeof p);
        if (steam_root(w, p, NULL)) return 1;
    }
    EACH(games, i) {
        under_home(w->env, games[i], p, sizeof p);
        if (children(w, p, named_child)) return 1;
    }
    EACH(prefixes, i) {
        under_home(w->env, prefixes[i], p, sizeof p);
        if (wine_prefix(w, p)) return 1;
    }
    EACH(holders, i) {
        under_home(w->env, holders[i], p, sizeof p);
        if (children(w, p, prefix_child)) return 1;
    }
    EACH(steams, i) {
        under_home(w->env, steams[i], p, sizeof p);
        join(q, sizeof q, p, "steamapps/compatdata");
        if (children(w, q, proton_child)) return 1;
    }
    return 0;
}

#ifdef SDL_PLATFORM_WINDOWS
static int registry_string(HKEY root, const wchar_t *key, const wchar_t *value, char *out, size_t n)
{
    wchar_t wide[PATH_N];
    DWORD cb = sizeof wide;
    if (RegGetValueW(root, key, value, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6432KEY, NULL, wide, &cb) != ERROR_SUCCESS &&
        (cb = sizeof wide, RegGetValueW(root, key, value, RRF_RT_REG_SZ, NULL, wide, &cb) != ERROR_SUCCESS))
        return 0;
    char *u = SDL_iconv_wchar_utf8(wide);
    if (!u) return 0;
    SDL_strlcpy(out, u, n);
    SDL_free(u);
    return 1;
}

static int search_registry(walk *w)
{
    static const wchar_t *const gog[] = {L"SOFTWARE\\WOW6432Node\\GOG.com\\Games", L"SOFTWARE\\GOG.com\\Games"};
    char p[PATH_N];
    if (registry_string(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath", p, sizeof p) && steam_root(w, p, NULL)) return 1;
    EACH(gog, i) {
        HKEY k;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, gog[i], 0, KEY_READ, &k) != ERROR_SUCCESS) continue;
        wchar_t sub[64];
        DWORD len = 64;
        int stop = 0;
        for (DWORD at = 0; !stop && at < 1024 && RegEnumKeyExW(k, at, sub, &len, NULL, NULL, NULL, NULL) == ERROR_SUCCESS; at++, len = 64)
            if (registry_string(k, sub, L"path", p, sizeof p)) {
                const char *tail = SDL_strrchr(p, '\\');
                if (ours(tail ? tail + 1 : p)) stop = game_at(w, p);
            }
        RegCloseKey(k);
        if (stop) return 1;
    }
    return 0;
}
#endif

static int search_windows(walk *w)
{
    static const char *const under_pf[] = {"GOG Galaxy/Games", "GOG.com", "Sierra", "Sierra On-Line", ""};
    static const char *const drives[] = {"C:", "D:", "E:", "F:"};
    static const char *const on_drive[] = {"GOG Games", "Games", "Sierra", "SteamLibrary/steamapps/common", ""};
    const char *pf[2] = {w->env->program_files_x86, w->env->program_files};
    char p[PATH_N], q[PATH_N];
#ifdef SDL_PLATFORM_WINDOWS
    if (!*w->env->root && search_registry(w)) return 1;
#endif
    for (int i = 0; i < 2; i++) {
        if (!pf[i]) continue;
        SDL_snprintf(q, sizeof q, "%s%s", w->env->root, pf[i]);
        join(p, sizeof p, q, "Steam");
        if (steam_root(w, p, NULL)) return 1;
        EACH(under_pf, j)
            if (named_in(w, q, under_pf[j])) return 1;
    }
    EACH(drives, i) {
        SDL_snprintf(q, sizeof q, "%s%s%s", w->env->root, *w->env->root ? "/" : "", drives[i]);
        join(p, sizeof p, q, "SteamLibrary");
        if (steam_root(w, p, NULL)) return 1;
        EACH(on_drive, j)
            if (named_in(w, q, on_drive[j])) return 1;
    }
    return 0;
}

int lom_install_search(const lom_install_env *env, lom_install_visit visit, void *ud)
{
    walk w = {.os = env->os, .automatic = 1, .env = env, .visit = visit, .ud = ud};
    if (env->os == LOM_OS_MAC) return search_mac(&w);
    if (env->os == LOM_OS_WINDOWS) return search_windows(&w);
    return search_linux(&w);
}

int lom_install_locate(int os, const char *picked, lom_install_visit visit, void *ud)
{
    walk w = {.os = os, .visit = visit, .ud = ud};
    if (game_at(&w, picked)) return 1;
    size_t l = SDL_strlen(picked);
    while (l > 1 && (picked[l - 1] == '/' || picked[l - 1] == '\\')) l--;
    if (l > 4 && !SDL_strncasecmp(picked + l - 4, ".app", 4)) {
        if (wrapper(&w, picked)) return 1;
        static const char *const inside[] = {"Contents/Resources", "Contents/Resources/game"};
        EACH(inside, i) {
            char p[PATH_N];
            join(p, sizeof p, picked, inside[i]);
            if (game_at(&w, p) || children(&w, p, named_child)) return 1;
        }
        return 0;
    }
    if (wine_prefix(&w, picked)) return 1;
    if (has_dir(picked, "steamapps") && steam_root(&w, picked, NULL)) return 1;
    return named_in(&w, picked, "") || named_in(&w, picked, "steamapps/common");
}

typedef struct pickup {
    const lom_install_ops *ops;
    char *dir;
    size_t n;
    char why[PATH_N * 2];
} pickup;

static int take(void *ud, const char *dir)
{
    pickup *k = ud;
    char missing[256], exe[PATH_N], err[512];
    if (!lom_install_check(dir, missing, sizeof missing)) {
        if (!k->why[0])
            SDL_snprintf(k->why, sizeof k->why, "The game folder %s is incomplete.\nMissing: %s", dir, missing);
        return 0;
    }
    join(exe, sizeof exe, dir, "lomse.exe");
    err[0] = 0;
    if (!k->ops->load(exe, err, sizeof err)) {
        SDL_strlcpy(k->why, err[0] ? err : "That copy of the game cannot be used.", sizeof k->why);
        return 0;
    }
    SDL_strlcpy(k->dir, dir, k->n);
    return 1;
}

static void cut_last(char *path)
{
    size_t l = SDL_strlen(path);
    while (l && path[l - 1] != '/' && path[l - 1] != '\\') l--;
    while (l > 1 && (path[l - 1] == '/' || path[l - 1] == '\\')) l--;
    path[l] = 0;
}

static int own_folder(const lom_install_env *env, pickup *k)
{
    walk w = {.os = env->os, .automatic = 1, .env = env};
    char at[PATH_N];
    if (!env->program || !*env->program) return 0;
    SDL_strlcpy(at, env->program, sizeof at);
    size_t l = SDL_strlen(at);
    while (l > 1 && (at[l - 1] == '/' || at[l - 1] == '\\')) at[--l] = 0;
    char *bundle = env->os == LOM_OS_MAC ? SDL_strcasestr(at, ".app/Contents") : NULL;
    if (bundle) {
        bundle[4] = 0;
        cut_last(at);
    }
    for (int i = 0; i < 2 && *at; i++, cut_last(at))
        if (!guarded(&w, at) && lom_install_check(at, NULL, 0) && take(k, at)) return 1;
    return 0;
}

static void explain(pickup *k, const char *picked)
{
    char missing[256];
    if (k->why[0]) return;
    lom_install_check(picked, missing, sizeof missing);
    if (kind_of(picked) != SDL_PATHTYPE_DIRECTORY)
        SDL_snprintf(k->why, sizeof k->why, "%s is not a folder.", picked);
    else
        SDL_snprintf(k->why, sizeof k->why, "No copy of Lords of Magic Special Edition is in %s.\nMissing: %s", picked, missing);
}

static void absolute(const char *in, char *out, size_t n)
{
    int rooted = in[0] == '/' || in[0] == '\\' || (in[0] && in[1] == ':');
    char *cwd = rooted ? NULL : SDL_GetCurrentDirectory();
    SDL_snprintf(out, n, "%s%s", cwd ? cwd : "", in);
    SDL_free(cwd);
    size_t l = SDL_strlen(out);
#ifdef SDL_PLATFORM_WINDOWS
    while (l > 1 && out[l - 1] == '"') out[--l] = 0;
#endif
    while (l > 1 && (out[l - 1] == '/' || out[l - 1] == '\\')) out[--l] = 0;
}

static void remember(const char *file, const char *dir)
{
    if (file && !SDL_SaveFile(file, dir, SDL_strlen(dir))) SDL_Log("cannot remember the game folder in %s: %s", file, SDL_GetError());
}

int lom_install_choose(const lom_install_ops *ops, const lom_install_env *env, const char *explicit_dir, const char *remember_file,
                       char *dir, size_t n)
{
    pickup k = {.ops = ops, .dir = dir, .n = n};
    char at[PATH_N];
    if (explicit_dir && *explicit_dir) {
        absolute(explicit_dir, at, sizeof at);
        if (lom_install_locate(env->os, at, take, &k)) return 1;
        explain(&k, at);
        ops->tell(ops->ud, k.why);
        return 0;
    }
    if (!env->ask && own_folder(env, &k)) return 1;
    if (!env->ask && remember_file) {
        size_t sz = 0;
        char *old = SDL_LoadFile(remember_file, &sz);
        if (old) {
            old[strcspn(old, "\r\n")] = 0;
            int ok = *old && lom_install_locate(env->os, old, take, &k);
            SDL_free(old);
            if (ok) return 1;
        }
    }
    k.why[0] = 0;
    if (!env->ask && lom_install_search(env, take, &k)) {
        remember(remember_file, dir);
        return 1;
    }
    for (;;) {
        char message[PATH_N * 3], picked[PATH_N];
        const char *first = k.why[0] ? k.why : env->ask ? "" : "Lords of Magic Special Edition was not found.";
        SDL_snprintf(message, sizeof message, "%s%s%s", first, *first ? "\n\n" : "",
                     "Choose the folder your copy of the game is installed in.");
        if (!ops->pick(ops->ud, message, picked, sizeof picked)) return 0;
        k.why[0] = 0;
        absolute(picked, at, sizeof at);
        if (lom_install_locate(env->os, at, take, &k)) {
            remember(remember_file, dir);
            if (ops->note) ops->note(ops->ud, dir);
            return 1;
        }
        explain(&k, at);
    }
}

static int headless(void)
{
    const char *v = SDL_getenv("LOM_T3_HEADLESS");
    if (v && *v && *v != '0') return 1;
    v = SDL_getenv("SDL_VIDEO_DRIVER");
    if (!v) v = SDL_getenv("SDL_VIDEODRIVER");
    return v && !SDL_strcasecmp(v, "dummy");
}

typedef struct folder {
    SDL_AtomicInt done;
    char path[PATH_N], error[256];
} folder;

static void SDLCALL picked_folder(void *ud, const char *const *list, int filter)
{
    folder *f = ud;
    (void)filter;
    if (!list) SDL_strlcpy(f->error, SDL_GetError(), sizeof f->error);
    else if (list[0]) SDL_strlcpy(f->path, list[0], sizeof f->path);
    SDL_SetAtomicInt(&f->done, 1);
}

static void ui_tell(void *ud, const char *message)
{
    (void)ud;
    SDL_Log("%s", message);
    if (!headless()) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Lords of Magic", message, NULL);
}

static void (*g_describe)(const char *game, char *out, size_t n);

void lom_install_describe(void (*line)(const char *, char *, size_t)) { g_describe = line; }

void lom_install_warn(const char *text)
{
    SDL_Log("mods: %s", text);
    if (!headless()) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Lords of Magic", text, NULL);
}

/* Information only: the folder is used whatever it says. */
static void ui_note(void *ud, const char *dir)
{
    char line[256] = "";
    (void)ud;
    if (g_describe) g_describe(dir, line, sizeof line);
    if (!line[0]) return;
    SDL_Log("%s", line);
    if (!headless()) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Lords of Magic", line, NULL);
}

static int ui_pick(void *ud, const char *message, char *out, size_t n)
{
    (void)ud;
    if (headless()) {
        SDL_Log("%s\nStart with --game <folder> or set LOM_GAME_DIR.", message);
        return 0;
    }
    const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Quit"},
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Choose Folder"},
    };
    const SDL_MessageBoxData box = {SDL_MESSAGEBOX_INFORMATION, NULL, "Lords of Magic", message, 2, buttons, NULL};
    int answer = 0;
    if (!SDL_ShowMessageBox(&box, &answer) || answer != 1) return 0;
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) return 0;
    static folder f;
    SDL_zero(f);
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_TITLE_STRING, "Choose your Lords of Magic folder");
    SDL_SetStringProperty(props, SDL_PROP_FILE_DIALOG_ACCEPT_STRING, "Use This Folder");
    SDL_ShowFileDialogWithProperties(SDL_FILEDIALOG_OPENFOLDER, picked_folder, &f, props);
    while (!SDL_GetAtomicInt(&f.done)) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    SDL_DestroyProperties(props);
    SDL_PumpEvents();
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    if (f.error[0]) {
        char why[512];
        SDL_snprintf(why, sizeof why, "The folder picker could not open (%s).\nStart the game with --game <folder> instead.", f.error);
        ui_tell(NULL, why);
    }
    if (!f.path[0]) return 0;
    SDL_strlcpy(out, f.path, n);
    return 1;
}

static const char *g_explicit;
static int g_ask;
static char g_game[PATH_N];

const char *lom_install_game(void) { return g_game; }

static int user_dir(char *out, size_t n)
{
    const char *env = SDL_getenv("LOM_USER_DIR");
    if (env && *env) {
        absolute(env, out, n);
        return SDL_CreateDirectory(out);
    }
    char *pref = SDL_GetPrefPath("lom-native", "Lords of Magic");
    if (!pref) return 0;
    absolute(pref, out, n);
    SDL_free(pref);
    return 1;
}

static lom_install_env host_env(void);

int lom_install_find(char *dir, size_t n)
{
    char user[PATH_N], keep[PATH_N];
    const lom_install_ops ops = {lom_data_load, ui_pick, ui_tell, NULL, ui_note};
    lom_install_env env = host_env();
    env.ask = g_ask;
    const char *given = g_explicit ? g_explicit : SDL_getenv("LOM_GAME_DIR");
    int have_user = user_dir(user, sizeof user);
    if (have_user) SDL_snprintf(keep, sizeof keep, "%s/install.txt", user);
    return lom_install_choose(&ops, &env, given, have_user ? keep : NULL, dir, n);
}

void lom_install_others(lom_install_visit visit, void *ud)
{
    lom_install_env env = host_env();
    lom_install_search(&env, visit, ud);
}

static lom_install_env host_env(void)
{
    lom_install_env env = {.os = HOST_OS};
    env.root = SDL_getenv("LOM_SEARCH_ROOT");
    if (!env.root) env.root = "";
#ifdef SDL_PLATFORM_WINDOWS
    env.home = SDL_getenv("USERPROFILE");
#else
    env.home = SDL_getenv("HOME");
#endif
    if (!env.home) env.home = "";
    env.program_files = SDL_getenv("ProgramFiles");
    env.program_files_x86 = SDL_getenv("ProgramFiles(x86)");
    env.program = SDL_GetBasePath();
    return env;
}

static int take_args(int *argc, char **argv)
{
    int k = 1;
    g_explicit = NULL;
    g_ask = 0;
    for (int i = 1; i < *argc; i++) {
        if (!SDL_strcmp(argv[i], "--choose")) g_ask = 1;
        else if (!SDL_strcmp(argv[i], "--game")) {
            if (i + 1 >= *argc) return 0;
            g_explicit = argv[++i];
        } else if (!SDL_strncmp(argv[i], "--game=", 7)) g_explicit = argv[i] + 7;
        else if (SDL_strncmp(argv[i], "-psn_", 5)) argv[k++] = argv[i];
    }
    *argc = k;
    return 1;
}

static int change_dir(const char *dir)
{
#ifdef SDL_PLATFORM_WINDOWS
    wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", dir, SDL_strlen(dir) + 1);
    int ok = w && SetCurrentDirectoryW(w);
    SDL_free(w);
    return ok;
#else
    return chdir(dir) == 0;
#endif
}

static int flag(const char *name)
{
    const char *v = SDL_getenv(name);
    return v && *v && *v != '0';
}

static const lom_mod_plan *(*g_mods)(const char *player_mods);
static void (*g_look)(const char *game, const char *player_mods);
static const lom_mod_plan *(*g_known)(const char *game, const char *player_mods, const lom_mod_plan *plan);

void lom_install_known(const lom_mod_plan *(*apply)(const char *, const char *, const lom_mod_plan *)) { g_known = apply; }

void lom_install_looks(void (*look)(const char *, const char *)) { g_look = look; }

void lom_install_mods(const lom_mod_plan *(*load)(const char *player_mods)) { g_mods = load; }

static int copy_if_file(const char *from, const char *to)
{
    char real[PATH_N];
    SDL_PathInfo pi;
    if (lom_path_resolve(from, real, sizeof real) != LOM_OK || !SDL_GetPathInfo(real, &pi) || pi.type != SDL_PATHTYPE_FILE)
        return 1;
    return lom_copy_file(real, to);
}

typedef struct {
    const char *from, *to;
    int ok;
} copying;

static SDL_EnumerationResult SDLCALL copy_leader(void *ud, const char *dir, const char *name)
{
    copying *c = ud;
    char from[PATH_N], to[PATH_N];
    (void)dir;
    SDL_snprintf(from, sizeof from, "%s/%s", c->from, name);
    SDL_snprintf(to, sizeof to, "%s/%s", c->to, name);
    c->ok = copy_if_file(from, to);
    return c->ok ? SDL_ENUM_CONTINUE : SDL_ENUM_FAILURE;
}

/* A new setup starts with the player's settings and leaders and no saved games. The list of hidden names is written
   last, so a setup that was not finished is made again. */
static int seed_setup(const char *normal, const char *layer)
{
    char dead[PATH_N], from[PATH_N], to[PATH_N], real[PATH_N], list[8192] = "savegame\nmultisav\n";
    SDL_PathInfo pi;
    SDL_snprintf(dead, sizeof dead, "%s.deleted", layer);
    if (SDL_GetPathInfo(dead, &pi)) return 1;
    static const char *const folders[] = {"savegame", "Multisav", "custldr"};
    for (size_t i = 0; i < SDL_arraysize(folders); i++) {
        SDL_snprintf(to, sizeof to, "%s/%s", layer, folders[i]);
        if (!SDL_CreateDirectory(to)) return 0;
    }
    SDL_snprintf(from, sizeof from, "%s/lom.cfg", normal);
    SDL_snprintf(to, sizeof to, "%s/lom.cfg", layer);
    if (!copy_if_file(from, to)) return 0;
    SDL_snprintf(from, sizeof from, "%s/custldr", normal);
    SDL_snprintf(to, sizeof to, "%s/custldr", layer);
    if (lom_path_resolve(from, real, sizeof real) == LOM_OK && SDL_GetPathInfo(real, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY) {
        copying c = {real, to, 1};
        if (!SDL_EnumerateDirectory(real, copy_leader, &c) || !c.ok) return 0;
    }
    SDL_snprintf(from, sizeof from, "%s.deleted", normal);
    char *gone = SDL_LoadFile(from, NULL);
    for (char *line = gone, *next; line && *line; line = next) {
        next = SDL_strchr(line, '\n');
        if (next) *next++ = 0;
        if (!SDL_strncasecmp(line, "custldr/", 8) || !SDL_strcasecmp(line, "lom.cfg")) {
            SDL_strlcat(list, line, sizeof list);
            SDL_strlcat(list, "\n", sizeof list);
        }
    }
    SDL_free(gone);
    return SDL_SaveFile(dead, list, SDL_strlen(list));
}

/* The game folder is only ever read. Saves and settings go to the player folder: one for each save setup. */
int lom_install_enter(const char *game, const lom_mod_plan *plan)
{
    char user[PATH_N], normal[PATH_N], layer[PATH_N], why[PATH_N * 2];
    if (!user_dir(user, sizeof user)) {
        ui_tell(NULL, "The folder for saves and settings could not be created.");
        return 0;
    }
    SDL_snprintf(normal, sizeof normal, "%s/game", user);
    int own = plan && plan->setup[0];
    if (own) SDL_snprintf(layer, sizeof layer, "%s/setups/%s/game", user, plan->setup);
    else SDL_strlcpy(layer, normal, sizeof layer);
    lom_files_confine_reset();
    int ok = (!own || (SDL_CreateDirectory(layer) && seed_setup(normal, layer))) && lom_files_set_layers(game, layer) == LOM_OK;
    if (ok && plan && plan->on) {
        char registry[PATH_N];
        const char *app = SDL_GetBasePath();
        SDL_snprintf(registry, sizeof registry, "%slom_registry.ini", app ? app : "");
        for (int i = 0; i < plan->layers && ok; i++) ok = lom_files_add_layer(plan->layer[i]) == LOM_OK;
        if (plan->base) ok = ok && lom_files_add_layer(plan->base) == LOM_OK && lom_files_confine_add(plan->base, 0) == LOM_OK;
        ok = ok && lom_files_confine_add(layer, 1) == LOM_OK && lom_files_confine_add(game, 0) == LOM_OK &&
             lom_files_confine_add(plan->root, 0) == LOM_OK && lom_files_confine_add(registry, 0) == LOM_OK;
    }
    if (ok && plan && !plan->on && plan->base) ok = lom_files_add_layer(plan->base) == LOM_OK;
    if (!ok || !change_dir(layer)) {
        SDL_snprintf(why, sizeof why, "Cannot write saves and settings to %s.", layer);
        ui_tell(NULL, why);
        return 0;
    }
    SDL_Log("game files: %s\nsaves and settings: %s", game, layer);
    return 1;
}

int lom_install_boot(int *argc, char **argv)
{
    if (!take_args(argc, argv)) {
        ui_tell(NULL, "--game needs a folder.");
        return 0;
    }
    const char *named = g_explicit ? g_explicit : SDL_getenv("LOM_GAME_DIR");
    int find = (named && *named) || g_ask || (!flag("LOM_RUN_HERE") && (LOM_FIND_INSTALL || flag("LOM_FIND_INSTALL")));
    char err[512], dir[PATH_N], user[PATH_N];
    if (!find) {
        char found[PATH_N];
        const char *exe = SDL_getenv("LOM_EXE");
        if (!exe) exe = lom_path_resolve("lomse.exe", found, sizeof found) == LOM_OK ? found : "lomse.exe";
        err[0] = 0;
        if (!lom_data_load(exe, err, sizeof err)) {
            ui_tell(NULL, err);
            return 0;
        }
        const lom_mod_plan *plan = g_mods ? g_mods(NULL) : NULL;
        if (!plan || !plan->on) return 1;
        char *here = SDL_GetCurrentDirectory();
        int entered = here && lom_install_enter(here, plan);
        SDL_free(here);
        return entered;
    }
    if (!lom_install_find(dir, sizeof dir)) return 0;
    const lom_mod_plan *plan = NULL;
    if (g_mods) {
        char mods[PATH_N];
        int have = user_dir(user, sizeof user);
        if (have) SDL_snprintf(mods, sizeof mods, "%s/mods", user);
        if (g_look && have) g_look(dir, mods);
        plan = g_mods(have ? mods : NULL);
        if (g_known && have) plan = g_known(dir, mods, plan);
    }
#ifdef SDL_PLATFORM_WINDOWS
    SDL_Log("mods on: %s", plan && plan->on ? plan->names : "none");
#endif
    if (!lom_install_enter(dir, plan)) return 0;
    SDL_strlcpy(g_game, dir, sizeof g_game);
    return 1;
}
