#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/g6cell.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
struct E3Ent;
struct E3Hdr;
#define E3FL(e) G6FR_FL(e)
#define E3PC(e) ((char *)(e)->sf)
#define E3INFO(h) ((unsigned char *)(h)->raw)
#else
struct E3Ent {
    unsigned short flags;
    unsigned short w;
    unsigned short h;
    char p06[6];
    char *pc;
};
struct E3Hdr {
    char p0[8];
    unsigned char *p8;
};
#define E3FL(e) ((e)->flags)
#define E3PC(e) ((e)->pc)
#define E3INFO(h) ((h)->p8)
#endif
extern char *g_584aa8;
extern char *g_584ac8;
extern "C" int __cdecl f4f41e0(char *, char *, int, int, int) __asm__("_g10_rle41e0");
extern "C" int __cdecl f4f4240(char *, char *, int, int, int) __asm__("_g10_rle4240");
extern "C" int __cdecl f4f42b0(char *, char *, int, int, int, char *) __asm__("__Z11unpack_bitsPhS_iijl");
extern "C" int __cdecl f4f43a0(char *, char *, int, int, int, char *) __asm__("__Z15unpack_bits_revPhliijl");
extern "C" void __cdecl f4f3d20(char *, int *, char *, int, int, int) __asm__("__Z13inflate_chunklPjPvjji");
extern "C" void __cdecl f4f4160(char *, char *, int) __asm__("_g10_rle4160");
extern "C" int __cdecl f4f4490(char *, void *, int, int, char *, int) __asm__("__Z28gfx_unpack_pixels_to_surfacePhPviiS_i");
typedef int(__stdcall *E3Lock)(void *, int, int *, int, int);
typedef int(__stdcall *E3Unlock)(void *, int);
#define E3VT(o, off) LOM_VTB(o, off)
#ifdef __LP64__
static inline char *lom_surf_ptr(const int *d) { char *p; __builtin_memcpy(&p, (const char *)d + 0x28, 8); return p; }
#define LOM_SURF(d) lom_surf_ptr(d)
#else
#define LOM_SURF(d) ((char *)(d)[9])
#endif

int __cdecl imp_blit_frame(E3Hdr *h_, E3Ent *e_, void *surf, char *pal, int flip)
{
#ifdef __LP64__
    G6ImpEnt *h = (G6ImpEnt *)h_;
    G6Fr *e = (G6Fr *)e_;
#else
    E3Hdr *h = h_;
    E3Ent *e = e_;
#endif
    int r = 0;
    LOM_CNT(5);
    if ((E3FL(e) & 4) == 0) {
    int fl = (E3FL(e) & 1) ^ flip;
    unsigned m = *E3INFO(h) & 0x33;
    if (pal == 0)
        pal = *(char **)(E3INFO(h) + LOM_SZ(0xc, 0x10));
    int d[27];
    int i;
    switch (m) {
    case 0x10:
    case 0x20:
    case 0x30: {
        g_584aa8 = &str_storm_h_path_newerstorm[(m >> 4) * 12 + 12];
        char *src = E3PC(e);
        int eh = e->h, ew = e->w;
        if (pal == 0)
            pal = &str_storm_h_path_newerstorm[0x40];
        for (i = 0; i < 27; i++)
            d[i] = 0;
        d[0] = 0x6c;
        ((E3Lock)E3VT(surf, 0x64))(surf, 0, d, 1, 0);
        if (fl == 0)
            r = f4f42b0(src, LOM_SURF(d), ew, eh, d[4], pal);
        else
            r = f4f43a0(src, LOM_SURF(d), ew, eh, d[4], pal);
        ((E3Unlock)E3VT(surf, 0x80))(surf, 0);
        return r;
    }
    case 1: {
        char *src = E3PC(e);
        int eh = e->h, ew = e->w;
        for (i = 0; i < 27; i++)
            d[i] = 0;
        d[0] = 0x6c;
        ((E3Lock)E3VT(surf, 0x64))(surf, 0, d, 1, 0);
        if (fl == 0)
            r = f4f41e0(src, LOM_SURF(d), ew, eh, d[4]);
        else
            r = f4f4240(src, LOM_SURF(d), ew, eh, d[4]);
        ((E3Unlock)E3VT(surf, 0x80))(surf, 0);
        return r;
    }
    case 2: {
        char *src = E3PC(e);
        int eh = e->h, ew = e->w;
        for (i = 0; i < 27; i++)
            d[i] = 0;
        d[0] = 0x6c;
        ((E3Lock)E3VT(surf, 0x64))(surf, 0, d, 1, 0);
        int tmp = eh * d[4];
        f4f3d20(LOM_SURF(d), &tmp, src, tmp, ew, d[4]);
        ((E3Unlock)E3VT(surf, 0x80))(surf, 0);
        return 1;
    }
    case 0x11:
    case 0x21:
    case 0x31: {
        char *buf = g_584ac8;
        char *tbl = &str_storm_h_path_newerstorm[((m >> 4) & 3) * 12 + 12];
        g_584aa8 = tbl;
        int eh = e->h, ew = e->w;
        char *src = E3PC(e);
        char *t = tbl;
        if (tbl == 0)
            t = &str_storm_h_path_newerstorm[0x30];
        int k = 8 / *(int *)(t + 8);
        f4f4160(src, buf, (unsigned)(eh * ew + k - 1) / (unsigned)k);
        return f4f4490(buf, surf, ew, eh, pal, fl);
    }
    case 0x12:
    case 0x22:
    case 0x32:
        g_584aa8 = &str_storm_h_path_newerstorm[((m >> 4) & 3) * 12 + 12];
        return 0;
    default:
        r = 1;
        break;
    }
    }
    return r;
}
