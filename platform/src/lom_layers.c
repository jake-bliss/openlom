#include "lom_copy.h"
#include "lom_files_internal.h"
#include "lom_platform.h"
#include <SDL3/SDL.h>

static struct {
    bool on;
    char base[PATH_MAX_LOM], user[PATH_MAX_LOM], dead_file[PATH_MAX_LOM], cwd[PATH_MAX_LOM];
    char *mod[UNDER_MAX];
    char **dead;
    int mods, n, cap;
    SDL_Mutex *lock;
} L;

#define CWD_TAG "/.lom-game"

static const char *below(const char *path, const char *root)
{
    size_t l = SDL_strlen(root);
    if (!l || SDL_strncasecmp(path, root, l) != 0) return NULL;
    if (path[l] && !is_sep(path[l])) return NULL;
    path += l;
    while (is_sep(*path)) path++;
    return path;
}

static int squash(const char *in, char *out, size_t n)
{
    size_t o = 0;
    out[0] = 0;
    while (*in) {
        size_t c = 0;
        while (in[c] && !is_sep(in[c])) c++;
        if (c == 2 && in[0] == '.' && in[1] == '.') {
            if (!o) return 0;
            while (o && out[o - 1] != '/') o--;
            if (o) o--;
        } else if (c && !(c == 1 && in[0] == '.')) {
            if (o + c + 2 > n) return 0;
            if (o) out[o++] = '/';
            SDL_memcpy(out + o, in, c);
            o += c;
        }
        out[o] = 0;
        in += c;
        while (is_sep(*in)) in++;
    }
    return 1;
}

static const char *under_root(int i) { return i < L.mods ? L.mod[i] : L.base; }

static bool under_stat(const char *rel, char *out, size_t n, SDL_PathInfo *pi)
{
    for (int i = 0; i <= L.mods; i++) {
        lom_files_resolve_in(under_root(i), rel, out, n);
        if (stat_raw(out, pi)) return true;
    }
    return false;
}

static bool under_dir(const char *rel)
{
    char at[PATH_MAX_LOM];
    SDL_PathInfo pi;
    for (int i = 0; i <= L.mods; i++) {
        lom_files_resolve_in(under_root(i), rel, at, sizeof at);
        if (stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY) return true;
    }
    return false;
}

static bool g_match;

int lom_files_confine_match(const char *match_dir, int online)
{
    static bool added;
    g_match = online != 0;
    if (!L.on) return online ? LOM_E_FAIL : LOM_OK;
    bool ok = true;
    if (online && !lom_files_confine_count()) {
        char registry[PATH_MAX_LOM];
        const char *app = SDL_GetBasePath();
        SDL_snprintf(registry, sizeof registry, "%slom_registry.ini", app ? app : "");
        ok = lom_files_confine_add(L.user, 1) == LOM_OK && lom_files_confine_add(L.base, 0) == LOM_OK &&
             lom_files_confine_add(registry, 0) == LOM_OK;
        for (int i = 0; i < L.mods && ok; i++) ok = lom_files_confine_add(L.mod[i], 0) == LOM_OK;
    }
    if (ok && lom_files_confine_count() && !added) added = lom_files_confine_add(match_dir, 1) == LOM_OK;
    return ok && (added || !lom_files_confine_count()) ? LOM_OK : LOM_E_FAIL;
}

int lom_files_add_layer(const char *dir)
{
    if (!L.on || L.mods >= UNDER_MAX - 1) return LOM_E_FAIL;
    char *s = SDL_strdup(dir);
    if (!s) return LOM_E_FAIL;
#ifdef SDL_PLATFORM_WINDOWS
    for (char *c = s; *c; c++) if (*c == '\\') *c = '/';
#endif
    lom_files_trim_seps(s);
    L.mod[L.mods++] = s;
    return LOM_OK;
}

static int layer_rel(const char *p, char *rel, size_t n)
{
    char joined[PATH_MAX_LOM];
    bool absolute = is_sep(p[0]) || (p[0] && p[1] == ':');
    if (absolute) {
        const char *r = below(p, CWD_TAG);
        if (!r) r = below(p, L.user);
        for (int i = 0; i <= L.mods && !r; i++) r = below(p, under_root(i));
        if (!r) return 0;
        p = r;
    } else if (L.cwd[0]) {
        SDL_snprintf(joined, sizeof joined, "%s/%s", L.cwd, p);
        p = joined;
    }
    return squash(p, rel, n) ? 1 : -1;
}

static bool is_dead(const char *rel)
{
    bool hit = false;
    SDL_LockMutex(L.lock);
    for (int i = 0; i < L.n && !hit; i++) hit = below(rel, L.dead[i]) != NULL;
    SDL_UnlockMutex(L.lock);
    return hit;
}

static bool dead_add(const char *rel)
{
    if (L.n == L.cap) {
        int nc = L.cap ? L.cap * 2 : 16;
        char **t = SDL_realloc(L.dead, (size_t)nc * sizeof *t);
        if (!t) return false;
        L.dead = t;
        L.cap = nc;
    }
    char *s = SDL_strdup(rel);
    if (!s) return false;
    L.dead[L.n++] = s;
    return true;
}

