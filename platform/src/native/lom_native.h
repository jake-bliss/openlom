#ifndef LOM_NATIVE_H
#define LOM_NATIVE_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned attrib;
    int time_create;
    int time_access;
    int time_write;
    unsigned size;
    char name[260];
} lom_crt_finddata;

size_t lom_crt_format(const char *fmt, char *out, size_t cap);
int lom_crt_vsprintf(char *s, const char *fmt, va_list ap);
void lom_crt_fpmath(int x);
void lom_crt_fptrap(void);
int lom_crt_init_stub(void);
int lom_crt_cxx_unhandled(void *ep);
void lom_crt_purecall(void);
void lom_crt_terminate(void);
void lom_crt_exit(int code);
extern void (*lom_crt_on_exit)(int code);
FILE *lom_crt_fopen(const char *path, const char *mode);
FILE *lom_save_open(const char *path, const char *mode);
int lom_save_close(FILE *f);
void lom_save_drop(FILE *f);
size_t lom_crt_fread(void *p, int size, int n, FILE *f);
size_t lom_crt_fwrite(const void *p, int size, int n, FILE *f);
int lom_crt_fseek(FILE *f, int off, int whence);
int lom_crt_ftell(FILE *f);
char *lom_crt_strncpy(char *d, const char *s, unsigned n);
int lom_crt_memcmp(const void *a, const void *b, unsigned n);
void *lom_crt_memcpy(void *d, const void *s, unsigned n);
void *lom_crt_memmove(void *d, const void *s, unsigned n);
void *lom_crt_memset(void *d, int c, unsigned n);
int lom_crt_strncmp(const char *a, const char *b, int n);
int lom_crt_stricmp(const char *a, const char *b);
void *lom_vec_at(void *a, long i);
int lom_crt_strnicmp(const char *a, const char *b, unsigned n);
int lom_crt_memicmp(const void *a, const void *b, unsigned n);
void *lom_crt_malloc(int n);
void *lom_crt_calloc(unsigned n, unsigned size);
void lom_crt_qsort(void *base, int n, int size, int (*cmp)(const void *, const void *));
int lom_crt_remove(const char *path);
int lom_crt_chdir(const char *path);
char *lom_crt_getcwd(char *buf, int n);
int lom_crt_time(int *t);
double lom_crt_difftime(int t1, int t0);
int lom_crt_filelength(int fd);
int lom_crt_fileno(FILE *f);
intptr_t lom_crt_beginthread(void (*fn)(void *), unsigned stack, void *arg);
int lom_crt_findfirst(const char *pattern, lom_crt_finddata *d);
int lom_crt_findnext(int h, lom_crt_finddata *d);
void lom_crt_ehvec_dtor(void *p, unsigned size, int count, void (*dtor)(void *));
void lom_crt_ehvec_ctor(void *p, unsigned size, int count, void (*ctor)(void *), void (*dtor)(void *));

void _splitpath(const char *path, char *drive, char *dir, char *fname, char *ext);
char *strupr(char *s);

void *lom_storm_SMemAlloc(unsigned bytes, const char *file, int line, unsigned flags);
int lom_storm_SMemFree(void *p, const char *file, int line, unsigned flags);
int lom_storm_SErrSuppressErrors(int on);

void lom_w32_iat_init(void);
unsigned lom_w32_stub_calls(const char *name);

typedef void (*lom_native_init_fn)(void *);
extern const lom_native_init_fn lom_native_xcu[];
extern const unsigned lom_native_xcu_count;
void lom_native_run_xcu(void);
void lom_boot_mark(const char *name);
void lom_boot_frame(void);
#ifdef _WIN32
extern void (*lom_frame_shown)(void);
#endif
void lom_boot_keys(void);

int lom_native_SNet102(void);
int lom_native_SNet105(uintptr_t a0, uintptr_t a1);
int lom_native_SNet109(uintptr_t a0, uintptr_t a1, uintptr_t a2);
int lom_native_SNet123(uintptr_t a0, uintptr_t a1);

void lom_native_dd_tick(void);
void lom_native_dd_pace(void);
int lom_native_scroll_due(void);
void lom_native_dd_flush(int force);
void lom_native_dd_closing(void);
void lom_native_dd_screen_fill(int left, int top, int right, int bottom, uint16_t rgb565);
void lom_native_dd_screen_written(void);
int32_t lom_native_DirectDrawCreate(void *guid, void **out, void *outer);
int32_t lom_native_DirectSoundCreate(const void *guid, void **out, void *outer);
int32_t lom_native_DirectPlayCreate(void *guid, void **out, void *unk);
int32_t lom_native_DirectPlayEnumerateA(void *cb, void *ctx);
int32_t lom_native_DirectPlayLobbyCreateA(void *guid, void **out, void *unk, void *data, unsigned size);

#ifdef __cplusplus
}
#endif

#endif
