#define _FORTIFY_SOURCE 0
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "lom_platform.h"
#include "lom_native.h"

static _Thread_local uint32_t g_holdrand = 1;

void srand(unsigned seed) { g_holdrand = seed; }
unsigned *lom_holdrand_ptr(void) { return &g_holdrand; }

int rand(void)
{
    g_holdrand = g_holdrand * 214013u + 2531011u;
    return (int)((g_holdrand >> 16) & 0x7fff);
}

size_t lom_crt_format(const char *f, char *out, size_t cap)
{
    size_t o = 0;
    while (*f && o + 4 < cap) {
        if (*f != '%') {
            out[o++] = *f++;
            continue;
        }
        out[o++] = *f++;
        if (*f == '%') {
            out[o++] = *f++;
            continue;
        }
        while (*f && strchr("-+ #0", *f) && o + 4 < cap) out[o++] = *f++;
        while (*f && (isdigit((unsigned char)*f) || *f == '*') && o + 4 < cap) out[o++] = *f++;
        if (*f == '.') {
            out[o++] = *f++;
            while (*f && (isdigit((unsigned char)*f) || *f == '*') && o + 4 < cap) out[o++] = *f++;
        }
        if (f[0] == 'I' && f[1] == '6' && f[2] == '4') {
            f += 3;
            out[o++] = 'l';
            out[o++] = 'l';
        } else if (f[0] == 'I' && f[1] == '3' && f[2] == '2') {
            f += 3;
        } else if (*f == 'l' && f[1] && strchr("diuoxX", f[1])) {
            f++;
        }
    }
    out[o] = 0;
    if (*f) {
        size_t n = strlen(f);
        if (o + n < cap) memcpy(out + o, f, n + 1);
    }
    return o;
}

static char *format_copy(const char *fmt, char *small, size_t cap)
{
    size_t n = strlen(fmt) + 1;
    if (n <= cap) {
        lom_crt_format(fmt, small, cap);
        return small;
    }
    char *big = malloc(n + 64);
    if (!big) return NULL;
    lom_crt_format(fmt, big, n + 64);
    return big;
}

struct sbuf {
    char *p;
    size_t n, cap;
};

static int sb_add(struct sbuf *b, const char *s, size_t n)
{
    if (b->n + n + 1 > b->cap) {
        size_t cap = (b->cap ? b->cap * 2 : 128) + n;
        char *t = realloc(b->p, cap);
        if (!t) return -1;
        b->p = t;
        b->cap = cap;
    }
    memcpy(b->p + b->n, s, n);
    b->n += n;
    b->p[b->n] = 0;
    return 0;
}

static size_t widen_exponents(const char *in, size_t n, char *out)
{
    size_t o = 0;
    for (size_t i = 0; i < n; i++) {
        out[o++] = in[i];
        if (i > 0 && isdigit((unsigned char)in[i - 1]) && (in[i] == 'e' || in[i] == 'E') && i + 3 < n && (in[i + 1] == '+' || in[i + 1] == '-') &&
            isdigit((unsigned char)in[i + 2]) && isdigit((unsigned char)in[i + 3]) && !(i + 4 < n && isdigit((unsigned char)in[i + 4]))) {
            out[o++] = in[i + 1];
            out[o++] = '0';
            i++;
        }
    }
    out[o] = 0;
    return o;
}

static const char *conv_end(const char *f)
{
    f++;
    while (*f && strchr("-+ #0123456789.*", *f)) f++;
    while (*f && strchr("hlLqjzt", *f)) f++;
    return *f ? f + 1 : f;
}

