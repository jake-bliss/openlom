#include "../../include/lom/unit.h"
#include "../../include/lom/types/rect4.h"
#include "../../include/lom/maps/offmap13.h"

extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(atan2, fabs)
struct N5Tri {
    int x0, x1, x2, y0, y1, y2, a, b, sx, sy;
};
struct N5Vx {
    int a, b;
};
struct N5Tx {
    void f46a150(N5Tri *t) __asm__("__lom_abi_1a3c571103");
};
struct N5Mp {
    int f4a5170(int x, int y) __asm__("__ZN3Map10cell_indexEii");
};
struct N5Vw {
    char p000[0x1a4];
    char lom_gap_0[4]; int f1a4; int  f1a8;
    char p1ac[0x220 - 0x1ac];
#ifdef __LP64__
    int (*f220)(void *, int, int, Rect4);
#else
    int (N5Vw::*f220)(int, int, Rect4);
#endif
    char p224[0x22c - 0x224];
    int dx[9];
    int dy[9];
    char p274[0x202ac - 0x274];
    char lom_gap_1[32]; int **rows;
    char p202b0[0x202c0 - 0x202b0];
    int w; int  h;
    int map_view_pick_tile_at_point(int a, int b, int *c);
};
#ifdef __LP64__
#define VIEW_FN(x, y, r) f220(this, x, y, r)
#else
#define VIEW_FN(x, y, r) (this->*f220)(x, y, r)
#endif
extern N5Tx g_584ae8;
extern N5Mp g_5ae958;
extern float g_5a79ec;
#define I(o) F[((o) - 0xc) / 4]
#define D(o) (*(volatile double *)&F[((o) - 0xc) / 4])
#define P(o) (&F[((o) - 0xc) / 4])
#define H(o) (*(volatile short *)&F[((o) - 0xc) / 4])
#define NORM(v) \
    do { \
        if ((v) < 0) \
            (v) -= -6.283185308; \
    } while (0)
#define FOLD(v) \
    do { \
        (v) = fabs(v); \
        if ((v) > 3.141592654) \
            (v) = 6.283185308 - (v); \
    } while (0)
#define FOLDS(slot, ex) \
    do { \
        double t_ = fabs(ex); \
        D(slot) = t_; \
        if (t_ > 3.141592654) \
            D(slot) = 6.283185308 - t_; \
    } while (0)
#define PICK(ax, bx, cx, ay, by, cy, inv) \
    do { \
        N5Tri *t_ = (N5Tri *)P(0xe0); \
        t_->x0 = (ax); \
        t_->x1 = (bx); \
        t_->x2 = (cx); \
        t_->y0 = (ay); \
        t_->y1 = (by); \
        t_->y2 = (cy); \
        t_->a = I(0xa4); \
        t_->b = I(0xa8); \
        g_584ae8.f46a150(t_); \
        if (inv) { \
            I(0xc0) = 0xff - t_->sx; \
            I(0xc4) = 0xff - t_->sy; \
        } else { \
            I(0xc0) = t_->sx; \
            I(0xc4) = t_->sy; \
        } \
    } while (0)