static bool dead_record(const char *rel)
{
    if (is_dead(rel)) return true;
    SDL_LockMutex(L.lock);
    bool ok = dead_add(rel);
    SDL_IOStream *io = ok ? SDL_IOFromFile(L.dead_file, "ab") : NULL;
    if (io) {
        ok = SDL_WriteIO(io, rel, SDL_strlen(rel)) == SDL_strlen(rel) && SDL_WriteIO(io, "\n", 1) == 1;
        ok = SDL_CloseIO(io) && ok;
    } else ok = false;
    SDL_UnlockMutex(L.lock);
    return ok;
}

int lom_files_set_layers(const char *base, const char *user)
{
    for (int i = 0; i < L.n; i++) SDL_free(L.dead[i]);
    while (L.mods) SDL_free(L.mod[--L.mods]);
    L.n = 0;
    L.on = false;
    L.cwd[0] = 0;
    if (!base || !user) return LOM_OK;
    SDL_strlcpy(L.base, base, sizeof L.base);
    SDL_strlcpy(L.user, user, sizeof L.user);
#ifdef SDL_PLATFORM_WINDOWS
    for (char *c = L.base; *c; c++) if (*c == '\\') *c = '/';
    for (char *c = L.user; *c; c++) if (*c == '\\') *c = '/';
#endif
    lom_files_trim_seps(L.base);
    lom_files_trim_seps(L.user);
    if (!SDL_CreateDirectory(L.user)) return LOM_E_ACCESS;
    SDL_snprintf(L.dead_file, sizeof L.dead_file, "%s.deleted", L.user);
    if (!L.lock) L.lock = SDL_CreateMutex();
    size_t sz = 0;
    char *text = SDL_LoadFile(L.dead_file, &sz);
    for (char *line = text, *next; line && *line; line = next) {
        next = SDL_strchr(line, '\n');
        if (next) *next++ = 0;
        if (*line) dead_add(line);
    }
    SDL_free(text);
    L.on = true;
    return LOM_OK;
}

