#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define LOM_ADDR __INTPTR_TYPE__
#else
#define LOM_ADDR int
#endif
#ifdef __LP64__
struct D1ZsLp {
    void *next_in;
    unsigned avail_in;
    unsigned long total_in;
    void *next_out;
    unsigned avail_out;
    unsigned long total_out;
    char *msg;
    void *state;
    void *zalloc, *zfree, *opaque;
    int data_type;
    unsigned long adler, reserved;
};
#define D1Zs D1ZsLp
#else
struct D1Zs {
    void *next_in;
    unsigned avail_in, total_in;
    void *next_out;
    unsigned avail_out, total_out;
    char *msg;
    void *state;
    void *zalloc, *zfree, *opaque;
    int data_type;
    unsigned adler, reserved;
};
#endif
extern char str_zlib_version[];
extern "C" int __cdecl f536cb0(D1Zs *, const char *, int);
extern "C" int __cdecl f536cd0(D1Zs *, int);
extern "C" int __cdecl f536b50(D1Zs *);
#ifdef __LP64__
extern "C" int lom_z_inflate_init(void *, const char *, int);
extern "C" int lom_z_inflate(void *, int);
extern "C" int lom_z_inflate_end(void *);
#define f536cb0(z, v, n) lom_z_inflate_init((z), (v), (int)sizeof(D1Zs))
#define f536cd0(z, f) lom_z_inflate((z), (f))
#define f536b50(z) lom_z_inflate_end(z)
#endif
int __cdecl inflate_chunk(LOM_ADDR out, unsigned *size, void *in, unsigned inlen, unsigned n, int pitch)
{
    D1Zs z;
    int r;
    z.next_in = in;
    z.avail_in = inlen;
    z.zalloc = 0;
    z.zfree = 0;
    if (n == 0) {
        z.next_out = (void *)out;
        z.avail_out = *size;
        r = f536cb0(&z, str_zlib_version, 0x38);
        if (r != 0)
            return r;
        r = f536cd0(&z, 4);
        if (r != 1) {
            f536b50(&z);
            return r;
        }
        *size = z.total_out;
    } else {
        z.next_out = (void *)out;
        z.avail_out = *size;
        r = f536cb0(&z, str_zlib_version, 0x38);
        if (r != 0)
            return r;
        unsigned t = 0;
        for (unsigned c = *size / n; c != 0; c--) {
            z.next_out = (void *)out;
            z.avail_out = n;
            f536cd0(&z, 4);
            out += pitch;
            t = z.total_out;
        }
        *size = t;
    }
    return f536b50(&z);
}