#define HI(o) (*(volatile short *)((char *)&F[((o) - 0xc) / 4] + 2))
int N5Vw::map_view_pick_tile_at_point(int a, int b, int *c)
{
    int F[81];
    int k, f1;
    D(0xd8) = g_5a79ec;
    I(0x128) = -f1a4;
    I(0x12c) = -f1a8;
    I(0x130) = 0x27f - f1a4;
    I(0x134) = 0x17f - f1a8;
    I(0x6c) = -1;
    I(0x4c) = -1;
    I(0x14) = 0;
    while (I(0x14) < h) {
        I(0xc) = 0;
        while (I(0xc) < w) {
            k = VIEW_FN(I(0xc), I(0x14), *(Rect4 *)P(0x128));
            if (k >= 0) {
                I(0xa4) = a - dx[( ( lom_cm ( lom_offmap13_v , lom_offmap13_s , 13 , 556 + lom_ix ( k) * 4 ) - 568 ) / 4 ) ] - f1a4;
                I(0xa8) = b - dy[( ( lom_cm ( lom_offmap13_v , lom_offmap13_s , 13 , 592 + lom_ix ( k) * 4 ) - 604 ) / 4 ) ] - f1a8;
                N5Vx *r0 = (N5Vx *)rows[I(0x14)];
                N5Vx *r1 = (N5Vx *)rows[I(0x14) + 1];
                I(0x108) = r0[I(0xc)].a;
                I(0x10c) = r0[I(0xc)].b;
                I(0x110) = r0[I(0xc) + 1].a;
                I(0x114) = r0[I(0xc) + 1].b;
                I(0x118) = r1[I(0xc)].a;
                I(0x11c) = r1[I(0xc)].b;
                I(0x120) = r1[I(0xc) + 1].a;
                I(0x124) = r1[I(0xc) + 1].b;
                I(0xc8) = I(0x94) = I(0x8c) = H(0x108);
                I(0xcc) = I(0x98) = I(0x90) = HI(0x108);
                short *p = (short *)((char *)P(0x110) + 2);
                I(0x2c) = 3;
                do {
                    int v = p[-1];
                    if (I(0x8c) >= v)
                        I(0x8c) = v;
                    if (I(0x94) < v)
                        I(0x94) = v;
                    v = *p;
                    if (I(0x90) >= v)
                        I(0x90) = v;
                    if (I(0x98) < v)
                        I(0x98) = v;
                    p += 4;
                } while (--I(0x2c) != 0);
                if (I(0xa4) >= I(0x8c) && I(0xa4) <= I(0x94) && I(0xa8) >= I(0x90) && I(0xa8) <= I(0x98)) {
                    I(0x7c) = H(0x118);
                    I(0x68) = HI(0x118);
                    I(0x78) = H(0x110);
                    I(0x2c) = HI(0x110);
                    I(0x9c) = H(0x120);
                    I(0xa0) = HI(0x120);
                    D(0x80) = (double)I(0x7c);
                    D(0x58) = (double)I(0x68);
                    D(0x60) = (double)I(0x78);
                    D(0x70) = (double)I(0x2c);
                    D(0x140) = (double)I(0x9c);
                    D(0x138) = (double)I(0xa0);
                    D(0xe0) = (double)I(0xc8);
                    D(0xe8) = (double)I(0xcc);
                    D(0xf0) = (double)I(0xa4);
                    D(0xf8) = (double)I(0xa8);
                    double tam = atan2(D(0xe8) - D(0x58), D(0xe0) - D(0x80));
                    D(0x100) = tam;
                    I(0xbc) = 1;
                    NORM(tam);
                    double tb = atan2(D(0x70) - D(0x58), D(0x60) - D(0x80));
                    D(0xd0) = tb;
                    NORM(tb);
                    f1 = 1;
                    if (tb - tam > 3.141592654) {
                        f1 = 0;
                        I(0xbc) = 0;
                    }
                    tb = D(0xd0);
                    NORM(tb);
                    I(0x10) = 1;
                    double tc = atan2(D(0x138) - D(0x58), D(0x140) - D(0x80));
                    D(0x148) = tc;
                    NORM(tc);
                    if (tc - tb > 3.141592654)
                        I(0x10) = 0;
                    if (f1 == 0 && I(0x10) == 0)
                        goto next;
                    if (f1 == 1) {
                        D(0x20) = D(0x100);
                        NORM(D(0x20));
                        D(0x50) = D(0xd0);
                        NORM(D(0x50));
                        D(0x18) = atan2(D(0xe8) - D(0x70), D(0xe0) - D(0x60));
                        NORM(D(0x18));
                        D(0x30) = atan2(D(0x58) - D(0x70), D(0x80) - D(0x60));
                        NORM(D(0x30));
                        double g1 = D(0x20) - D(0x50);
                        FOLD(g1);
                        FOLDS(0xb0, D(0x18) - D(0x30));
                        D(0x38) = atan2(D(0xf8) - D(0x58), D(0xf0) - D(0x80));
                        NORM(D(0x38));
                        D(0x40) = atan2(D(0xf8) - D(0x70), D(0xf0) - D(0x60));
                        NORM(D(0x40));
                        double h1 = D(0x38) - D(0x20);
                        FOLD(h1);
                        double h2 = D(0x38) - D(0x50);
                        FOLD(h2);
                        FOLDS(0x18, D(0x40) - D(0x18));
                        FOLDS(0x20, D(0x40) - D(0x30));
                        if (fabs(h2 + h1 - g1) <= D(0xd8) && fabs(D(0x20) + D(0x18) - D(0xb0)) <= D(0xd8))
                            f1 = I(0xbc);
                        else
                            f1 = 0;
                    }
                    if (I(0x10) == 1) {
                        double nb = D(0xd0);
                        NORM(nb);
                        D(0x20) = nb;
                        double nc = D(0x148);
                        NORM(nc);
                        D(0x50) = nc;
                        D(0x18) = atan2(D(0x58) - D(0x70), D(0x80) - D(0x60));
                        NORM(D(0x18));
                        D(0x30) = atan2(D(0x138) - D(0x70), D(0x140) - D(0x60));
                        NORM(D(0x30));
                        double k1 = nb - nc;
                        FOLD(k1);
                        FOLDS(0xb0, D(0x18) - D(0x30));
                        D(0x38) = atan2(D(0xf8) - D(0x58), D(0xf0) - D(0x80));
                        NORM(D(0x38));
                        D(0x40) = atan2(D(0xf8) - D(0x70), D(0xf0) - D(0x60));
                        NORM(D(0x40));
                        double m1 = D(0x38) - D(0x20);
                        FOLD(m1);
                        double m2 = D(0x38) - D(0x50);
                        FOLD(m2);
                        FOLDS(0x18, D(0x40) - D(0x18));
                        FOLDS(0x20, D(0x40) - D(0x30));
                        if (!(fabs(m2 + m1 - k1) <= D(0xd8) && fabs(D(0x20) + D(0x18) - D(0xb0)) <= D(0xd8)))
                            I(0x10) = 0;
                    }
                    if (f1 == 1 && I(0x14) + I(0xc) >= I(0x4c)) {
                        I(0x4c) = I(0x14) + I(0xc);
                        I(0x6c) = I(0xc);
                        I(0xac) = I(0x14);
                        PICK(I(0xc8), I(0x78), I(0x7c), I(0xcc), I(0x2c), I(0x68), 0);
                    }
                    if (I(0x10) == 1 && I(0x14) + I(0xc) >= I(0x4c)) {
                        I(0x4c) = I(0x14) + I(0xc);
                        I(0x6c) = I(0xc);
                        I(0xac) = I(0x14);
                        PICK(I(0x9c), I(0x7c), I(0x78), I(0xa0), I(0x68), I(0x2c), 1);
                    }
                }
            }
        next:
            I(0xc)++;
        }
        I(0x14)++;
    }
    if (I(0x6c) > -1) {
        c[0] = I(0xc0);
        c[1] = I(0xc4);
    }
    return g_5ae958.f4a5170(I(0x6c), I(0xac));
}