static void skip_args(const char *spec, size_t len, va_list *ap)
{
    int ll = 0, l = 0, big = 0;
    for (size_t i = 1; i + 1 < len; i++) {
        if (spec[i] == '*') (void)va_arg(*ap, int);
        else if (spec[i] == 'l') {
            if (l) ll = 1;
            l = 1;
        } else if (spec[i] == 'j' || spec[i] == 'z' || spec[i] == 't' || spec[i] == 'q') ll = 1;
        else if (spec[i] == 'L') big = 1;
    }
    switch (spec[len - 1]) {
    case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'c':
        if (ll || l) (void)va_arg(*ap, long long);
        else (void)va_arg(*ap, int);
        break;
    case 'e': case 'E': case 'f': case 'F': case 'g': case 'G': case 'a': case 'A':
        if (big) (void)va_arg(*ap, long double);
        else (void)va_arg(*ap, double);
        break;
    case '%':
        break;
    default:
        (void)va_arg(*ap, void *);
    }
}

static char *render(const char *fmt, va_list ap, int *len)
{
    char small[256];
    char *f = format_copy(fmt, small, sizeof small);
    if (!f) return NULL;
    struct sbuf out = {0};
    va_list cur;
    va_copy(cur, ap);
    int ok = sb_add(&out, "", 0) == 0;
    for (const char *p = f; ok && *p;) {
        if (*p != '%') {
            const char *q = strchr(p, '%');
            size_t n = q ? (size_t)(q - p) : strlen(p);
            ok = sb_add(&out, p, n) == 0;
            p += n;
            continue;
        }
        const char *e = conv_end(p);
        size_t sl = (size_t)(e - p);
        char spec[64];
        if (sl >= sizeof spec) {
            ok = sb_add(&out, p, sl) == 0;
            p = e;
            continue;
        }
        memcpy(spec, p, sl);
        spec[sl] = 0;
        char last = spec[sl - 1];
        int expo = last == 'e' || last == 'E' || last == 'g' || last == 'G';
        int width = 0, left = 0, zero = 0, star = 0;
        char bare[64];
        const char *use = spec;
        if (expo) {
            size_t i = 1, k = 0;
            bare[k++] = '%';
            for (; spec[i] && strchr("-+ #0", spec[i]); i++) {
                if (spec[i] == '-') left = 1;
                if (spec[i] == '0') zero = 1;
                bare[k++] = spec[i];
            }
            if (spec[i] == '*') {
                star = 1;
                i++;
            } else {
                for (; spec[i] >= '0' && spec[i] <= '9'; i++) width = width * 10 + (spec[i] - '0');
            }
            memcpy(bare + k, spec + i, sl - i + 1);
            use = bare;
        }
        va_list t;
        va_copy(t, cur);
        if (star) {
            width = va_arg(t, int);
            if (width < 0) {
                left = 1;
                width = -width;
            }
        }
        va_list t2;
        va_copy(t2, t);
        int n = vsnprintf(NULL, 0, use, t2);
        va_end(t2);
        char *piece = n < 0 ? NULL : malloc((size_t)n * 2 + 2);
        if (!piece) {
            va_end(t);
            ok = 0;
            break;
        }
        vsnprintf(piece, (size_t)n + 1, use, t);
        va_end(t);
        skip_args(spec, sl, &cur);
        if (expo) {
            char *wide = malloc((size_t)(n > width ? n : width) * 2 + 4);
            if (wide) {
                n = (int)widen_exponents(piece, (size_t)n, wide);
                free(piece);
                piece = wide;
                if (width > n) {
                    int pad = width - n;
                    if (left) {
                        memset(piece + n, ' ', (size_t)pad);
                    } else {
                        int sign = (piece[0] == '+' || piece[0] == '-' || piece[0] == ' ') && zero;
                        memmove(piece + sign + pad, piece + sign, (size_t)(n - sign));
                        memset(piece + sign, zero ? '0' : ' ', (size_t)pad);
                    }
                    n = width;
                }
            }
        }
        ok = sb_add(&out, piece, (size_t)n) == 0;
        free(piece);
        p = e;
    }
    va_end(cur);
    if (f != small) free(f);
    if (!ok) {
        free(out.p);
        return NULL;
    }
    *len = (int)out.n;
    return out.p;
}

