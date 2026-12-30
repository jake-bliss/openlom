#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/g6cell.h"
#include "../../include/lom/lp64.h"
struct D1Tab {
    int p0;
    char *f4;
};
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
struct D1Hd;
#define D1INFO(h) ((unsigned char *)((G6ImpEnt *)(h))->raw)
#define D1STRIDE (int)sizeof(G6Fr)
#define D1PC(rec) ((int)(long)((G6Fr *)(rec))->sf)
#else
struct D1Hd {
    int p0, p4;
    unsigned char *f8;
};
#define D1INFO(h) ((h)->f8)
#define D1STRIDE 0x10
#define D1PC(rec) (*(int *)((rec) + 0xc))
#endif
struct D1Od {
    char p00[0x34];
    char lom_gap_0[8]; unsigned f34;
    D1Hd *f38;
    int p3c;
    char lom_gap_1[4]; int f40;
    D1Tab *f44;
    char p48[0x54 - 0x48];
    int f54;
    lom_iptr f58;
    lom_iptr f5c;
    lom_iptr f60;
    int f64;
    unsigned short imp_sprite_current_frame_index() __asm__("__ZN5G10Ob30imp_sprite_current_frame_indexEv");
    int f4f4d20(char *rec, lom_iptr a, int b, unsigned c, unsigned d, int e, int *f, unsigned g) __asm__("__ZN4E3Ln12place_4f4d20EP5E3RecPviijiP4E3Mgi");
    int f4f4cf0(char *rec, int a, unsigned b, unsigned c, int d, int *e) __asm__("__ZN5G10Rx10fwd_4f4cf0EP4G6FriiiiPi");
    int obj_draw(int p1, unsigned p2, int *p3);
};
void __cdecl f4f3e30(D1Hd *, char *, lom_iptr, lom_iptr, unsigned) __asm__("__Z14imp_blit_frameP5E3HdrP5E3EntPvPci");
int D1Od::obj_draw(int p1, unsigned p2, int *p3)
{
    LOM_CNT(0);
    if (f38 == 0) {
        LOM_CNT(1);
        return 0;
    }
    int r = 0;
    if (lom_cld(8, &(f40)) != 0) {
        D1Tab *t = f44;
        unsigned short idx = imp_sprite_current_frame_index();
        f34 |= 0x40;
        char *rec = t->f4 + idx * D1STRIDE;
        D1Hd *h = f38;
        unsigned m = *(h != 0 ? D1INFO(h) : 0) & 0x33;
        if (m == 0)
            LOM_CNT(3);
        if (m != 0) {
            LOM_CNT(4);
            int ch = 0;
            if (D1PC(rec) != f64) {
                f64 = D1PC(rec);
                ch = 1;
            }
            if ((*(h != 0 ? D1INFO(h) : 0) & 0x30) != 0) {
                if (f5c != f60) {
                    f60 = f5c;
                    ch = 1;
                }
            }
            if (ch != 0)
                f4f3e30(h, rec, f58, f5c, f34 & 1);
            LOM_CNT(22);
            return f4f4d20(rec, f58, p1, p2, f34, f54, p3, (m >> 1) & 1);
        }
        LOM_CNT(6);
        r = f4f4cf0(rec, p1, p2, f34, f54, p3);
    }
    if (lom_cld(8, &(f40)) == 0)
        LOM_CNT(2);
    return r;
}
