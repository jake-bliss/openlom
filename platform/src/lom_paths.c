#include "lom_wide.h"
#include "lom_platform.h"
#include "lom_files_internal.h"
#include "lom_system.h"
#include <SDL3/SDL.h>
#include <string.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#else
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

static bool g_force_fold;

void lom_path_force_fold(bool on) { g_force_fold = on; }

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

bool lom_files_parent_exists(const char *rp)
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

int lom_files_missing_code(const char *rp)
{
    return lom_files_parent_exists(rp) ? LOM_E_NOENT : LOM_E_NOPATH;
}

void lom_files_resolve_in(const char *root, const char *rel, char *out, size_t n)
{
    char full[PATH_MAX_LOM];
    SDL_snprintf(full, sizeof full, "%s%s%s", root, *rel ? "/" : "", rel);
#ifdef SDL_PLATFORM_WINDOWS
    SDL_strlcpy(out, full, n);
#else
    fold_resolve(full, out, n);
#endif
}

void lom_files_trim_seps(char *s)
{
    size_t l = SDL_strlen(s);
    while (l > 1 && is_sep(s[l - 1])) s[--l] = 0;
}

void lom_files_fold_plain(const char *path, char *out, size_t n)
{
#ifdef SDL_PLATFORM_WINDOWS
    SDL_strlcpy(out, path, n);
#else
    fold_resolve(path, out, n);
#endif
}

/* Once a root is added, only paths that really lie under a root are served: links are followed first. */
static struct {
    char *root[UNDER_MAX + 8];
    bool write[UNDER_MAX + 8];
    int n;
} C;

#ifdef SDL_PLATFORM_WINDOWS
static HANDLE open_path(const char *path)
{
    wchar_t *w = lom_wide(path);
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
    wchar_t *w = lom_wide(path);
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
        wchar_t *w = lom_wide(path);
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
    wchar_t *w = lom_wide(path);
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
        lom_files_trim_seps(work);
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

bool lom_files_permitted(const char *path, bool write)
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

int lom_files_confine_count(void)
{
    return C.n;
}
