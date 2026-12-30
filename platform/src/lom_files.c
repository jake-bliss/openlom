#include "lom_platform.h"
#include "lom_internal.h"
#include "lom_system.h"
#include "lom_copy.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#define LOM_NATIVE_SEP '\\'
#else
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#define LOM_NATIVE_SEP '/'
#endif

#define PATH_MAX_LOM 1024
#define UNDER_MAX 65

static bool g_force_fold;

static bool is_sep(char c) { return c == '/' || c == '\\'; }

void lom_path_force_fold(bool on) { g_force_fold = on; }

static bool stat_raw(const char *p, SDL_PathInfo *pi)
{
    return SDL_GetPathInfo(p, pi);
}

#ifndef SDL_PLATFORM_WINDOWS
struct find_ci {
    const char *want;
    char found[256];
    bool exact, any;
};

static SDL_EnumerationResult SDLCALL find_ci_cb(void *ud, const char *dir, const char *name)
{
    struct find_ci *f = ud;
    (void)dir;
    if (SDL_strcasecmp(name, f->want) != 0) return SDL_ENUM_CONTINUE;
    if (!f->any || SDL_strcmp(name, f->want) == 0) {
        SDL_strlcpy(f->found, name, sizeof f->found);
        f->any = true;
        if (SDL_strcmp(name, f->want) == 0) {
            f->exact = true;
            return SDL_ENUM_SUCCESS;
        }
    }
    return SDL_ENUM_CONTINUE;
}

static void append(char *out, size_t n, const char *s)
{
    size_t l = SDL_strlen(out);
    SDL_strlcpy(out + l, s, n - l);
}

static void fold_resolve(const char *in, char *out, size_t n)
{
    char comp[256];
    out[0] = 0;
    const char *p = in;
    bool rest_raw = false;
    if (*p == '/') {
        append(out, n, "/");
        while (*p == '/') p++;
    }
    while (*p) {
        size_t cl = 0;
        while (p[cl] && p[cl] != '/') cl++;
        bool last = p[cl] == 0;
        if (cl >= sizeof comp) cl = sizeof comp - 1;
        SDL_memcpy(comp, p, cl);
        comp[cl] = 0;
        const char *adv = p;
        while (*adv && *adv != '/') adv++;
        p = adv;
        while (*p == '/') p++;
        const char *use = comp;
        struct find_ci f = {.want = comp};
        if (!rest_raw && cl && SDL_strcmp(comp, ".") != 0 && SDL_strcmp(comp, "..") != 0) {
            char cand[PATH_MAX_LOM];
            SDL_strlcpy(cand, out, sizeof cand);
            append(cand, sizeof cand, comp);
            SDL_PathInfo pi;
            if ((!g_force_fold || !SDL_strcmp(out, "/")) && stat_raw(cand, &pi)) {
                use = comp;
            } else {
                SDL_EnumerateDirectory(out[0] ? out : ".", find_ci_cb, &f);
                if (f.any) use = f.found;
                else rest_raw = true;
            }
        }
        append(out, n, use);
        if (!last) append(out, n, "/");
    }
}
#endif

static const uint16_t cp1252_high[32] = {
    0x20ac, 0x81, 0x201a, 0x192, 0x201e, 0x2026, 0x2020, 0x2021, 0x2c6, 0x2030, 0x160, 0x2039, 0x152, 0x8d, 0x17d, 0x8f,
    0x90, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014, 0x2dc, 0x2122, 0x161, 0x203a, 0x153, 0x9d, 0x17e, 0x178,
};

static uint32_t utf8_next(const char **s)
{
    const unsigned char *p = (const unsigned char *)*s;
    uint32_t c = p[0];
    int n = c < 0x80 ? 0 : (c & 0xe0) == 0xc0 && c >= 0xc2 ? 1 : (c & 0xf0) == 0xe0 ? 2 : (c & 0xf8) == 0xf0 && c <= 0xf4 ? 3 : -1;
    if (n < 0) { *s += 1; return 0xffffffffu; }
    if (n) c &= 0x3fu >> n;
    for (int i = 1; i <= n; i++) {
        if ((p[i] & 0xc0) != 0x80) { *s += 1; return 0xffffffffu; }
        c = c << 6 | (p[i] & 0x3f);
    }
    *s += n + 1;
    return c;
}

static uint32_t compose(uint32_t base, uint32_t mark)
{
    static const struct { uint16_t mark; const char *base; const unsigned char to[14]; } t[] = {
        {0x300, "AEIOUaeiou", {0xc0, 0xc8, 0xcc, 0xd2, 0xd9, 0xe0, 0xe8, 0xec, 0xf2, 0xf9}},
        {0x301, "AEIOUYaeiouy", {0xc1, 0xc9, 0xcd, 0xd3, 0xda, 0xdd, 0xe1, 0xe9, 0xed, 0xf3, 0xfa, 0xfd}},
        {0x302, "AEIOUaeiou", {0xc2, 0xca, 0xce, 0xd4, 0xdb, 0xe2, 0xea, 0xee, 0xf4, 0xfb}},
        {0x303, "ANOano", {0xc3, 0xd1, 0xd5, 0xe3, 0xf1, 0xf5}},
        {0x308, "AEIOUaeiouyY", {0xc4, 0xcb, 0xcf, 0xd6, 0xdc, 0xe4, 0xeb, 0xef, 0xf6, 0xfc, 0xff, 0x9f}},
        {0x30a, "Aa", {0xc5, 0xe5}},
        {0x30c, "SsZz", {0x8a, 0x9a, 0x8e, 0x9e}},
        {0x327, "Cc", {0xc7, 0xe7}},
    };
    if (!base || base > 0x7f) return 0;
    for (size_t i = 0; i < sizeof t / sizeof *t; i++) {
        const char *at = t[i].mark == mark ? strchr(t[i].base, (int)base) : NULL;
        if (at) return t[i].to[at - t[i].base];
    }
    return 0;
}

int lom_utf8_to_ansi(const char *utf8, char *out, size_t n)
{
    size_t k = 0;
    int exact = 1;
    if (!n) return 0;
    while (*utf8 && k + 1 < n) {
        uint32_t c = utf8_next(&utf8), b = 0;
        const char *after = utf8;
        uint32_t made = *after ? compose(c, utf8_next(&after)) : 0;
        if (made) { b = made; utf8 = after; }
        else if (c < 0x80 || (c >= 0xa0 && c <= 0xff)) b = c;
        else
            for (int i = 0; i < 32; i++)
                if (cp1252_high[i] == c) b = 0x80u + (uint32_t)i;
        if (!b) { b = '?'; exact = 0; }
        out[k++] = (char)b;
    }
    out[k] = 0;
    return exact && !*utf8;
}

int lom_ansi_to_utf8(const char *ansi, char *out, size_t n)
{
    size_t k = 0;
    while (*ansi) {
        const char *next = ansi;
        uint32_t c = utf8_next(&next);
        if (k + 5 > n) return 0;
        if (c != 0xffffffffu) {
            while (ansi < next) out[k++] = *ansi++;
            continue;
        }
        c = (unsigned char)*ansi++;
        if (c < 0xa0) c = cp1252_high[c - 0x80];
        if (c < 0x800) {
            out[k++] = (char)(0xc0 | c >> 6);
            out[k++] = (char)(0x80 | (c & 0x3f));
        } else {
            out[k++] = (char)(0xe0 | c >> 12);
            out[k++] = (char)(0x80 | (c >> 6 & 0x3f));
            out[k++] = (char)(0x80 | (c & 0x3f));
        }
    }
    out[k] = 0;
    return 1;
}

