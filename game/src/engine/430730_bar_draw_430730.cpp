#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define E1_PAY(p) LOM_SVP((void *)(p))
#else
#define E1_PAY(p) p
#endif
extern int g_58364c;
extern int g_555f34;
extern GameScript *game_script_vm;
struct __attribute__((aligned(8))) E1PbS {
    int a; char lom_gap_0[4]; int  b; int  c; int  d; int  e;
};
struct __attribute__((aligned(8))) E1Pb {
    E1PbS s;
    E1Pb(const E1Pb &o) { g_58364c += 0x14; s = o.s; }
    ~E1Pb() { g_58364c -= 0x14; }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct __attribute__((aligned(8))) E1BR {
    int p0; char lom_gap_0[4]; int  p4; int  p8; int  w; int  h;
};
struct E1Sf {
    void f496340(E1BR *o, int x, int y, int z) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
    void f495f90(E1PbS *p, int x, int y, int w, int z) __asm__("__ZN4D1Tc9tile_colsEP4D1R5iiii");
    void f4960f0(E1PbS *p, int x, int y, int w, int z) __asm__("__ZN4D1Tw15tile_rows_shiftEP4D1R5iiii");
};
struct E1Bar {
    E1BR *r;
    int mg;
    E1Pb *src;
    int fc;
    char lom_gap_0[4]; int val;
    int tot;
    int flags;
    int n;
    int tag;
    lom_iptr pay;
    int cur;
    void bar_draw(E1Sf *surf, int x, int y);
};
void E1Bar::bar_draw(E1Sf *surf, int x, int y)
{
    E1BR *rr;
    E1Pb *sp;
    if (g_555f34 != 0) {
        unsigned t = tag;
        lom_iptr p = pay;
        float fp;
        if ((char)t == 6 && (t & 0x100) == 0) {
            game_script_vm->exec_value(t, E1_PAY(p));
            GameScript *g = game_script_vm;
            int nn = g->sp;
            if (nn < g->stack_limit) {
                ScriptValue *st = g->stack;
                nn++;
                g->sp = nn;
                t = lom_cld(8, &(st[nn - 1].tag));
                p = lom_cld(8, &(st[nn - 1].i));
            } else {
                g->throw_error(6);
                t = 0;
            }
            unsigned k = t & 0xff;
            if (k == 1) {
                val = p;
            } else if (k == 2) {
                val = p >> 8;
            } else {
                if (k != 4) {
                    g->throw_error(0xe);
                    goto done;
                }
                fp = *(float *)&p;
                val = (int)fp;
            }
        }
    }
    rr = r;
    sp = src;
    if (rr == 0 || sp == 0) {
        g_584ae8.f5047d0("Invalid BarGraph");
    } else {
        cur = val;
        if (val != -99) {
            int w = rr->w - mg * 2;
            int h = rr->h - mg * 2;
            int dw = w - sp->s.d;
            int dh = h - sp->s.e;
            E1Pb loc(*sp);
            int step = tot;
            if (n > 1)
                step = step / n;
            if ((flags & 1) == 0) {
                surf->f496340(rr, x, y, 0);
                int yy = y;
                if (dh < 0) {
                    dh = 1;
                    loc.s.e = h - n + 1;
                } else if (n < 2) {
                    yy = y + (dh >> 1);
                } else {
                    dh = dh / (n - 1);
                }
                int acc = 0;
                for (int i = 0; i < n; i++) {
                    int len = ((val - acc) * w) / step;
                    if (len < 0)
                        len = 0;
                    else if (w < len)
                        len = w;
                    if (len != 0)
                        surf->f495f90(&loc.s, x + mg, yy + mg, len, 0);
                    yy += dh;
                    acc += step;
                }
            } else {
                surf->f496340(rr, x, y, 0);
                if (dw < 0) {
                    dw = 1;
                    loc.s.d = w - n + 1;
                } else if (n < 2) {
                    x = x + (dw >> 1);
                } else {
                    dw = dw / (n - 1);
                }
                int acc = 0;
                for (int i = 0; i < n; i++) {
                    int len = ((val - acc) * h) / step;
                    if (len < 0)
                        len = 0;
                    else if (h < len)
                        len = h;
                    if (len != 0)
                        surf->f4960f0(&loc.s, mg + x, y + mg, len, 0);
                    x += dw;
                    acc += step;
                }
            }
        }
    }
done:;
}