int lom_crt_vsprintf(char *s, const char *fmt, va_list ap)
{
    int n;
    char *buf = render(fmt, ap, &n);
    if (!buf) return -1;
    memcpy(s, buf, (size_t)n + 1);
    free(buf);
    return n;
}

int sprintf(char *s, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int r = lom_crt_vsprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

int fprintf(FILE *fp, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n;
    char *buf = render(fmt, ap, &n);
    va_end(ap);
    if (!buf) return -1;
    int r = fwrite(buf, 1, (size_t)n, fp) == (size_t)n ? n : -1;
    free(buf);
    return r;
}

void _splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
    const char *last_slash = NULL, *dot = NULL, *p;
    size_t tmp;
    if (path[0] && path[1] == ':') {
        if (drive) {
            memcpy(drive, path, 2);
            drive[2] = 0;
        }
        path += 2;
    } else if (drive) {
        *drive = 0;
    }
    for (p = path; *p; p++) {
        if (*p == '/' || *p == '\\') last_slash = p + 1;
        else if (*p == '.') dot = p;
    }
    if (last_slash) {
        if (dir) {
            tmp = (size_t)(last_slash - path);
            if (tmp > 255) tmp = 255;
            memcpy(dir, path, tmp);
            dir[tmp] = 0;
        }
        path = last_slash;
    } else if (dir) {
        *dir = 0;
    }
    if (dot && dot >= path) {
        if (fname) {
            tmp = (size_t)(dot - path);
            if (tmp > 255) tmp = 255;
            memcpy(fname, path, tmp);
            fname[tmp] = 0;
        }
        if (ext) {
            tmp = (size_t)(p - dot);
            if (tmp > 255) tmp = 255;
            memcpy(ext, dot, tmp);
            ext[tmp] = 0;
        }
    } else {
        if (fname) {
            tmp = (size_t)(p - path);
            if (tmp > 255) tmp = 255;
            memcpy(fname, path, tmp);
            fname[tmp] = 0;
        }
        if (ext) *ext = 0;
    }
}

char *strupr(char *s)
{
    for (char *p = s; *p; p++) *p = (char)toupper((unsigned char)*p);
    return s;
}

int lom_crt_stricmp(const char *a, const char *b)
{
    int x, y;
    do {
        x = tolower((unsigned char)*a++);
        y = tolower((unsigned char)*b++);
    } while (x && x == y);
    return x - y;
}

int lom_crt_strnicmp(const char *a, const char *b, unsigned n)
{
    int x = 0, y = 0;
    if (!n) return 0;
    do {
        x = tolower((unsigned char)*a++);
        y = tolower((unsigned char)*b++);
    } while (--n && x && x == y);
    return x - y;
}

int lom_crt_memicmp(const void *a, const void *b, unsigned n)
{
    const unsigned char *p = a, *q = b;
    int x = 0, y = 0;
    if (!n) return 0;
    do {
        x = tolower(*p++);
        y = tolower(*q++);
    } while (--n && x == y);
    return x - y;
}

void lom_crt_fpmath(int x) { (void)x; }

void lom_crt_fptrap(void) {}

int lom_crt_init_stub(void) { return 0; }

int lom_crt_cxx_unhandled(void *ep)
{
    (void)ep;
    return 0;
}

void lom_crt_purecall(void)
{
    fputs("pure virtual function call\n", stderr);
    abort();
}

void lom_crt_terminate(void) { abort(); }

void (*lom_crt_on_exit)(int code);

void lom_crt_exit(int code)
{
    lom_core_shutdown();
    if (lom_crt_on_exit) lom_crt_on_exit(code);
    _exit(code);
}

static int resolve(const char *path, char *out, size_t n)
{
    return path && lom_path_resolve(path, out, n) == LOM_OK;
}

#ifdef _WIN32
void lom_log_open_failed(const char *what, const char *path, const char *resolved, int status);
#endif

