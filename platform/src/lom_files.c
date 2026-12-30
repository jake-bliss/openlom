#include "lom_files_internal.h"
#include "lom_platform.h"
#include "lom_internal.h"
#include "lom_system.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#else
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#endif

int lom_files_translate(const char *in, char *out, size_t n)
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
    if (name && lom_files_in_match() && !SDL_strncmp(name, "do-", 3)) return NULL;
    return name ? g_on_openlom(name) : NULL;
}

int lom_files_prepare(const char *in, char *out, size_t n)
{
    if (!in || !*in || n < 2) return LOM_E_ARG;
    const char *own = g_on_openlom ? tell_openlom(in) : NULL;
    if (own) return SDL_strlcpy(out, own, n) < n ? LOM_OK : LOM_E_ARG;
#ifdef SDL_PLATFORM_WINDOWS
    if (!lom_files_layered()) return lom_ansi_to_utf8(in, out, n) ? LOM_OK : LOM_E_ARG;
#endif
    char tmp[PATH_MAX_LOM];
    int e = lom_files_translate(in, tmp, sizeof tmp);
    if (e) return e;
    if (!lom_files_layered()) lom_files_fold_plain(tmp, out, n);
    else {
        lom_files_layered_read(tmp, out, n);
        if (!lom_files_permitted(out, false)) return LOM_E_ACCESS;
    }
    return LOM_OK;
}

static int prepare_write(const char *in, char *out, size_t n, int intent)
{
    int e = lom_files_prepare(in, out, n);
    if (e || !lom_files_layered()) return e;
    char tmp[PATH_MAX_LOM];
    e = lom_files_translate(in, tmp, sizeof tmp);
    if (!e) e = lom_files_layered_write(tmp, out, n, intent);
    if (!e && !lom_files_permitted(out, true)) e = LOM_E_ACCESS;
    return e;
}

int lom_path_resolve_mode(const char *path, const char *mode, char *out, size_t out_size)
{
    if (mode[0] == 'r' && !SDL_strchr(mode, '+')) return lom_files_prepare(path, out, out_size);
    return prepare_write(path, out, out_size, mode[0] == 'r' ? W_MODIFY : mode[0] == 'a' ? W_APPEND : W_TRUNC);
}

int lom_path_resolve(const char *path, char *out, size_t out_size)
{
    return lom_files_prepare(path, out, out_size);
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
    int e = lom_files_prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NOENT;
    SDL_PathInfo pi;
    if (!stat_raw(rp, &pi)) return lom_files_missing_code(rp);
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

#ifdef SDL_PLATFORM_WINDOWS
static lom_file *open_ex(const char *path, unsigned access, unsigned disposition, int *status)
#else
lom_file *lom_file_open_ex(const char *path, unsigned access, unsigned disposition, int *status)
#endif
{
    int dummy;
    if (!status) status = &dummy;
    char rp[PATH_MAX_LOM];
    int e = lom_files_prepare(path, rp, sizeof rp);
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
        if (!exists) { *status = lom_files_missing_code(rp); return NULL; }
        mode = (access & LOM_OPEN_WRITE) ? "r+b" : "rb";
        break;
    case LOM_OPEN_ALWAYS:
        mode = exists ? "r+b" : "w+b";
        break;
    case LOM_TRUNCATE_EXISTING:
        if (!exists) { *status = lom_files_missing_code(rp); return NULL; }
        if (!(access & LOM_OPEN_WRITE)) { *status = LOM_E_ARG; return NULL; }
        mode = "w+b";
        break;
    default:
        *status = LOM_E_ARG;
        return NULL;
    }
    if ((access & LOM_OPEN_DELETE_ON_CLOSE) && !lom_files_permitted(rp, true)) { *status = LOM_E_ACCESS; return NULL; }
    if (mode[0] != 'r' || mode[1] == '+') {
        e = prepare_write(path, rp, sizeof rp, mode[0] == 'r' ? W_MODIFY : W_TRUNC);
        if (e) { *status = e; return NULL; }
    }
    if (!exists && !lom_files_parent_exists(rp)) { *status = LOM_E_NOPATH; return NULL; }
    SDL_IOStream *io = SDL_IOFromFile(rp, mode);
    if (!io) { *status = exists ? LOM_E_ACCESS : lom_files_missing_code(rp); return NULL; }
    lom_file *f = SDL_calloc(1, sizeof *f);
    if (!f) { SDL_CloseIO(io); *status = LOM_E_FAIL; return NULL; }
    f->io = io;
    f->access = access;
    SDL_strlcpy(f->path, rp, sizeof f->path);
    *status = (exists && (disposition == LOM_CREATE_ALWAYS || disposition == LOM_OPEN_ALWAYS)) ? LOM_S_EXISTED : LOM_OK;
    return f;
}

#ifdef SDL_PLATFORM_WINDOWS
lom_file *lom_file_open_ex(const char *path, unsigned access, unsigned disposition, int *status)
{
    int dummy;
    if (!status) status = &dummy;
    lom_file *f = open_ex(path, access, disposition, status);
    if (!f) {
        DWORD then = GetLastError();
        char rp[PATH_MAX_LOM];
        bool found = path && lom_files_prepare(path, rp, sizeof rp) == LOM_OK;
        SetLastError(then);
        lom_log_open_failed("file", path, found ? rp : NULL, *status);
    }
    return f;
}
#endif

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
    int e = lom_files_prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NAME;
    size_t l = SDL_strlen(rp);
    while (l > 1 && is_sep(rp[l - 1])) rp[--l] = 0;
    SDL_PathInfo pi;
    if (stat_raw(rp, &pi)) return LOM_E_EXIST;
    if (!lom_files_parent_exists(rp)) return LOM_E_NOPATH;
    if (lom_files_layered()) {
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
    int e = lom_files_prepare(path, rp, sizeof rp);
    if (e) return e;
    if (lom_name_invalid(path)) return LOM_E_NAME;
    if (lom_files_layered()) {
        char tmp[PATH_MAX_LOM];
        e = lom_files_translate(path, tmp, sizeof tmp);
        return e ? e : lom_files_layered_remove(tmp);
    }
    SDL_PathInfo pi;
    if (!stat_raw(rp, &pi)) return lom_files_missing_code(rp);
    if (pi.type == SDL_PATHTYPE_DIRECTORY) return LOM_E_ACCESS;
    return SDL_RemovePath(rp) ? LOM_OK : LOM_E_ACCESS;
}

struct lom_find {
    lom_dirent *e;
    int n, i;
};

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
    int e = lom_files_prepare(pattern, rp, sizeof rp);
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
    e = dirs ? lom_files_merge_layers(dir, &acc, dirs, &from) : LOM_E_FAIL;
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
    int e = lom_files_prepare(dir, rd, sizeof rd);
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
    if (lom_files_layered()) {
        char at[PATH_MAX_LOM];
        lom_files_resolve_in(lom_files_base(), "lomse.exe", at, sizeof at);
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
