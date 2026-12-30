#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/tips_text.h"
#include "../../include/lom/types/res_mgr.h"
struct E1Q {
    int x, y, w, h;
    E1Q() __asm__("__ZN5G4CV4C1Ev");
    ~E1Q() __asm__("__lom_thisret___Z11pool_sub_10v");
};
struct E1Wo {
    void f49cb20(int *a, int *b, int c, int d) __asm__("__ZN4G6Sw7f49cb20EPiS0_ii");
    E1Rect *f49cc10(E1Rect *o, int x, int y) __asm__("__ZN4I5Sw7sw_rectEPiii");
};
struct E1Eo {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual void v18(E1Rect *r);
};
struct E1Ew {
    E1Eo *f4f6000(int id) __asm__("__ZN11EntityTable3getEi");
};
struct E1Al {
    void *dialog_item_at(int a) __asm__("__ZN4G5Ui14dialog_item_atEi");
    E1Rect *dialog_item_bounds(E1Rect *o) __asm__("__ZN5G5Win18dialog_item_boundsEP6G5Rect");
};
extern Map g_5ae958;
extern E1Ew map_entity_table;
extern int current_dialog_id;
extern int current_dialog_item_index;

E1P2 *E1Ui::tooltip_compute_position(int *cnt, unsigned a, unsigned b, E1Rc r, int c)
{
    struct Fr { int bl; int  bt; int  bw; int  bh; int k; unsigned *ap; int *qp; int oy; int  ox; E1Ui *self; unsigned ab[2]; E1Rect rc; } fr;
    fr.self = this;
    E1Q q[2];
    int pt[8];
    pt[0] = -1;
    pt[1] = -1;
    pt[2] = -1;
    pt[3] = -1;
    fr.ab[0] = a;
    fr.ab[1] = b;
    if (a < 1) {
        fr.ab[0] = b;
        if (b < 1) {
            cnt[0] = -1;
            cnt[1] = -1;
            return (E1P2 *)cnt;
        }
    }
    int id = g_5ae958.find_id(*(int *)((char *)fr.self + (336)), *(int *)((char *)fr.self + (340)));
    E1Eo *o = map_entity_table.f4f6000(id);
    if (c == 0) {
        if (o == 0) {
            void *v = ((ResMgr *)&g_584ae8)->win_get_dialog(current_dialog_id);
            if (v == 0) {
                cnt[0] = -1;
                cnt[1] = -1;
                return (E1P2 *)cnt;
            }
            v = ((E1Al *)v)->dialog_item_at(current_dialog_item_index);
            if (v == 0) {
                cnt[0] = -1;
                cnt[1] = -1;
                return (E1P2 *)cnt;
            }
            E1Rect *p = ((E1Al *)v)->dialog_item_bounds((E1Rect *)(pt + 4));
            fr.bl = p->l;
            fr.rc.l = fr.bl;
            fr.bt = p->t;
            fr.rc.t = fr.bt;
            fr.rc.r = p->r;
            fr.bw = p->r - fr.bl;
            fr.rc.b = p->b;
            fr.bh = p->b - fr.bt;
        } else {
            o->v18(&fr.rc);
            fr.bw = fr.rc.r - fr.rc.l;
            fr.bh = fr.rc.b - fr.rc.t;
            fr.bl = fr.rc.l;
            fr.bt = fr.rc.t;
        }
    } else {
        fr.bl = 0x140;
        fr.bt = 0xbe;
        fr.bw = 1;
        fr.bh = 1;
    }
    fr.qp = &q[0].w;
    fr.ap = fr.ab;
    fr.k = 0;
    int *pp = pt + 1;
    do {
        if (fr.k == 2) {
            unsigned u = (q[0].w * q[0].h - q[1].w * q[1].h == 0 || q[0].w * q[0].h < q[1].w * q[1].h);
            int *px = pt + u * 2;
            if (0x27f < r.w + pt[u * 2])
                *px = 0x27f - r.w;
            if (*px < 0)
                *px = 0;
            int *py = pt + u * 2 + 1;
            if (0x1df < r.h + pt[u * 2 + 1])
                *py = 0x1df - r.h;
            if (*py < 0)
                *py = 0;
            cnt[0] = *px;
            cnt[1] = pt[u * 2 + 1];
            return (E1P2 *)cnt;
        }
        unsigned f = *fr.ap;
        if ((f & 0x10) != 0) {
            ((E1Wo *)*(void **)((char *)fr.self + (536)))->f49cb20(&fr.ox, &fr.oy, 1, -1);
            E1Rect *p = ((E1Wo *)*(void **)((char *)fr.self + (536)))->f49cc10((E1Rect *)(pt + 4), *(int *)((char *)fr.self + (336)) - fr.ox, *(int *)((char *)fr.self + (340)) - fr.oy);
            fr.bl = p->l;
            fr.rc.l = fr.bl;
            fr.bt = p->t;
            fr.rc.t = fr.bt;
            fr.rc.r = p->r;
            fr.bw = p->r - fr.bl;
            fr.rc.b = p->b;
            fr.bh = p->b - fr.bt;
        }
        pp[-1] = fr.bl;
        *pp = fr.bt;
        if ((f & 1) != 0)
            *pp = fr.bt - r.h;
        if ((f & 2) != 0)
            *pp = fr.bh + fr.bt;
        if ((f & 4) != 0)
            pp[-1] = fr.bl - r.w;
        if ((f & 8) != 0)
            pp[-1] = fr.bw + fr.bl;
        int hx = fr.bw >> 1;
        if ((f & 0x20) != 0)
            pp[-1] = hx + fr.bl;
        if ((f & 0x40) != 0)
            pp[-1] = hx - r.w + fr.bl;
        int hy = fr.bh >> 1;
        if ((f & 0x80) != 0)
            *pp = hy + fr.bt;
        if ((f & 0x100) != 0)
            *pp = hy - r.h + fr.bt;
        if ((f & 0x200) != 0)
            pp[-1] = hx - (r.w >> 1) + fr.bl;
        if ((f & 0x400) != 0)
            *pp = hy - (r.h >> 1) + fr.bt;
        int xx = pp[-1];
        if (xx >= 0 && r.w + xx < 0x280 && *pp >= 0 && r.h + *pp < 0x1e0)
            break;
        fr.qp[-2] = r.x;
        fr.qp[-1] = r.y;
        *fr.qp = r.w;
        fr.qp[1] = r.h;
        if (xx < 0)
            *fr.qp = *fr.qp + xx;
        if (0x27f < r.w + xx)
            *fr.qp = *fr.qp + ((0x280 - r.w) - xx);
        int yy = *pp;
        if (yy < 0)
            fr.qp[1] = fr.qp[1] + yy;
        if (0x1df < r.h + yy)
            fr.qp[1] = fr.qp[1] + ((0x1e0 - r.h) - yy);
        fr.k++;
        fr.ap++;
        pp += 2;
        fr.qp += 4;
    } while (fr.k < 3);
    int yv = pt[fr.k * 2 + 1];
    cnt[0] = pt[fr.k * 2];
    cnt[1] = yv;
    return (E1P2 *)cnt;
}
