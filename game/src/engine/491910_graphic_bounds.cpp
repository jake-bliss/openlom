#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define G6_PAIR G6Pl2k
#define G6_SPR G6Pl4 *
#define G6_SPR_OF(q) ((q)->a)
#define G6_PAIR_OF(p) LOM_I2P(G6Pl2k *, ((G6Pl3 *)(p))->a)
#define G6_REF_T G6Pl8
#define G6_REF_SPR(q) LOM_I2P(int *, (q)->a)
#define G6_REF_IV(q) ((q)->a)
#define G6_REF_W(v) (((G6Pl4 *)v)->d)
#define G6_W7(p) (*(int *)((G6Pl7 *)(p))->b)
#define G6_H7(p) (*(int *)(((G6Pl7 *)(p))->b + 4))
#else
#define G6_PAIR int
#define G6_SPR int
#define G6_SPR_OF(q) (*q)
#define G6_PAIR_OF(p) (*(int **)p)
#define G6_REF_T int *
#define G6_REF_SPR(q) (*q)
#define G6_REF_IV(q) (*(int *)q)
#define G6_REF_W(v) (v[3])
#define G6_W7(p) (*(int *)p)
#define G6_H7(p) (((int *)p)[1])
#endif
int G6Imp::graphic_bounds(G5Rect *r, int x, int y)
{
    int *pr = (int *)r;
    int vy = 0;
    G6_PAIR *q;
    int vx;
    G6_SPR t;
    int loc[4];
    pr[0] = x;
    pr[1] = y;
    vx = 0;
    switch (kind) {
    case 1:
        vx = lom_cld(8, &(((G6Pl *)p)->w));
        vy = lom_cld(8, &(((G6Pl *)p)->h));
        break;
    case 4:
        vx = ((G6Pl4 *)p)->d;
        vy = ((G6Pl4 *)p)->e;
        break;
    case 8: {
        G6_REF_T *q8 = (G6_REF_T *)p;
        int *v = G6_REF_SPR(q8);
        if (v == 0)
            vx = 0;
        else
            vx = G6_REF_W(v);
        lom_iptr w = G6_REF_IV(q8);
        if (w == 0)
            vy = 0;
        else
            vy = LOM_I2P(G6Pl4 *, w)->e;
        break;
    }
    case 2:
        q = (G6_PAIR *)p;
        goto L;
    case 3:
        q = G6_PAIR_OF(p);
        if (q == 0)
            break;
    L:
        t = G6_SPR_OF(q);
        if (t != 0) {
            vx = ((G6Pl4 *)t)->d;
            vy = ((G6Pl4 *)t)->e;
        }
        break;
    case 5:
        return 0;
    case 6:
        vx = ((G6Pl6 *)p)->r;
        vy = ((G6Pl6 *)p)->b;
        break;
    case 7:
        vx = G6_W7(p);
        vy = (*(int *)((LOM_UNSHIFTED("src/eng/491910_graphic_bounds.cpp:82: +: object of unknown layout"), ((G6Pl7 *)(p))->b + 4)));
        break;
    case 9:
        vx = ((G6Pay2 *)p)->ui_slider_bar_width();
        vy = ((G6Pay2 *)p)->ui_slider_bar_height();
        break;
    case 10:
        vx = ((G6Pay2 *)p)->f4304e0();
        vy = ((G6Pay2 *)p)->f4304f0();
        break;
    case 11:
        vx = ((G6Pay2 *)p)->f46ba90();
        vy = ((G6Pay2 *)p)->f46bab0();
        break;
    case 12:
        vx = ((G6Pay2 *)p)->ui_selection_box_width();
        vy = ((G6Pay2 *)p)->ui_selection_box_height();
        break;
    case 14: {
        int *s = ((G6Pay2 *)p)->f49cc10(loc, x, y);
        pr[0] = s[0];
        pr[1] = s[1];
        pr[2] = s[2];
        pr[3] = s[3];
        return 1;
    }
    case 15:
        return ((G6Pay2 *)p)->crop_clipped_bounds(pr, x, y);
    case 16:
        return ((G6Pay2 *)p)->remap_bounds(pr, x, y);
    }
    pr[2] = vx + x;
    pr[3] = vy + y;
    return 1;
}