int lom_name_invalid(const char *path)
{
    if (!path) return 0;
    if (((path[0] >= 'A' && path[0] <= 'Z') || (path[0] >= 'a' && path[0] <= 'z')) && path[1] == ':') path += 2;
    size_t end = SDL_strlen(path);
    while (end && (path[end - 1] == '/' || path[end - 1] == '\\')) end--;
    while (end && path[end - 1] != '/' && path[end - 1] != '\\')
        if (SDL_strchr("*?\"<>|", path[--end])) return 1;
    return 0;
}

static bool parent_exists(const char *rp)
{
    char par[PATH_MAX_LOM];
    SDL_strlcpy(par, rp, sizeof par);
    size_t l = SDL_strlen(par);
    while (l > 1 && is_sep(par[l - 1])) par[--l] = 0;
    while (l > 0 && !is_sep(par[l - 1])) par[--l] = 0;
    if (!l) return true;
    while (l > 1 && is_sep(par[l - 1])) par[--l] = 0;
    if (l == 2 && par[1] == ':') return true;
    SDL_PathInfo pi;
    return stat_raw(par, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
}

static int missing_code(const char *rp)
{
    return parent_exists(rp) ? LOM_E_NOENT : LOM_E_NOPATH;
}

static struct {
    bool on;
    char base[PATH_MAX_LOM], user[PATH_MAX_LOM], dead_file[PATH_MAX_LOM], cwd[PATH_MAX_LOM];
    char *mod[UNDER_MAX];
    char **dead;
    int mods, n, cap;
    SDL_Mutex *lock;
} L;

enum { W_MODIFY, W_APPEND, W_TRUNC };

#define CWD_TAG "/.lom-game"

static void resolve_in(const char *root, const char *rel, char *out, size_t n)
{
    char full[PATH_MAX_LOM];
    SDL_snprintf(full, sizeof full, "%s%s%s", root, *rel ? "/" : "", rel);
#ifdef SDL_PLATFORM_WINDOWS
    SDL_strlcpy(out, full, n);
#else
    fold_resolve(full, out, n);
#endif
}

static void trim_seps(char *s)
{
    size_t l = SDL_strlen(s);
    while (l > 1 && is_sep(s[l - 1])) s[--l] = 0;
}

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
        resolve_in(under_root(i), rel, out, n);
        if (stat_raw(out, pi)) return true;
    }
    return false;
}

static bool under_dir(const char *rel)
{
    char at[PATH_MAX_LOM];
    SDL_PathInfo pi;
    for (int i = 0; i <= L.mods; i++) {
        resolve_in(under_root(i), rel, at, sizeof at);
        if (stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY) return true;
    }
    return false;
}

static bool g_match;

/* Once a root is added, only paths that really lie under a root are served: links are followed first. */
static struct {
    char *root[UNDER_MAX + 8];
    bool write[UNDER_MAX + 8];
    int n;
} C;

#ifdef SDL_PLATFORM_WINDOWS
static HANDLE open_path(const char *path)
{
    wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
    HANDLE h = !w ? INVALID_HANDLE_VALUE : CreateFileW(w, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                                       NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    SDL_free(w);
    return h;
}

static bool identity(const char *path, BY_HANDLE_FILE_INFORMATION *info)
{
    HANDLE h = open_path(path);
    if (h == INVALID_HANDLE_VALUE) return false;
    bool ok = GetFileInformationByHandle(h, info);
    CloseHandle(h);
    return ok;
}

#ifdef LOM_XP
static DWORD final_path(const char *path, HANDLE h, wchar_t *out, DWORD n)
{
    wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
    DWORD got = w ? GetFullPathNameW(w, n, out, NULL) : 0;
    SDL_free(w);
    if (!got || got >= n) return 0;
    bool unc = out[0] == L'\\' && out[1] == L'\\', prefixed = unc && out[2] == L'?';
    DWORD from = prefixed ? 7 : 3;
    if (unc && !prefixed)
        for (int parts = 0, i = 2; i < (int)got && parts < 2; i++)
            if (out[i] == L'\\' && ++parts == 2) from = i + 1;
    for (DWORD i = from; i <= got; i++) {
        wchar_t c = out[i];
        if (c && c != L'\\') continue;
        out[i] = 0;
        DWORD a = GetFileAttributesW(out);
        out[i] = c;
        if (a == INVALID_FILE_ATTRIBUTES || (a & FILE_ATTRIBUTE_REPARSE_POINT)) return 0;
    }
    DWORD full = GetLongPathNameW(out, out, n);
    if (!full || full + 8 >= n) return 0;
    if (prefixed) return full;
    DWORD skip = unc ? 2 : 0, add = unc ? 8 : 4;
    SDL_memmove(out + add, out + skip, (full - skip + 1) * sizeof *out);
    SDL_memcpy(out, unc ? L"\\\\?\\UNC\\" : L"\\\\?\\", add * sizeof *out);
    return full - skip + add;
}
#else
static DWORD final_path(const char *path, HANDLE h, wchar_t *out, DWORD n)
{
    return GetFinalPathNameByHandleW(h, out, n, FILE_NAME_NORMALIZED);
}
#endif

static bool real_path(const char *path, char *out, size_t n, bool *missing)
{
    wchar_t wide[PATH_MAX_LOM];
    HANDLE h = open_path(path);
    *missing = false;
    if (h == INVALID_HANDLE_VALUE) {
        wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
        *missing = w && GetFileAttributesW(w) == INVALID_FILE_ATTRIBUTES;
        SDL_free(w);
        return false;
    }
    DWORD got = final_path(path, h, wide, PATH_MAX_LOM);
    CloseHandle(h);
    if (!got || got >= PATH_MAX_LOM) return false;
    char *u = SDL_iconv_string("UTF-8", "UTF-16LE", (const char *)wide, (got + 1) * sizeof *wide);
    bool ok = u && SDL_strlcpy(out, u, n) < n;
    SDL_free(u);
    return ok;
}

int lom_path_is_link(const char *path)
{
    wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, SDL_strlen(path) + 1);
    DWORD a = w ? GetFileAttributesW(w) : 0;
    bool bad = !w || (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_REPARSE_POINT));
    SDL_free(w);
    return bad;
}

static bool same_place(const char *a, const char *b)
{
    BY_HANDLE_FILE_INFORMATION x, y;
    return identity(a, &x) && identity(b, &y) && x.dwVolumeSerialNumber == y.dwVolumeSerialNumber &&
           x.nFileIndexHigh == y.nFileIndexHigh && x.nFileIndexLow == y.nFileIndexLow;
}
#else
static bool real_path(const char *path, char *out, size_t n, bool *missing)
{
    char real[PATH_MAX];
    struct stat st;
    *missing = false;
    if (realpath(path, real)) return SDL_strlcpy(out, real, n) < n;
    *missing = errno == ENOENT && lstat(path, &st) != 0;
    return false;
}

int lom_path_is_link(const char *path)
{
    struct stat st;
    return lstat(path, &st) == 0 && S_ISLNK(st.st_mode);
}

static bool same_place(const char *a, const char *b)
{
    struct stat x, y;
    return !stat(a, &x) && !stat(b, &y) && x.st_dev == y.st_dev && x.st_ino == y.st_ino;
}
#endif

static size_t last_sep(const char *s)
{
    size_t l = SDL_strlen(s);
    while (l && !is_sep(s[l - 1])) l--;
    return l;
}

/* The real folder of the deepest part that exists, then the names that do not exist yet. */
static bool true_path(const char *path, char *out, size_t n)
{
    char work[PATH_MAX_LOM], tail[PATH_MAX_LOM] = "", more[PATH_MAX_LOM];
    if (SDL_strlcpy(work, path, sizeof work) >= sizeof work) return false;
    for (;;) {
        bool missing;
        trim_seps(work);
        if (real_path(work, out, n, &missing)) break;
        if (!missing) return false;
        size_t k = last_sep(work);
        if (!SDL_strcmp(work + k, "..") || !work[k]) return false;
        if (SDL_snprintf(more, sizeof more, "/%s%s", work + k, tail) >= (int)sizeof more) return false;
        SDL_strlcpy(tail, more, sizeof tail);
        if (!k) SDL_strlcpy(work, ".", sizeof work);
        else work[k > 1 ? k - 1 : k] = 0;
    }
    return SDL_strlcat(out, tail, n) < n;
}

