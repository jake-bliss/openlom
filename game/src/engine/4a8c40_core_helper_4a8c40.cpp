#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern const double const_neg_half_double;
struct Ob4a8c40 {
    char p04[0x18];
    char lom_gap_0[24]; int f1c;
    virtual int s0();
    virtual int s1();
    virtual int s2();
    virtual int s3();
    virtual int s4();
    virtual int s5();
    virtual int s6();
    virtual int s7();
    virtual int s8();
    virtual int s9();
    virtual int s10();
    virtual int s11();
    virtual int s12();
    virtual int s13();
    virtual int v38();
    virtual int v3c();
};
struct Hd4a8c40 {
    Ob4a8c40 *f4fbf80(int, Ob4a8c40 *) __asm__("__ZN5G10Fk11find_4fbf80EiP5G10Fv");
};
struct Ug4a8c40 {
    void f517a50(int, int) __asm__("__ZN4S51722map_view_update_vertexEii");
};
extern Ug4a8c40 g_5876d0;
struct M4a8c40 : Map {
#define f48 (*(int *)((char *)this + 128))
#define f4c (*(int *)((char *)this + 136))
#define f50 (*(int *)((char *)this + 144))
    void core_helper_4a8c40(int a, int b, Ob4a8c40 *o);
};
void M4a8c40::core_helper_4a8c40(int a, int b, Ob4a8c40 *o)
{
    int v2, v3;
    int r0 = o->v38();
    if (r0 <= 0)
        return;
    int w = lw;
    int cx = a % w;
    int cy = a / w;
    int bx = b % w;
    int by = b / w;
    int R = r0 + f50;
    unsigned bit = 1 << (o->v3c() & 0x1f) & 0xff;
    struct { int dxs; int dys; int p0; int p1; } S;
    S.dxs = cx - bx;
    S.dys = cy - by;
    if (S.dxs < -1)
        S.dxs = 1;
    else if (S.dxs > 1)
        S.dxs = -1;
    if (S.dys < -1)
        S.dys = 1;
    else if (S.dys > 1)
        S.dys = -1;
    if (S.dxs == 0 && S.dys == 0)
        return;
    int nR = -R;
    int lox = nR, hix;
    int loy = nR, hiy;
    if (S.dxs < 0) {
        lox = nR - 1;
        hix = R;
    } else {
        hix = R + 1;
    }
    if (S.dys < 0) {
        loy = nR - 1;
        hiy = R;
    } else {
        hiy = R + 1;
    }
    for (int i = lox; i <= hix; i++) {
        if (loy <= hiy) {
        int py = by + loy;
        int j = loy;
        do {
            int px = bx + i;
            if (px < 0)
                px += cw;
            else if (px >= cw)
                px -= cw;
            b = py;
            if (py < 0)
                b = ch + py;
            else if (py >= ch)
                b = py - ch;
            int cell = b * cw + px;
            int d = (int)(sqrt((double)(i * i + j * j)) - const_neg_half_double);
            if (d <= r0) {
                a = 0;
                locs[cell].flags |= bit;
            } else if (R > r0) {
                a = (d - r0) * f48 / (R - r0);
                if (a > f48)
                    a = lom_cld(8, &(f48));
                if (a < 0)
                    a = 0;
            }
            if (o->v3c() == g_5a7d90[local_player_record_index].f0) {
                int d2 = (int)(sqrt((double)((i - S.dxs) * (i - S.dxs) + (j - S.dys) * (j - S.dys))) - const_neg_half_double);
                if (d2 <= r0) {
                    v2 = 0;
                } else if (R > r0) {
                    v2 = (d2 - r0) * f48 / (R - r0);
                    if (v2 > f48)
                        v2 = lom_cld(8, &(f48));
                    if (v2 < 0)
                        v2 = 0;
                }
                if ((locs[cell].flags & bit) && f4c < a)
                    a = lom_cld(8, &(f4c));
                if (v2 < a) {
                    Ob4a8c40 *p = ((Hd4a8c40 *)((char *)this + (40)))->f4fbf80(g_5a7d90[local_player_record_index].f0, 0);
                    while (p != 0 && a > 0) {
                        if (p != o) {
                            int r = p->v38();
                            if (r != 0 && chebyshev(p->f1c, cell) <= r) {
                                int ex = p->f1c % lw - px;
                                int ey = p->f1c / lw - b;
                                int d3 = (int)(sqrt((double)(ex * ex + ey * ey)) - const_neg_half_double);
                                int R3 = r + f50;
                                if (d3 <= r) {
                                    v3 = 0;
                                } else if (R3 > r) {
                                    v3 = (d3 - r) * f48 / (R3 - r);
                                    if (v3 > f48)
                                        v3 = lom_cld(8, &(f48));
                                    if (v3 < 0)
                                        v3 = 0;
                                }
                                if (v3 < a)
                                    a = v3;
                            }
                        }
                        p = ((Hd4a8c40 *)((char *)this + (40)))->f4fbf80(g_5a7d90[local_player_record_index].f0, p);
                    }
                    if (cells[cell].vis != a) {
                        cells[cell].vis = (short)a;
                        g_5876d0.f517a50(px, b);
                    }
                } else if (cells[cell].vis > a) {
                    cells[cell].vis = (short)a;
                    g_5876d0.f517a50(px, b);
                }
            }
            j++;
            py++;
        } while (j <= hiy);
        }
    }
}