void lom_files_layered_read(const char *path, char *out, size_t n)
{
    char rel[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (!in) {
        lom_files_fold_plain(path, out, n);
        return;
    }
    if (in < 0) {
        lom_files_resolve_in(L.base, path, out, n);
        return;
    }
    SDL_PathInfo pi;
    lom_files_resolve_in(L.user, rel, out, n);
    if (stat_raw(out, &pi) || is_dead(rel)) return;
    if (under_stat(rel, base, sizeof base, &pi)) {
        SDL_strlcpy(out, base, n);
        return;
    }
    for (int i = 0; i <= L.mods; i++) {
        lom_files_resolve_in(under_root(i), rel, base, sizeof base);
        if (lom_files_parent_exists(base)) {
            SDL_strlcpy(out, base, n);
            return;
        }
    }
}

int lom_files_layered_write(const char *path, char *out, size_t n, int intent)
{
    char rel[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (in < 0) return LOM_E_ACCESS;
    if (!in) {
        lom_files_fold_plain(path, out, n);
        return LOM_OK;
    }
    SDL_PathInfo pi, bi;
    lom_files_resolve_in(L.user, rel, out, n);
    if (stat_raw(out, &pi)) return LOM_OK;
    bool dead = is_dead(rel);
    bool in_base = !dead && under_stat(rel, base, sizeof base, &bi);
    char par[PATH_MAX_LOM];
    SDL_strlcpy(par, rel, sizeof par);
    char *cut = SDL_strrchr(par, '/');
    if (cut) *cut = 0;
    else par[0] = 0;
    char at[PATH_MAX_LOM];
    lom_files_resolve_in(L.user, par, at, sizeof at);
    bool have = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    if (!have && !(par[0] && is_dead(par)) && under_dir(par)) {
        if (!lom_files_permitted(at, true)) return LOM_E_ACCESS;
        have = SDL_CreateDirectory(at);
    }
    if (!have) return LOM_OK;
    lom_files_resolve_in(L.user, rel, out, n);
    if (intent != W_TRUNC && in_base && bi.type == SDL_PATHTYPE_FILE &&
        !(lom_files_permitted(base, false) && lom_files_permitted(out, true) && lom_copy_file(base, out))) return LOM_E_ACCESS;
    return LOM_OK;
}

int lom_files_layered_remove(const char *path)
{
    char rel[PATH_MAX_LOM], user[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (in < 0) return LOM_E_ACCESS;
    if (!in) {
        SDL_PathInfo pi;
        if (!lom_files_permitted(path, true)) return LOM_E_ACCESS;
        if (!stat_raw(path, &pi)) return LOM_E_NOENT;
        if (pi.type == SDL_PATHTYPE_DIRECTORY) return LOM_E_ACCESS;
        return SDL_RemovePath(path) ? LOM_OK : LOM_E_ACCESS;
    }
    SDL_PathInfo ui, bi;
    lom_files_resolve_in(L.user, rel, user, sizeof user);
    if (!lom_files_permitted(user, true)) return LOM_E_ACCESS;
    bool in_user = stat_raw(user, &ui);
    bool in_base = !is_dead(rel) && under_stat(rel, base, sizeof base, &bi);
    if (!in_user && !in_base) return lom_files_missing_code(user);
    if ((in_user && ui.type == SDL_PATHTYPE_DIRECTORY) || (!in_user && bi.type == SDL_PATHTYPE_DIRECTORY)) return LOM_E_ACCESS;
    if (in_base && !dead_record(rel)) return LOM_E_ACCESS;
    if (in_user && !SDL_RemovePath(user)) return LOM_E_ACCESS;
    return LOM_OK;
}

int lom_files_layered(void) { return L.on; }

int lom_path_chdir(const char *path)
{
    if (!L.on) return LOM_E_FAIL;
    if (!path || !*path) return LOM_E_ARG;
    char tmp[PATH_MAX_LOM], rel[PATH_MAX_LOM], at[PATH_MAX_LOM];
    int e = lom_files_translate(path, tmp, sizeof tmp);
    if (e) return e;
    if (layer_rel(tmp, rel, sizeof rel) != 1) return LOM_E_NOPATH;
    SDL_PathInfo pi;
    lom_files_resolve_in(L.user, rel, at, sizeof at);
    bool found = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    for (int i = 0; i <= L.mods && !found && !is_dead(rel); i++) {
        lom_files_resolve_in(under_root(i), rel, at, sizeof at);
        found = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    }
    if (!found) return LOM_E_NOPATH;
    if (!lom_files_permitted(at, false)) return LOM_E_ACCESS;
    SDL_strlcpy(L.cwd, rel, sizeof L.cwd);
    return LOM_OK;
}

int lom_path_getcwd(char *out, size_t n)
{
    if (!L.on) return LOM_E_FAIL;
    int l = SDL_snprintf(out, n, "%s%s%s", CWD_TAG, L.cwd[0] ? "/" : "", L.cwd);
    return l >= 0 && (size_t)l < n ? LOM_OK : LOM_E_MORE;
}

static SDL_EnumerationResult SDLCALL enum_cb(void *ud, const char *dir, const char *name)
{
    struct enum_acc *a = ud;
    (void)dir;
    if (SDL_strlen(name) >= 260) return SDL_ENUM_CONTINUE;
    if (a->n == a->cap) {
        int nc = a->cap ? a->cap * 2 : 64;
        void *np = SDL_realloc(a->names, (size_t)nc * 260);
        if (!np) return SDL_ENUM_FAILURE;
        a->names = np;
        a->cap = nc;
    }
    SDL_strlcpy(a->names[a->n++], name, 260);
    return SDL_ENUM_CONTINUE;
}

/* The first folder found is the top one: its names are all kept, later folders only add what is not deleted or listed. */
int lom_files_merge_layers(const char *dir, struct enum_acc *acc, char (*dirs)[PATH_MAX_LOM], int **from)
{
    char rel[PATH_MAX_LOM];
    SDL_PathInfo pi;
    int count = 0;
    bool top = true;
    int in = L.on ? layer_rel(dir, rel, sizeof rel) : 0;
    if (in > 0) {
        for (int i = -1; i <= L.mods && !(i >= 0 && is_dead(rel)); i++) {
            lom_files_resolve_in(i < 0 ? L.user : under_root(i), rel, dirs[count], PATH_MAX_LOM);
            if (stat_raw(dirs[count], &pi) && pi.type == SDL_PATHTYPE_DIRECTORY && lom_files_permitted(dirs[count], false)) count++;
            else if (i < 0) top = false;
        }
    } else {
        SDL_strlcpy(dirs[0], dir, PATH_MAX_LOM);
        if (stat_raw(dirs[0], &pi) && pi.type == SDL_PATHTYPE_DIRECTORY) count = 1;
    }
    if (!count) return LOM_E_NOPATH;
    int kept = 0;
    for (int d = 0; d < count; d++) {
        acc->n = kept;
        if (!SDL_EnumerateDirectory(dirs[d], enum_cb, acc)) return LOM_E_ACCESS;
        int *grown = SDL_realloc(*from, (size_t)(acc->n ? acc->n : 1) * sizeof **from);
        if (!grown) return LOM_E_FAIL;
        *from = grown;
        int listed = kept;
        for (int i = listed; i < acc->n; i++) {
            bool hidden = false;
            if (d || !top) {
                char at[PATH_MAX_LOM];
                SDL_snprintf(at, sizeof at, "%s%s%s", rel, *rel ? "/" : "", acc->names[i]);
                hidden = is_dead(at);
                for (int j = 0; j < listed && !hidden; j++) hidden = !SDL_strcasecmp(acc->names[j], acc->names[i]);
            }
            if (!hidden) {
                SDL_memmove(acc->names[kept], acc->names[i], 260);
                grown[kept++] = d;
            }
        }
    }
    acc->n = kept;
    return LOM_OK;
}

const char *lom_files_base(void)
{
    return L.base;
}

bool lom_files_in_match(void)
{
    return g_match;
}