FILE *lom_crt_fopen(const char *path, const char *mode)
{
    char rp[1024], m[16];
    size_t k = 0;
    if (!mode) return NULL;
    /* As the original's _openfile: the letter r, w or a, then flags up to the first it does not know, the rest ignored ("abw" is "ab"). */
    if (*mode == 'r' || *mode == 'w' || *mode == 'a') {
        int plus = 0, kind = 0;
        for (m[k++] = *mode++; *mode && strchr("+btcnSRTD", *mode); mode++) {
            if (*mode == '+' && plus++) break;
            if ((*mode == 'b' || *mode == 't') && kind++) break;
            if (*mode == '+' || *mode == 'b') m[k++] = *mode;
        }
    }
    m[k] = 0;
    if (!k) {
        errno = EINVAL;
        return NULL;
    }
    if (lom_name_invalid(path)) {
        errno = m[0] == 'r' && !strchr(m, '+') ? ENOENT : EINVAL;
        return NULL;
    }
    if (lom_files_layered() ? !path || lom_path_resolve_mode(path, m, rp, sizeof rp) != LOM_OK : !resolve(path, rp, sizeof rp)) {
#ifdef _WIN32
        lom_log_open_failed("game, path refused", path, NULL, 0);
#endif
        errno = ENOENT;
        return NULL;
    }
#ifdef _WIN32
    FILE *f = fopen(rp, m);
    if (!f) {
        int e = errno;
        lom_log_open_failed("game", rp, NULL, e);
        errno = e;
    }
    return f;
#else
    return fopen(rp, m);
#endif
}

static char save_path[1024], save_part[1028];

FILE *lom_save_open(const char *path, const char *mode)
{
    if (!path || strlen(path) >= sizeof save_path) {
        errno = ENAMETOOLONG;
        return NULL;
    }
    strcpy(save_path, path);
    strcat(strcpy(save_part, path), ".new");
    return lom_crt_fopen(save_part, mode);
}

void lom_save_drop(FILE *f)
{
    fclose(f);
    lom_path_remove(save_part);
}

int lom_save_close(FILE *f)
{
    int bad = fflush(f) | ferror(f);
    bad |= fclose(f);
    if (!bad && lom_path_rename(save_part, save_path) == LOM_OK) return 1;
    lom_path_remove(save_part);
    return 0;
}

void (*lom_fread_seen)(FILE *f);

size_t lom_crt_fread(void *p, int size, int n, FILE *f)
{
    lom_native_dd_flush(1);
    size_t got = fread(p, (unsigned)size, (unsigned)n, f);
    if (lom_fread_seen && got && size)
        lom_fread_seen(f);
    return got;
}

size_t lom_crt_fwrite(const void *p, int size, int n, FILE *f) { return fwrite(p, (unsigned)size, (unsigned)n, f); }

int lom_crt_fseek(FILE *f, int off, int whence) { return fseek(f, (long)off, whence); }

int lom_crt_ftell(FILE *f) { return (int)ftell(f); }

char *lom_crt_strncpy(char *d, const char *s, unsigned n) { return strncpy(d, s, n); }

int lom_crt_memcmp(const void *a, const void *b, unsigned n) { return memcmp(a, b, n); }
void *lom_crt_memcpy(void *d, const void *s, unsigned n) { return memcpy(d, s, n); }
void *lom_crt_memmove(void *d, const void *s, unsigned n) { return memmove(d, s, n); }
void *lom_crt_memset(void *d, int c, unsigned n) { return memset(d, c, n); }
int lom_crt_strncmp(const char *a, const char *b, int n) { return strncmp(a, b, (unsigned)n); }

void *lom_crt_malloc(int n) { return malloc((unsigned)n); }

void *lom_crt_calloc(unsigned n, unsigned size) { return calloc(n, size); }

static void sort_exchange(char *a, char *b, size_t size)
{
    if (a == b)
        return;
    while (size--) {
        char t = *a;
        *a++ = *b;
        *b++ = t;
    }
}