static bool inside(const char *real, const char *root)
{
    char at[PATH_MAX_LOM];
    SDL_strlcpy(at, real, sizeof at);
    for (;;) {
        if (same_place(at, root)) return true;
        size_t k = last_sep(at);
        if (!k || !at[k]) return false;
        at[k > 1 ? k - 1 : k] = 0;
    }
}

int lom_path_inside(const char *path, const char *root)
{
    char at[PATH_MAX_LOM];
    return true_path(path, at, sizeof at) && inside(at, root);
}

static bool permitted(const char *path, bool write)
{
    if (!C.n) return true;
    char at[PATH_MAX_LOM];
    if (true_path(path, at, sizeof at))
        for (int i = 0; i < C.n; i++)
            if ((!write || C.write[i]) && inside(at, C.root[i])) return true;
    SDL_Log("files: refused to %s outside the game, save and mod folders: %s", write ? "write" : "read", path);
    return false;
}

void lom_files_confine_reset(void)
{
    while (C.n) SDL_free(C.root[--C.n]);
}

int lom_files_confine_add(const char *root, int writable)
{
    if (C.n == (int)SDL_arraysize(C.root)) return LOM_E_FAIL;
    C.root[C.n] = SDL_strdup(root);
    if (!C.root[C.n]) return LOM_E_FAIL;
    C.write[C.n++] = writable != 0;
    return LOM_OK;
}

int lom_files_confine_match(const char *match_dir, int online)
{
    static bool added;
    g_match = online != 0;
    if (!L.on) return online ? LOM_E_FAIL : LOM_OK;
    bool ok = true;
    if (online && !C.n) {
        char registry[PATH_MAX_LOM];
        const char *app = SDL_GetBasePath();
        SDL_snprintf(registry, sizeof registry, "%slom_registry.ini", app ? app : "");
        ok = lom_files_confine_add(L.user, 1) == LOM_OK && lom_files_confine_add(L.base, 0) == LOM_OK &&
             lom_files_confine_add(registry, 0) == LOM_OK;
        for (int i = 0; i < L.mods && ok; i++) ok = lom_files_confine_add(L.mod[i], 0) == LOM_OK;
    }
    if (ok && C.n && !added) added = lom_files_confine_add(match_dir, 1) == LOM_OK;
    return ok && (added || !C.n) ? LOM_OK : LOM_E_FAIL;
}

