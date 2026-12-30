#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/lp64.h"
extern int g_583658;
struct D4Pt {
    int w[4];
    D4Pt() __asm__("__ZN5G4CV4C1Ev");
    ~D4Pt() __asm__("__lom_thisret___Z11pool_sub_10v");
};
struct D4Rn {
    int *a; int  *b;
    D4Pt e[4];
    int f48;
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    D4Rn(int *x, int *y, D4Pt *p, D4Pt *q, D4Pt *r, D4Pt *s)
    {
    g_583658 = g_583658 + 0x4c;
    b = y;
    a = x;
    e[0] = *p;
    e[1] = *q;
    e[2] = *r;
    e[3] = *s;
    f48 = 1;
    }
};
struct D4It { int f0; D4Rn *f4; };
struct D4Ia {
    int cnt;
    char *p;
    int graphic_find_free_slot() __asm__("__ZN8G6ImpArr22graphic_find_free_slotEv");
    D4It *graphic_slot_at(int i) __asm__("__ZN8G6ImpArr15graphic_slot_atEi");
    int *graphic_get_doodad(int i) __asm__("__ZN8G6ImpArr18graphic_get_doodadEi");
    lom_iptr graphic_get_page(int i) __asm__("__ZN8G6ImpArr16graphic_get_pageEi");
    D4Pt *graphic_get_xywh(int i) __asm__("__ZN8G6ImpArr16graphic_get_xywhEi");
    int graphic_new_button_frame_autofree(int a, int b, int c, int d, int e, int f, int g, int h);
};
int D4Ia::graphic_new_button_frame_autofree(int a, int b, int c, int d, int e, int f, int g, int h)
{
    int r = -1;
    int idx = graphic_find_free_slot();
    D4It *it = graphic_slot_at(idx);
    if (it != 0) {
        int *pc = graphic_get_doodad(c);
        if (pc != 0) {
            int *pd = graphic_get_doodad(d);
            if (pd != 0 && graphic_get_page(a) == lom_cld(8, &(*pc)) && graphic_get_page(b) == lom_cld(8, &(*pd))) {
                D4Pt *p5 = graphic_get_xywh(e);
                if (p5 != 0) {
                    D4Pt *p6 = graphic_get_xywh(f);
                    if (p6 != 0) {
                        D4Pt *p7 = graphic_get_xywh(g);
                        if (p7 != 0) {
                            D4Pt *p8 = graphic_get_xywh(h);
                            if (p8 != 0) {
                                D4Rn *n = new D4Rn(pc, pd, p5, p6, p7, p8);
                                it->f4 = n;
                                if (n != 0) {
                                    lom_cst(8, &(it->f0),  (2));
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( a * 8 ) - 0 ) / 8 * 16 + 0 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( a * 8 + 4 ) - 4 ) / 8 * 16 + 8 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( b * 8 ) - 0 ) / 8 * 16 + 0 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( b * 8 + 4 ) - 4 ) / 8 * 16 + 8 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( c * 8 ) - 0 ) / 8 * 16 + 0 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( c * 8 + 4 ) - 4 ) / 8 * 16 + 8 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( d * 8 ) - 0 ) / 8 * 16 + 0 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    lom_cst ( 8 , & ( *LOM_I2P(int *, ( ( lom_ix ( d * 8 + 4 ) - 4 ) / 8 * 16 + 8 ) + LOM_P2I(p)) ) , ( 0) ) ;
                                    r = idx;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}