/* The order of elements that compare equal reaches the game (draw order, saves), so this must make the same
   comparisons and exchanges as lomse.exe's 53a320. A libc qsort orders them differently on each platform. */
void lom_crt_qsort(void *base, int n, int size, int (*cmp)(const void *, const void *))
{
    enum { SMALL = 8, DEPTH = 32 };
    struct { char *first, *last; } later[DEPTH];
    int waiting = 0;
    size_t count = (unsigned)n, w = (unsigned)size;
    char *first = base, *last;

    if (count < 2 || w == 0)
        return;
    last = first + (count - 1) * w;
    for (;;) {
        count = (size_t)(last - first) / w + 1;
        if (count > SMALL) {
            char *up = first, *down = last + w;
            sort_exchange(first + count / 2 * w, first, w);
            for (;;) {
                do
                    up += w;
                while (up <= last && cmp(up, first) <= 0);
                do
                    down -= w;
                while (down > first && cmp(down, first) >= 0);
                if (down < up)
                    break;
                sort_exchange(up, down, w);
            }
            sort_exchange(first, down, w);

            /* [first, down) and [up, last] are left. The longer one waits; on equal lengths the lower one waits. */
            int low = first + w < down, high = up < last;
            if (down - first >= last + w - up) {
                if (low) {
                    later[waiting].first = first;
                    later[waiting++].last = down - w;
                }
                if (high) {
                    first = up;
                    continue;
                }
            } else {
                if (high) {
                    later[waiting].first = up;
                    later[waiting++].last = last;
                }
                if (low) {
                    last = down - w;
                    continue;
                }
            }
        } else {
            for (; last > first; last -= w) {
                char *max = first;
                for (char *p = first + w; p <= last; p += w)
                    if (cmp(p, max) > 0)
                        max = p;
                sort_exchange(max, last, w);
            }
        }
        if (waiting == 0)
            return;
        waiting--;
        first = later[waiting].first;
        last = later[waiting].last;
    }
}

int lom_crt_remove(const char *path)
{
    char rp[1024];
    if (lom_name_invalid(path) || !resolve(path, rp, sizeof rp)) {
        errno = ENOENT;
        return -1;
    }
    if (!lom_files_layered()) return remove(rp);
    int e = lom_path_remove(path);
    if (e != LOM_OK) errno = e == LOM_E_ACCESS ? EACCES : ENOENT;
    return e == LOM_OK ? 0 : -1;
}

int lom_crt_chdir(const char *path)
{
    char rp[1024];
    if (lom_files_layered()) {
        if (lom_path_chdir(path) == LOM_OK) return 0;
        errno = ENOENT;
        return -1;
    }
    if (!resolve(path, rp, sizeof rp)) {
        errno = ENOENT;
        return -1;
    }
    return chdir(rp);
}

char *lom_crt_getcwd(char *buf, int n)
{
    if (!lom_files_layered()) return getcwd(buf, (unsigned)n);
    return buf && n > 0 && lom_path_getcwd(buf, (size_t)n) == LOM_OK ? buf : NULL;
}

int lom_crt_time(int *t)
{
    int v = (int)time(NULL);
    if (t) *t = v;
    return v;
}

double lom_crt_difftime(int t1, int t0) { return (double)(t1 - t0); }

int lom_crt_filelength(int fd)
{
    struct stat st;
    if (fstat(fd, &st) != 0) return -1;
    return (int)st.st_size;
}

int lom_crt_fileno(FILE *f) { return fileno(f); }

struct thread_start {
    void (*fn)(void *);
    void *arg;
};

static void *thread_main(void *p)
{
    struct thread_start s = *(struct thread_start *)p;
    free(p);
    s.fn(s.arg);
    return NULL;
}