int lom_files_add_layer(const char *dir)
{
    if (!L.on || L.mods >= UNDER_MAX - 1) return LOM_E_FAIL;
    char *s = SDL_strdup(dir);
    if (!s) return LOM_E_FAIL;
#ifdef SDL_PLATFORM_WINDOWS
    for (char *c = s; *c; c++) if (*c == '\\') *c = '/';
#endif
    trim_seps(s);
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
    trim_seps(L.base);
    trim_seps(L.user);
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

static void fold_plain(const char *path, char *out, size_t n)
{
#ifdef SDL_PLATFORM_WINDOWS
    SDL_strlcpy(out, path, n);
#else
    fold_resolve(path, out, n);
#endif
}

static void layered_read(const char *path, char *out, size_t n)
{
    char rel[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (!in) {
        fold_plain(path, out, n);
        return;
    }
    if (in < 0) {
        resolve_in(L.base, path, out, n);
        return;
    }
    SDL_PathInfo pi;
    resolve_in(L.user, rel, out, n);
    if (stat_raw(out, &pi) || is_dead(rel)) return;
    if (under_stat(rel, base, sizeof base, &pi)) {
        SDL_strlcpy(out, base, n);
        return;
    }
    for (int i = 0; i <= L.mods; i++) {
        resolve_in(under_root(i), rel, base, sizeof base);
        if (parent_exists(base)) {
            SDL_strlcpy(out, base, n);
            return;
        }
    }
}

static int layered_write(const char *path, char *out, size_t n, int intent)
{
    char rel[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (in < 0) return LOM_E_ACCESS;
    if (!in) {
        fold_plain(path, out, n);
        return LOM_OK;
    }
    SDL_PathInfo pi, bi;
    resolve_in(L.user, rel, out, n);
    if (stat_raw(out, &pi)) return LOM_OK;
    bool dead = is_dead(rel);
    bool in_base = !dead && under_stat(rel, base, sizeof base, &bi);
    char par[PATH_MAX_LOM];
    SDL_strlcpy(par, rel, sizeof par);
    char *cut = SDL_strrchr(par, '/');
    if (cut) *cut = 0;
    else par[0] = 0;
    char at[PATH_MAX_LOM];
    resolve_in(L.user, par, at, sizeof at);
    bool have = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    if (!have && !(par[0] && is_dead(par)) && under_dir(par)) {
        if (!permitted(at, true)) return LOM_E_ACCESS;
        have = SDL_CreateDirectory(at);
    }
    if (!have) return LOM_OK;
    resolve_in(L.user, rel, out, n);
    if (intent != W_TRUNC && in_base && bi.type == SDL_PATHTYPE_FILE &&
        !(permitted(base, false) && permitted(out, true) && lom_copy_file(base, out))) return LOM_E_ACCESS;
    return LOM_OK;
}

static int layered_remove(const char *path)
{
    char rel[PATH_MAX_LOM], user[PATH_MAX_LOM], base[PATH_MAX_LOM];
    int in = layer_rel(path, rel, sizeof rel);
    if (in < 0) return LOM_E_ACCESS;
    if (!in) {
        SDL_PathInfo pi;
        if (!permitted(path, true)) return LOM_E_ACCESS;
        if (!stat_raw(path, &pi)) return LOM_E_NOENT;
        if (pi.type == SDL_PATHTYPE_DIRECTORY) return LOM_E_ACCESS;
        return SDL_RemovePath(path) ? LOM_OK : LOM_E_ACCESS;
    }
    SDL_PathInfo ui, bi;
    resolve_in(L.user, rel, user, sizeof user);
    if (!permitted(user, true)) return LOM_E_ACCESS;
    bool in_user = stat_raw(user, &ui);
    bool in_base = !is_dead(rel) && under_stat(rel, base, sizeof base, &bi);
    if (!in_user && !in_base) return missing_code(user);
    if ((in_user && ui.type == SDL_PATHTYPE_DIRECTORY) || (!in_user && bi.type == SDL_PATHTYPE_DIRECTORY)) return LOM_E_ACCESS;
    if (in_base && !dead_record(rel)) return LOM_E_ACCESS;
    if (in_user && !SDL_RemovePath(user)) return LOM_E_ACCESS;
    return LOM_OK;
}

static int translate(const char *in, char *out, size_t n)
{
    char wide[PATH_MAX_LOM];
    if (!lom_ansi_to_utf8(in, wide, sizeof wide)) return LOM_E_ARG;
    const char *s = wide;
#ifndef SDL_PLATFORM_WINDOWS
    if (((s[0] >= 'A' && s[0] <= 'Z') || (s[0] >= 'a' && s[0] <= 'z')) && s[1] == ':') s += 2;
#endif
    size_t i = 0;
    for (; *s && i + 1 < n; s++) out[i++] = *s == '\\' ? '/' : *s;
    out[i] = 0;
    return i ? LOM_OK : LOM_E_ARG;
}

static const char *(*g_on_openlom)(const char *);

void lom_files_on_openlom(const char *(*fn)(const char *name)) { g_on_openlom = fn; }

/* A name under openlom/ reaches the game's own code, which may answer with a file of its own to read. */
static const char *tell_openlom(const char *path)
{
    const char *name = NULL;
    for (const char *p = SDL_strstr(path, "openlom"); p; p = SDL_strstr(p + 1, "openlom"))
        if (p[7] == '/' || p[7] == '\\') name = p + 8;
    /* The other player's game state can carry script, so the Mods actions are dead while it is loaded. */
    if (name && g_match && !SDL_strncmp(name, "do-", 3)) return NULL;
    return name ? g_on_openlom(name) : NULL;
}

static int prepare(const char *in, char *out, size_t n)
{
    if (!in || !*in || n < 2) return LOM_E_ARG;
    const char *own = g_on_openlom ? tell_openlom(in) : NULL;
    if (own) return SDL_strlcpy(out, own, n) < n ? LOM_OK : LOM_E_ARG;
#ifdef SDL_PLATFORM_WINDOWS
    if (!L.on) return lom_ansi_to_utf8(in, out, n) ? LOM_OK : LOM_E_ARG;
#endif
    char tmp[PATH_MAX_LOM];
    int e = translate(in, tmp, sizeof tmp);
    if (e) return e;
    if (!L.on) fold_plain(tmp, out, n);
    else {
        layered_read(tmp, out, n);
        if (!permitted(out, false)) return LOM_E_ACCESS;
    }
    return LOM_OK;
}

int lom_files_layered(void) { return L.on; }

int lom_path_chdir(const char *path)
{
    if (!L.on) return LOM_E_FAIL;
    if (!path || !*path) return LOM_E_ARG;
    char tmp[PATH_MAX_LOM], rel[PATH_MAX_LOM], at[PATH_MAX_LOM];
    int e = translate(path, tmp, sizeof tmp);
    if (e) return e;
    if (layer_rel(tmp, rel, sizeof rel) != 1) return LOM_E_NOPATH;
    SDL_PathInfo pi;
    resolve_in(L.user, rel, at, sizeof at);
    bool found = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    for (int i = 0; i <= L.mods && !found && !is_dead(rel); i++) {
        resolve_in(under_root(i), rel, at, sizeof at);
        found = stat_raw(at, &pi) && pi.type == SDL_PATHTYPE_DIRECTORY;
    }
    if (!found) return LOM_E_NOPATH;
    if (!permitted(at, false)) return LOM_E_ACCESS;
    SDL_strlcpy(L.cwd, rel, sizeof L.cwd);
    return LOM_OK;
}

int lom_path_getcwd(char *out, size_t n)
{
    if (!L.on) return LOM_E_FAIL;
    int l = SDL_snprintf(out, n, "%s%s%s", CWD_TAG, L.cwd[0] ? "/" : "", L.cwd);
    return l >= 0 && (size_t)l < n ? LOM_OK : LOM_E_MORE;
}

static int prepare_write(const char *in, char *out, size_t n, int intent)
{
    int e = prepare(in, out, n);
    if (e || !L.on) return e;
    char tmp[PATH_MAX_LOM];
    e = translate(in, tmp, sizeof tmp);
    if (!e) e = layered_write(tmp, out, n, intent);
    if (!e && !permitted(out, true)) e = LOM_E_ACCESS;
    return e;
}

int lom_path_resolve_mode(const char *path, const char *mode, char *out, size_t out_size)
{
    if (mode[0] == 'r' && !SDL_strchr(mode, '+')) return prepare(path, out, out_size);
    return prepare_write(path, out, out_size, mode[0] == 'r' ? W_MODIFY : mode[0] == 'a' ? W_APPEND : W_TRUNC);
}

int lom_path_resolve(const char *path, char *out, size_t out_size)
{
    return prepare(path, out, out_size);
}

static void to_info(const SDL_PathInfo *pi, lom_fileinfo *o)
{
    o->size = pi->type == SDL_PATHTYPE_DIRECTORY ? 0 : (int64_t)pi->size;
    o->mtime_ns = (int64_t)pi->modify_time;
    o->ctime_ns = (int64_t)pi->create_time;
    o->atime_ns = (int64_t)pi->access_time;
    o->is_dir = pi->type == SDL_PATHTYPE_DIRECTORY;
}

int lom_file_stat(const char *path, lom_fileinfo *out)
{
    char rp[PATH_MAX_LOM];
    int e = prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NOENT;
    SDL_PathInfo pi;
    if (!stat_raw(rp, &pi)) return missing_code(rp);
    if (out) to_info(&pi, out);
    return LOM_OK;
}

int lom_file_mtime(const char *path, int64_t *unix_seconds)
{
    lom_fileinfo fi;
    int e = lom_file_stat(path, &fi);
    if (e) return e;
    *unix_seconds = fi.mtime_ns / 1000000000ll;
    return LOM_OK;
}

int lom_file_order(const char *a, const char *b, int *order)
{
    lom_fileinfo x, y;
    int e = lom_file_stat(a, &x);
    if (!e) e = lom_file_stat(b, &y);
    if (e) return e;
    *order = x.mtime_ns < y.mtime_ns ? -1 : x.mtime_ns > y.mtime_ns ? 1 : 0;
    return LOM_OK;
}

#ifdef SDL_PLATFORM_WINDOWS
/* Each failing path is logged once, with what Windows itself answers when asked to read it. */
void lom_log_open_failed(const char *what, const char *path, const char *resolved, int status)
{
    static uint32_t seen[512];
    static int n;
    static SDL_SpinLock lock;
    DWORD then = GetLastError();
    uint32_t h = 2166136261u;
    for (const char *p = path ? path : ""; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    for (const char *p = what; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u;
    SDL_LockSpinlock(&lock);
    bool fresh = n < (int)SDL_arraysize(seen);
    for (int i = 0; i < n && fresh; i++) fresh = seen[i] != h;
    if (fresh) seen[n++] = h;
    SDL_UnlockSpinlock(&lock);
    if (!fresh) return;
    wchar_t *w = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", resolved ? resolved : path ? path : "", SDL_strlen(resolved ? resolved : path ? path : "") + 1);
    HANDLE f = w ? CreateFileW(w, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL)
                 : INVALID_HANDLE_VALUE;
    DWORD now = f == INVALID_HANDLE_VALUE ? GetLastError() : 0;
    if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
    SDL_free(w);
    SDL_Log("open failed (%s): %s, Windows error %lu at the time, %lu on retry, status %d", what, path ? path : "(null)",
            (unsigned long)then, (unsigned long)now, status);
}
#endif

struct lom_file {
    SDL_IOStream *io;
    char path[PATH_MAX_LOM];
    unsigned access;
};

static lom_file *open_ex(const char *path, unsigned access, unsigned disposition, int *status)
{
    int dummy;
    if (!status) status = &dummy;
    char rp[PATH_MAX_LOM];
    int e = prepare(path, rp, sizeof rp);
    if (e) { *status = e; return NULL; }
    if (lom_name_invalid(path)) {
        *status = disposition == LOM_OPEN_EXISTING && !(access & LOM_OPEN_WRITE) ? LOM_E_NOENT : LOM_E_NAME;
        return NULL;
    }
    SDL_PathInfo pi;
    bool exists = stat_raw(rp, &pi);
    if (exists && pi.type == SDL_PATHTYPE_DIRECTORY) { *status = LOM_E_ACCESS; return NULL; }
    const char *mode;
    switch (disposition) {
    case LOM_CREATE_NEW:
        if (exists) { *status = LOM_E_EXIST; return NULL; }
        mode = "w+b";
        break;
    case LOM_CREATE_ALWAYS:
        mode = "w+b";
        break;
    case LOM_OPEN_EXISTING:
        if (!exists) { *status = missing_code(rp); return NULL; }
        mode = (access & LOM_OPEN_WRITE) ? "r+b" : "rb";
        break;
    case LOM_OPEN_ALWAYS:
        mode = exists ? "r+b" : "w+b";
        break;
    case LOM_TRUNCATE_EXISTING:
        if (!exists) { *status = missing_code(rp); return NULL; }
        if (!(access & LOM_OPEN_WRITE)) { *status = LOM_E_ARG; return NULL; }
        mode = "w+b";
        break;
    default:
        *status = LOM_E_ARG;
        return NULL;
    }
    if ((access & LOM_OPEN_DELETE_ON_CLOSE) && !permitted(rp, true)) { *status = LOM_E_ACCESS; return NULL; }
    if (mode[0] != 'r' || mode[1] == '+') {
        e = prepare_write(path, rp, sizeof rp, mode[0] == 'r' ? W_MODIFY : W_TRUNC);
        if (e) { *status = e; return NULL; }
    }
    if (!exists && !parent_exists(rp)) { *status = LOM_E_NOPATH; return NULL; }
    SDL_IOStream *io = SDL_IOFromFile(rp, mode);
    if (!io) { *status = exists ? LOM_E_ACCESS : missing_code(rp); return NULL; }
    lom_file *f = SDL_calloc(1, sizeof *f);
    if (!f) { SDL_CloseIO(io); *status = LOM_E_FAIL; return NULL; }
    f->io = io;
    f->access = access;
    SDL_strlcpy(f->path, rp, sizeof f->path);
    *status = (exists && (disposition == LOM_CREATE_ALWAYS || disposition == LOM_OPEN_ALWAYS)) ? LOM_S_EXISTED : LOM_OK;
    return f;
}

lom_file *lom_file_open_ex(const char *path, unsigned access, unsigned disposition, int *status)
{
    int dummy;
    if (!status) status = &dummy;
    lom_file *f = open_ex(path, access, disposition, status);
#ifdef SDL_PLATFORM_WINDOWS
    if (!f) {
        DWORD then = GetLastError();
        char rp[PATH_MAX_LOM];
        bool found = path && prepare(path, rp, sizeof rp) == LOM_OK;
        SetLastError(then);
        lom_log_open_failed("file", path, found ? rp : NULL, *status);
    }
#endif
    return f;
}

lom_file *lom_file_open(const char *path, const char *mode)
{
    unsigned acc = 0, disp;
    bool plus = SDL_strchr(mode, '+') != NULL;
    if (mode[0] == 'r') { acc = LOM_OPEN_READ | (plus ? LOM_OPEN_WRITE : 0); disp = LOM_OPEN_EXISTING; }
    else if (mode[0] == 'w') { acc = LOM_OPEN_WRITE | (plus ? LOM_OPEN_READ : 0); disp = LOM_CREATE_ALWAYS; }
    else if (mode[0] == 'a') { acc = LOM_OPEN_WRITE | (plus ? LOM_OPEN_READ : 0); disp = LOM_OPEN_ALWAYS; }
    else return NULL;
    lom_file *f = lom_file_open_ex(path, acc, disp, NULL);
    if (f && mode[0] == 'a') SDL_SeekIO(f->io, 0, SDL_IO_SEEK_END);
    return f;
}

int64_t lom_file_read(lom_file *f, void *buf, size_t n)
{
    if (!f) return LOM_E_ARG;
    if (!(f->access & LOM_OPEN_READ)) return LOM_E_ACCESS;
    if (!n) return 0;
    size_t r = SDL_ReadIO(f->io, buf, n);
    if (r < n && SDL_GetIOStatus(f->io) == SDL_IO_STATUS_ERROR) return r ? (int64_t)r : LOM_E_IO;
    return (int64_t)r;
}

int64_t lom_file_write(lom_file *f, const void *buf, size_t n)
{
    if (!f) return LOM_E_ARG;
    if (!(f->access & LOM_OPEN_WRITE)) return LOM_E_ACCESS;
    if (!n) return 0;
    size_t w = SDL_WriteIO(f->io, buf, n);
    if (w < n) return w ? (int64_t)w : LOM_E_IO;
    return (int64_t)w;
}

int64_t lom_file_seek(lom_file *f, int64_t off, int whence)
{
    if (!f) return LOM_E_ARG;
    SDL_IOWhence w = whence == LOM_SEEK_CUR ? SDL_IO_SEEK_CUR : whence == LOM_SEEK_END ? SDL_IO_SEEK_END : SDL_IO_SEEK_SET;
    if (whence < 0 || whence > 2) return LOM_E_ARG;
    if (whence == LOM_SEEK_SET && off < 0) return LOM_E_ARG;
    if (whence == LOM_SEEK_CUR && off < 0 && SDL_TellIO(f->io) + off < 0) return LOM_E_ARG;
    if (whence == LOM_SEEK_END && off < 0 && SDL_GetIOSize(f->io) + off < 0) return LOM_E_ARG;
    int64_t r = SDL_SeekIO(f->io, off, w);
    return r < 0 ? LOM_E_IO : r;
}

int64_t lom_file_size(lom_file *f)
{
    if (!f) return LOM_E_ARG;
    int64_t sz = SDL_GetIOSize(f->io);
    if (sz < 0) sz = LOM_E_IO;
    return lom_tape_i64(LOM_REC_FILESIZE, sz);
}

int lom_file_times(lom_file *f, int64_t *mt, int64_t *ct, int64_t *at)
{
    lom_fileinfo fi;
    int64_t m = 0, c = 0, a = 0;
    if (!f) return LOM_E_ARG;
    int e = lom_file_stat(f->path, &fi);
    if (e) m = e;
    else { m = fi.mtime_ns; c = fi.ctime_ns; a = fi.atime_ns; }
    m = lom_tape_i64(LOM_REC_FILETIME, m);
    c = lom_tape_i64(LOM_REC_FILETIME, c);
    a = lom_tape_i64(LOM_REC_FILETIME, a);
    if (m < 0) return (int)m;
    if (mt) *mt = m;
    if (ct) *ct = c;
    if (at) *at = a;
    return LOM_OK;
}

int lom_file_flush(lom_file *f)
{
    if (!f) return LOM_E_ARG;
    if (!(f->access & LOM_OPEN_WRITE)) return LOM_E_ACCESS;
    if (!SDL_FlushIO(f->io)) return LOM_E_IO;
    SDL_PropertiesID p = SDL_GetIOProperties(f->io);
#ifdef SDL_PLATFORM_WINDOWS
    HANDLE h = SDL_GetPointerProperty(p, SDL_PROP_IOSTREAM_WINDOWS_HANDLE_POINTER, NULL);
    if (h && !FlushFileBuffers(h)) return LOM_E_IO;
#else
    int fd = (int)SDL_GetNumberProperty(p, SDL_PROP_IOSTREAM_FILE_DESCRIPTOR_NUMBER, -1);
    if (fd >= 0) fsync(fd);
#endif
    return LOM_OK;
}

int lom_file_truncate(lom_file *f)
{
    if (!f) return LOM_E_ARG;
    if (!(f->access & LOM_OPEN_WRITE)) return LOM_E_ACCESS;
    int64_t pos = SDL_TellIO(f->io);
    if (pos < 0 || SDL_SeekIO(f->io, pos, SDL_IO_SEEK_SET) < 0 || !SDL_FlushIO(f->io)) return LOM_E_IO;
    SDL_PropertiesID p = SDL_GetIOProperties(f->io);
#ifdef SDL_PLATFORM_WINDOWS
    HANDLE h = SDL_GetPointerProperty(p, SDL_PROP_IOSTREAM_WINDOWS_HANDLE_POINTER, NULL);
    if (!h || !SetEndOfFile(h)) return LOM_E_IO;
#else
    int fd = (int)SDL_GetNumberProperty(p, SDL_PROP_IOSTREAM_FILE_DESCRIPTOR_NUMBER, -1);
    if (fd < 0 || ftruncate(fd, (off_t)pos) != 0) return LOM_E_IO;
#endif
    return LOM_OK;
}

void *lom_file_map_copy(lom_file *f, size_t *size)
{
    if (!f || !(f->access & LOM_OPEN_READ)) return NULL;
    int64_t pos = SDL_TellIO(f->io), sz = SDL_GetIOSize(f->io);
    if (pos < 0 || sz <= 0) return NULL;
    void *p = lom_alloc((size_t)sz, false);
    if (!p) return NULL;
    SDL_SeekIO(f->io, 0, SDL_IO_SEEK_SET);
    size_t got = SDL_ReadIO(f->io, p, (size_t)sz);
    SDL_SeekIO(f->io, pos, SDL_IO_SEEK_SET);
    if (got != (size_t)sz) { lom_free(p); return NULL; }
    *size = (size_t)sz;
    return p;
}

void lom_file_close(lom_file *f)
{
    if (!f) return;
    SDL_CloseIO(f->io);
    if (f->access & LOM_OPEN_DELETE_ON_CLOSE) SDL_RemovePath(f->path);
    SDL_free(f);
}

int lom_dir_create(const char *path)
{
    char rp[PATH_MAX_LOM];
    int e = prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NAME;
    size_t l = SDL_strlen(rp);
    while (l > 1 && is_sep(rp[l - 1])) rp[--l] = 0;
    SDL_PathInfo pi;
    if (stat_raw(rp, &pi)) return LOM_E_EXIST;
    if (!parent_exists(rp)) return LOM_E_NOPATH;
    if (L.on) {
        e = prepare_write(path, rp, sizeof rp, W_TRUNC);
        if (e) return e;
        l = SDL_strlen(rp);
        while (l > 1 && is_sep(rp[l - 1])) rp[--l] = 0;
    }
    return SDL_CreateDirectory(rp) ? LOM_OK : LOM_E_ACCESS;
}

/* Replaces `to` in one step, so the old file stays whole until the new one has its name. */
int lom_path_rename(const char *from, const char *to)
{
    char a[PATH_MAX_LOM], b[PATH_MAX_LOM];
    int e = prepare_write(from, a, sizeof a, W_MODIFY);
    if (!e) e = prepare_write(to, b, sizeof b, W_TRUNC);
    if (e) return e;
    return SDL_RenamePath(a, b) ? LOM_OK : LOM_E_ACCESS;
}

int lom_path_remove(const char *path)
{
    char rp[PATH_MAX_LOM];
    int e = prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NAME;
    if (L.on) {
        char tmp[PATH_MAX_LOM];
        e = translate(path, tmp, sizeof tmp);
        return e ? e : layered_remove(tmp);
    }
    SDL_PathInfo pi;
    if (!stat_raw(rp, &pi)) return missing_code(rp);
    if (pi.type == SDL_PATHTYPE_DIRECTORY) return LOM_E_ACCESS;
    return SDL_RemovePath(rp) ? LOM_OK : LOM_E_ACCESS;
}

struct lom_find {
    lom_dirent *e;
    int n, i;
};

struct enum_acc {
    char (*names)[260];
    int n, cap;
};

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

static bool wild_match(const char *p, const char *s)
{
    while (*p) {
        if (*p == '*') {
            while (*p == '*') p++;
            if (!*p) return true;
            for (; *s; s++)
                if (wild_match(p, s)) return true;
            return wild_match(p, s);
        }
        if (!*s) return false;
        char a = *p, b = *s;
        if (a >= 'a' && a <= 'z') a -= 32;
        if (b >= 'a' && b <= 'z') b -= 32;
        if (*p != '?' && a != b) return false;
        p++;
        s++;
    }
    return !*s;
}

/* The first folder found is the top one: its names are all kept, later folders only add what is not deleted or listed. */
static int merge_layers(const char *dir, struct enum_acc *acc, char (*dirs)[PATH_MAX_LOM], int **from)
{
    char rel[PATH_MAX_LOM];
    SDL_PathInfo pi;
    int count = 0;
    bool top = true;
    int in = L.on ? layer_rel(dir, rel, sizeof rel) : 0;
    if (in > 0) {
        for (int i = -1; i <= L.mods && !(i >= 0 && is_dead(rel)); i++) {
            resolve_in(i < 0 ? L.user : under_root(i), rel, dirs[count], PATH_MAX_LOM);
            if (stat_raw(dirs[count], &pi) && pi.type == SDL_PATHTYPE_DIRECTORY && permitted(dirs[count], false)) count++;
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

static void with_sep(const char *dir, char *out, size_t n)
{
    SDL_strlcpy(out, dir, n);
    size_t l = SDL_strlen(out);
    if (l && l + 1 < n && !is_sep(out[l - 1])) { out[l++] = LOM_NATIVE_SEP; out[l] = 0; }
}

static int dirent_cmp(const void *x, const void *y)
{
    const lom_dirent *a = x, *b = y;
    bool da = a->name[0] == '.' && (!a->name[1] || (a->name[1] == '.' && !a->name[2]));
    bool db = b->name[0] == '.' && (!b->name[1] || (b->name[1] == '.' && !b->name[2]));
    if (da != db) return da ? -1 : 1;
    int c = SDL_strcasecmp(a->name, b->name);
    return c ? c : SDL_strcmp(a->name, b->name);
}

lom_find *lom_find_open(const char *pattern, lom_dirent *first, int *err)
{
    int dummy;
    if (!err) err = &dummy;
    char rp[PATH_MAX_LOM], dir[PATH_MAX_LOM], pat[260];
    int e = prepare(pattern, rp, sizeof rp);
    if (e) { *err = e; return NULL; }
    size_t l = SDL_strlen(rp), k = l;
    while (k > 0 && !is_sep(rp[k - 1])) k--;
    if (l - k >= sizeof pat || (l - k) == 0) { *err = LOM_E_NOENT; return NULL; }
    SDL_strlcpy(pat, rp + k, sizeof pat);
    if (k == 0) SDL_strlcpy(dir, ".", sizeof dir);
    else {
        SDL_memcpy(dir, rp, k);
        dir[k] = 0;
        size_t dl = k;
        while (dl > 1 && is_sep(dir[dl - 1]) && !(dl == 3 && dir[1] == ':')) dir[--dl] = 0;
    }
    if (SDL_strstr(dir, "*") || SDL_strstr(dir, "?")) { *err = LOM_E_NOPATH; return NULL; }
    if (!SDL_strcmp(pat, "*.*")) SDL_strlcpy(pat, "*", sizeof pat);
    struct enum_acc acc = {0};
    char (*dirs)[PATH_MAX_LOM] = SDL_malloc((UNDER_MAX + 1) * sizeof *dirs);
    int *from = NULL;
    e = dirs ? merge_layers(dir, &acc, dirs, &from) : LOM_E_FAIL;
    if (e) { SDL_free(from); SDL_free(dirs); SDL_free(acc.names); *err = e; return NULL; }
    bool root = (!SDL_strcmp(dir, "/")) || (SDL_strlen(dir) <= 3 && dir[1] == ':');
    lom_find *f = SDL_calloc(1, sizeof *f);
    int total = acc.n + 2;
    f->e = SDL_calloc((size_t)total, sizeof *f->e);
    if (!f->e) { SDL_free(from); SDL_free(dirs); SDL_free(acc.names); SDL_free(f); *err = LOM_E_FAIL; return NULL; }
    char dsep[PATH_MAX_LOM];
    with_sep(dirs[0], dsep, sizeof dsep);
    for (int i = -2; i < acc.n; i++) {
        const char *nm = i == -2 ? "." : i == -1 ? ".." : acc.names[i];
        if (i < 0 && root) continue;
        if (lom_name_invalid(nm) || !wild_match(pat, nm)) continue;
        lom_dirent *d = &f->e[f->n];
        SDL_strlcpy(d->name, nm, sizeof d->name);
        char full[PATH_MAX_LOM];
        SDL_PathInfo pi;
        if (i == -2) SDL_strlcpy(full, dirs[0], sizeof full);
        else if (i >= 0) {
            with_sep(dirs[from[i]], full, sizeof full);
            SDL_strlcat(full, nm, sizeof full);
        }
        if (i == -1) SDL_snprintf(full, sizeof full, "%s%c..", dsep, LOM_NATIVE_SEP);
        if (!stat_raw(full, &pi)) { SDL_memset(&pi, 0, sizeof pi); pi.type = SDL_PATHTYPE_FILE; }
        to_info(&pi, &d->info);
        f->n++;
    }
    SDL_free(from);
    SDL_free(dirs);
    SDL_free(acc.names);
    if (!f->n) { SDL_free(f->e); SDL_free(f); *err = LOM_E_NOENT; return NULL; }
    SDL_qsort(f->e, (size_t)f->n, sizeof *f->e, dirent_cmp);
    if (first) *first = f->e[0];
    f->i = 1;
    *err = LOM_OK;
    return f;
}

int lom_find_next(lom_find *f, lom_dirent *out)
{
    if (!f || f->i >= f->n) return 0;
    *out = f->e[f->i++];
    return 1;
}

void lom_find_close(lom_find *f)
{
    if (!f) return;
    SDL_free(f->e);
    SDL_free(f);
}

int lom_temp_dir(char *out, size_t n)
{
    static const char *const vars[] = {"TMP", "TEMP", "TMPDIR"};
    const char *d = NULL;
    for (size_t i = 0; i < sizeof vars / sizeof *vars && !(d && *d); i++) d = SDL_getenv(vars[i]);
    if (!d || !*d) {
#ifdef SDL_PLATFORM_WINDOWS
        d = SDL_GetBasePath();
#else
        d = "/tmp";
#endif
    }
    if (!d || SDL_strlen(d) + 2 > n) return LOM_E_FAIL;
    SDL_strlcpy(out, d, n);
    size_t l = SDL_strlen(out);
    if (!is_sep(out[l - 1])) {
        out[l] = LOM_NATIVE_SEP;
        out[l + 1] = 0;
    }
    return LOM_OK;
}

int lom_temp_name(const char *dir, const char *prefix, uint32_t unique, char *out, size_t n)
{
    char rd[PATH_MAX_LOM];
    int e = prepare(dir, rd, sizeof rd);
    if (e) return e;
    SDL_PathInfo pi;
    if (!stat_raw(rd, &pi) || pi.type != SDL_PATHTYPE_DIRECTORY) return LOM_E_NOPATH;
    char pre[4] = {0};
    for (int i = 0; i < 3 && prefix && prefix[i]; i++) pre[i] = prefix[i];
    char base[PATH_MAX_LOM];
    SDL_strlcpy(base, dir, sizeof base);
    size_t l = SDL_strlen(base);
    if (l && !is_sep(base[l - 1])) {
        base[l++] = LOM_NATIVE_SEP;
        base[l] = 0;
    }
    if (unique) {
        SDL_snprintf(out, n, "%s%s%X.tmp", base, pre, unique & 0xffff);
        return (int)(unique & 0xffff);
    }
    for (int tries = 0; tries < 65536; tries++) {
        uint32_t v = lom_rand_observe(0x544d5000u + (uint32_t)tries, (uint32_t)SDL_rand_bits()) & 0xffff;
        if (!v) continue;
        SDL_snprintf(out, n, "%s%s%X.tmp", base, pre, v);
        int st;
        lom_file *f = lom_file_open_ex(out, LOM_OPEN_WRITE, LOM_CREATE_NEW, &st);
        if (f) {
            lom_file_close(f);
            return (int)v;
        }
        if (st != LOM_E_EXIST) return st;
    }
    return LOM_E_FAIL;
}

int lom_module_path(char *out, size_t n)
{
    const char *base = SDL_GetBasePath();
    const char *name = lom_core_exe_name();
    if (!base || !*name) return LOM_E_FAIL;
    if (L.on) {
        char at[PATH_MAX_LOM];
        resolve_in(L.base, "lomse.exe", at, sizeof at);
        return SDL_strlcpy(out, at, n) < n ? LOM_OK : LOM_E_MORE;
    }
    if (SDL_strlen(base) + SDL_strlen(name) + 1 > n) return LOM_E_MORE;
    SDL_strlcpy(out, base, n);
    SDL_strlcat(out, name, n);
    return LOM_OK;
}

int lom_volume_info(const char *root, lom_volume *v)
{
    if (root && *root) {
        bool drive_root = ((root[0] >= 'A' && root[0] <= 'Z') || (root[0] >= 'a' && root[0] <= 'z')) && root[1] == ':' && (!root[2] || (is_sep(root[2]) && !root[3]));
        if (!drive_root) {
            lom_fileinfo fi;
            if (lom_file_stat(root, &fi) != LOM_OK || !fi.is_dir) return LOM_E_NOPATH;
        }
    }
    v->drive_type = 3;
    v->sectors_per_cluster = 8;
    v->bytes_per_sector = 512;
    v->free_clusters = 0x7ffff;
    v->total_clusters = 0xfffff;
    return LOM_OK;
}

struct reg_val {
    char *name;
    uint32_t type, len;
    uint8_t *data;
};

struct reg_key {
    char *path;
    struct reg_val *v;
    int n, cap;
};

static struct {
    SDL_AtomicInt state;
    char store[PATH_MAX_LOM];
    struct reg_key *k;
    int n, cap;
} R;

struct lom_regkey {
    char path[512];
};

void lom_reg_set_store(const char *path)
{
    SDL_strlcpy(R.store, path ? path : "", sizeof R.store);
}

static const char *root_name(uint32_t root)
{
    switch (root) {
    case LOM_REG_ROOT_CLASSES: return "HKCR";
    case LOM_REG_ROOT_USER: return "HKCU";
    case LOM_REG_ROOT_MACHINE: return "HKLM";
    }
    return NULL;
}

static void canon(const char *in, char *out, size_t n)
{
    size_t o = 0;
    for (const char *p = in; *p && o + 1 < n; p++) {
        char c = *p == '/' ? '\\' : *p;
        if (c == '\\' && (o == 0 || out[o - 1] == '\\')) continue;
        out[o++] = c;
    }
    while (o && out[o - 1] == '\\') o--;
    out[o] = 0;
}

static bool root_prefix(char *s)
{
    static const struct { const char *a, *b; } m[] = {
        {"HKEY_LOCAL_MACHINE", "HKLM"}, {"HKEY_CURRENT_USER", "HKCU"}, {"HKEY_CLASSES_ROOT", "HKCR"},
        {"HKLM", "HKLM"}, {"HKCU", "HKCU"}, {"HKCR", "HKCR"}};
    for (size_t i = 0; i < sizeof m / sizeof *m; i++) {
        size_t l = SDL_strlen(m[i].a);
        if (SDL_strncasecmp(s, m[i].a, l) == 0 && (!s[l] || s[l] == '\\')) {
            char tmp[512];
            SDL_snprintf(tmp, sizeof tmp, "%s%s", m[i].b, s + l);
            SDL_strlcpy(s, tmp, 512);
            return true;
        }
    }
    return false;
}

static struct reg_key *key_add(const char *path)
{
    for (int i = 0; i < R.n; i++)
        if (!SDL_strcasecmp(R.k[i].path, path)) return &R.k[i];
    if (R.n == R.cap) {
        int nc = R.cap ? R.cap * 2 : 8;
        void *np = SDL_realloc(R.k, (size_t)nc * sizeof *R.k);
        if (!np) return NULL;
        R.k = np;
        R.cap = nc;
    }
    struct reg_key *k = &R.k[R.n++];
    SDL_memset(k, 0, sizeof *k);
    k->path = SDL_strdup(path);
    return k;
}

static void val_add(struct reg_key *k, const char *name, uint32_t type, const void *data, uint32_t len)
{
    if (k->n == k->cap) {
        int nc = k->cap ? k->cap * 2 : 4;
        void *np = SDL_realloc(k->v, (size_t)nc * sizeof *k->v);
        if (!np) return;
        k->v = np;
        k->cap = nc;
    }
    struct reg_val *v = &k->v[k->n++];
    v->name = SDL_strdup(name);
    v->type = type;
    v->len = len;
    v->data = SDL_malloc(len ? len : 1);
    if (len) SDL_memcpy(v->data, data, len);
}

static char *trim(char *s)
{
    while (*s == ' ' || *s == '\t') s++;
    size_t l = SDL_strlen(s);
    while (l && (s[l - 1] == ' ' || s[l - 1] == '\t' || s[l - 1] == '\r' || s[l - 1] == '\n')) s[--l] = 0;
    return s;
}

static int hexv(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static void parse_store(char *text)
{
    struct reg_key *cur = NULL;
    for (char *line = text, *next; line && *line; line = next) {
        next = SDL_strchr(line, '\n');
        if (next) *next++ = 0;
        char *s = trim(line);
        if (!*s || *s == ';' || *s == '#') continue;
        if (*s == '[') {
            char *e = SDL_strchr(s, ']');
            cur = NULL;
            if (!e) continue;
            *e = 0;
            char path[512];
            canon(s + 1, path, sizeof path);
            if (root_prefix(path)) cur = key_add(path);
            continue;
        }
        if (!cur) continue;
        char *eq = SDL_strchr(s, '=');
        if (!eq) continue;
        *eq = 0;
        char *name = trim(s), *val = trim(eq + 1);
        if (!SDL_strcmp(name, "@")) name = (char *)"";
        if (!SDL_strncmp(val, "dword:", 6)) {
            uint32_t d = (uint32_t)SDL_strtoul(val + 6, NULL, 16);
            val_add(cur, name, LOM_REG_DWORD, &d, 4);
        } else if (!SDL_strncmp(val, "sz:", 3) || !SDL_strncmp(val, "expand:", 7)) {
            bool ex = val[0] == 'e';
            const char *t = val + (ex ? 7 : 3);
            val_add(cur, name, ex ? LOM_REG_EXPAND_SZ : LOM_REG_SZ, t, (uint32_t)SDL_strlen(t) + 1);
        } else if (!SDL_strncmp(val, "bin:", 4)) {
            uint8_t buf[1024];
            uint32_t n = 0;
            for (const char *h = val + 4; hexv(h[0]) >= 0 && hexv(h[1]) >= 0 && n < sizeof buf; h += 2) buf[n++] = (uint8_t)(hexv(h[0]) * 16 + hexv(h[1]));
            val_add(cur, name, LOM_REG_BINARY, buf, n);
        }
    }
}

static void reg_load(void)
{
    if (SDL_GetAtomicInt(&R.state) == 2) return;
    if (SDL_CompareAndSwapAtomicInt(&R.state, 0, 1)) {
        char path[PATH_MAX_LOM];
        const char *env = SDL_getenv("LOM_REG_FILE");
        if (R.store[0]) SDL_strlcpy(path, R.store, sizeof path);
        else if (env && *env) SDL_strlcpy(path, env, sizeof path);
        else {
            const char *b = SDL_GetBasePath();
            SDL_snprintf(path, sizeof path, "%s%s", b ? b : "", "lom_registry.ini");
        }
        size_t sz = 0;
        char rp[PATH_MAX_LOM];
        char *buf = NULL;
        if (prepare(path, rp, sizeof rp) == LOM_OK) buf = SDL_LoadFile(rp, &sz);
        if (buf) {
            char *t = SDL_malloc(sz + 1);
            if (t) {
                SDL_memcpy(t, buf, sz);
                t[sz] = 0;
                parse_store(t);
                SDL_free(t);
            }
            SDL_free(buf);
        }
        SDL_SetAtomicInt(&R.state, 2);
    } else {
        while (SDL_GetAtomicInt(&R.state) != 2) SDL_Delay(0);
    }
}

lom_regkey *lom_reg_open(uint32_t root, const lom_regkey *parent, const char *sub)
{
    reg_load();
    char path[512], s[512];
    canon(sub ? sub : "", s, sizeof s);
    if (parent) SDL_strlcpy(path, parent->path, sizeof path);
    else {
        const char *rn = root_name(root);
        if (!rn) return NULL;
        SDL_strlcpy(path, rn, sizeof path);
    }
    if (*s) {
        SDL_strlcat(path, "\\", sizeof path);
        SDL_strlcat(path, s, sizeof path);
    }
    size_t pl = SDL_strlen(path);
    bool found = false;
    for (int i = 0; i < R.n && !found; i++) {
        const char *kp = R.k[i].path;
        found = !SDL_strcasecmp(kp, path) || (!SDL_strncasecmp(kp, path, pl) && kp[pl] == '\\');
    }
    if (!found) return NULL;
    lom_regkey *k = SDL_calloc(1, sizeof *k);
    if (!k) return NULL;
    SDL_strlcpy(k->path, path, sizeof k->path);
    return k;
}

int lom_reg_query(const lom_regkey *k, const char *name, uint32_t *type, void *data, uint32_t *cb)
{
    if (!k) return LOM_E_ARG;
    reg_load();
    for (int i = 0; i < R.n; i++) {
        if (SDL_strcasecmp(R.k[i].path, k->path)) continue;
        for (int j = 0; j < R.k[i].n; j++) {
            struct reg_val *v = &R.k[i].v[j];
            if (SDL_strcasecmp(v->name, name ? name : "")) continue;
            if (type) *type = v->type;
            if (!data) {
                if (cb) *cb = v->len;
                return LOM_OK;
            }
            if (!cb) return LOM_E_ARG;
            if (*cb < v->len) {
                *cb = v->len;
                return LOM_E_MORE;
            }
            SDL_memcpy(data, v->data, v->len);
            *cb = v->len;
            return LOM_OK;
        }
    }
    return LOM_E_NOENT;
}

void lom_reg_close(lom_regkey *k)
{
    SDL_free(k);
}

/* Windows looks in the program's folder and the current one before System32, so curl is named in full there. */
int lom_curl_path(char *out, size_t n)
{
#ifdef _WIN32
    char root[MAX_PATH];
    UINT len = GetSystemDirectoryA(root, sizeof root);
    if (!len || len >= sizeof root) return 0;
    return snprintf(out, n, "%s\\curl.exe", root) < (int)n;
#elif defined __APPLE__
    return snprintf(out, n, "/usr/bin/curl") < (int)n;
#else
    return snprintf(out, n, "curl") < (int)n;
#endif
}

uint64_t lom_free_space(const char *folder)
{
#ifdef _WIN32
    wchar_t wide[1024];
    ULARGE_INTEGER free_bytes;
    if (!MultiByteToWideChar(CP_UTF8, 0, folder, -1, wide, 1024) || !GetDiskFreeSpaceExW(wide, &free_bytes, NULL, NULL))
        return UINT64_MAX;
    return free_bytes.QuadPart;
#else
    struct statvfs s;
    if (statvfs(folder, &s)) return UINT64_MAX;
    return (uint64_t)s.f_bavail * (uint64_t)s.f_frsize;
#endif
}
