#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/types/c_d4bm.h"
extern D4Bm *g_584aa8;
extern D4Bm g_573288;
extern D4Bm g_573264[];
static D4Bm *d4_bm() { D4Bm *p = g_584aa8; if (p == 0) p = &g_573288; return p; }
#define D4BM d4_bm()
struct D4Hd { unsigned char b; char pad[0xb]; unsigned char *lut; };
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define D4OWHD(o) ((D4Hd *)((G6ImpEnt *)(o))->raw)
#else
#define D4OWHD(o) ((o)->hd)
#endif
struct D4Ow { char pad[8]; D4Hd *hd; };
struct D4Rc { unsigned short fl; unsigned short w; unsigned short h; char pad[6]; unsigned char *data; }; struct G6Fr { unsigned short b0 : 8; unsigned short n : 8; unsigned short w; unsigned short  h; unsigned short p6; union { void *ents; struct { short x, y; } in; }; void *sf; };
extern "C" void __cdecl f4f4160(void *, void *, int) __asm__("_g10_rle4160");
extern "C" void __cdecl f4f3d20(void *, int *, void *, int, int, int) __asm__("__Z13inflate_chunklPjPvjji");
extern "C" int __cdecl f4f49f0(void *, void *, int, void *) __asm__("_g10_nib49f0");
extern "C" int __cdecl f4f4a80(void *, void *, int, void *) __asm__("__Z4rle2PhS_jl");
extern "C" int __cdecl f4f4b60(void *, void *, int, void *) __asm__("__Z19gfx_rle_unpack_1bitPhS_jl");
int __cdecl imp_decode_frame(D4Ow *o, D4Rc *r, unsigned char *dst, unsigned char *lut, int flip)
{
    int rc = 0;
    if (r->fl & 4) return rc;
    int fl = (r->fl & 1) ^ flip;
    D4Hd *hd = D4OWHD(o);
    unsigned t = hd->b & 0x33;
    if (lut == 0) lut = hd->lut;
    switch (t) {
    case 1: {
        int n = ((G6Fr *)r)->h * ((G6Fr *)r)->w;
        if (fl == 0)
            f4f4160(((unsigned char *)((G6Fr *)r)->sf), dst, n);
        else
            f4f4160(((unsigned char *)((G6Fr *)r)->sf), dst, n);
        return 0;
    }
    case 2: {
        int n = ((G6Fr *)r)->w * ((G6Fr *)r)->h;
        f4f3d20(dst, &n, ((unsigned char *)((G6Fr *)r)->sf), n, ((G6Fr *)r)->w, ((G6Fr *)r)->w);
        return 0;
    }
    case 0x10: case 0x20: case 0x30: {
        g_584aa8 = &g_573264[(t >> 4)];
        unsigned char *src = ((unsigned char *)((G6Fr *)r)->sf);
        unsigned i = 0;
        int w = ((G6Fr *)r)->w;
        int y = ((G6Fr *)r)->h;
        do {
            int x = w;
            do {
                *dst++ = lut[(*src >> ((((unsigned char)i & (unsigned char)D4BM->s1) * (char)D4BM->s2) & 0x1f)) & D4BM->mask & 0xff];
                ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/4f46f0_imp_decode_frame.cpp:54: +=: step of unknown length" ) ; } } ) , src += ((i & D4BM->s1) == D4BM->s1)) ;
                i++;
            } while (--x != 0);
        } while (--y != 0);
        return 0;
    }
    case 0x11: case 0x21: case 0x31: {
        g_584aa8 = &g_573264[(t >> 4) & 3];
        int n = ((G6Fr *)r)->h * ((G6Fr *)r)->w;
        switch (D4BM->s2) {
        case 1: return f4f4b60(((unsigned char *)((G6Fr *)r)->sf), dst, n, lut);
        case 2: return f4f4a80(((unsigned char *)((G6Fr *)r)->sf), dst, n, lut);
        case 4: return f4f49f0(((unsigned char *)((G6Fr *)r)->sf), dst, n, lut);
        }
        return 0;
    }
    case 0x12: case 0x22: case 0x32:
        g_584aa8 = &g_573264[(t >> 4) & 3];
        return 0;
    default:
        return 1;
    }
}