intptr_t lom_crt_beginthread(void (*fn)(void *), unsigned stack, void *arg)
{
    static volatile int next = 1;
    (void)stack;
    struct thread_start *s = malloc(sizeof *s);
    pthread_t t;
    pthread_attr_t at;
    if (!s) return -1;
    s->fn = fn;
    s->arg = arg;
    pthread_attr_init(&at);
    pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
    int rc = pthread_create(&t, &at, thread_main, s);
    pthread_attr_destroy(&at);
    if (rc) {
        free(s);
        return -1;
    }
    return __sync_fetch_and_add(&next, 1);
}

static lom_find **g_find;
static int g_find_cap;
static pthread_mutex_t g_find_lock = PTHREAD_MUTEX_INITIALIZER;

static void fill_find(lom_crt_finddata *d, const lom_dirent *e)
{
    memset(d, 0, sizeof *d);
    d->attrib = e->info.is_dir ? LOM_ATTR_DIR : LOM_ATTR_ARCHIVE;
    d->time_create = (int)(e->info.ctime_ns / 1000000000);
    d->time_access = (int)(e->info.atime_ns / 1000000000);
    d->time_write = (int)(e->info.mtime_ns / 1000000000);
    d->size = (unsigned)e->info.size;
    char ansi[sizeof d->name];
    strncpy(d->name, lom_utf8_to_ansi(e->name, ansi, sizeof ansi) ? ansi : e->name, sizeof d->name - 1);
}

int lom_crt_findfirst(const char *pattern, lom_crt_finddata *d)
{
    lom_dirent first;
    int err = 0;
    lom_find *f = lom_find_open(pattern, &first, &err);
    if (!f) {
        errno = ENOENT;
        return -1;
    }
    pthread_mutex_lock(&g_find_lock);
    int slot = -1;
    for (int i = 0; i < g_find_cap; i++) {
        if (!g_find[i]) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        int cap = g_find_cap ? g_find_cap * 2 : 16;
        lom_find **t = realloc(g_find, (size_t)cap * sizeof *t);
        if (!t) {
            pthread_mutex_unlock(&g_find_lock);
            lom_find_close(f);
            errno = ENOMEM;
            return -1;
        }
        memset(t + g_find_cap, 0, (size_t)(cap - g_find_cap) * sizeof *t);
        slot = g_find_cap;
        g_find = t;
        g_find_cap = cap;
    }
    g_find[slot] = f;
    pthread_mutex_unlock(&g_find_lock);
    fill_find(d, &first);
    return slot + 1;
}

int lom_crt_findnext(int h, lom_crt_finddata *d)
{
    lom_dirent e;
    pthread_mutex_lock(&g_find_lock);
    lom_find *f = h >= 1 && h <= g_find_cap ? g_find[h - 1] : NULL;
    pthread_mutex_unlock(&g_find_lock);
    if (!f) {
        errno = EINVAL;
        return -1;
    }
    if (!lom_find_next(f, &e)) {
        lom_find_close(f);
        pthread_mutex_lock(&g_find_lock);
        g_find[h - 1] = NULL;
        pthread_mutex_unlock(&g_find_lock);
        errno = ENOENT;
        return -1;
    }
    fill_find(d, &e);
    return 0;
}

#ifndef __APPLE__
unsigned long lom_vec_elsize(const void *a);
#endif

void lom_crt_ehvec_dtor(void *p, unsigned size, int count, void (*dtor)(void *))
{
    char *b = p;
    while (count-- > 0) dtor(b + (size_t)count * size);
}

void lom_crt_ehvec_ctor(void *p, unsigned size, int count, void (*ctor)(void *), void (*dtor)(void *))
{
    char *b = p;
    (void)dtor;
    for (int i = 0; i < count; i++) ctor(b + (size_t)i * size);
}

void *lom_vec_at(void *a, long i)
{
#ifdef __APPLE__
    return (char *)a + i * (long)*(unsigned long *)((char *)a - 16);
#else
    return (char *)a + i * (long)lom_vec_elsize(a);
#endif
}
