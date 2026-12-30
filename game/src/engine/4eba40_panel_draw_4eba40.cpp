#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19_2.h"

#include "../../include/lom/game/files/file_windows.h"
extern int g_5a7ac8, g_5a7acc;
struct E3Dst {
    void f496340(void *, int, int, int) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
    void f495f90(void *, int, int, int, int) __asm__("__ZN4D1Tc9tile_colsEP4D1R5iiii");
    void f4960f0(void *, int, int, int, int) __asm__("__ZN4D1Tw15tile_rows_shiftEP4D1R5iiii");
};
struct __attribute__((aligned(8))) E3Edg {
    char p00[0xc];
    char lom_gap_0[4]; int f0c; int  f10;
};
struct E3Rec {
    int a, b, c, d;
};
struct E3Pn {
    int n; int  f04; int  f08;
    char p0c[8];
    int dim[6];
    void *a2c;
    E3Edg *e30;
    E3Edg *sp[6];
    void *q[9];
    double sc;
    int base[6];
    int qy[6];
    int fa8; int  fac;
    int pos[9];
    unsigned fd4;
    E3Rec rec[6];
    int out[6];
    int fx; int  fy;
    void f4eb680(int, int) __asm__("__ZN4G9Ib7f4eb680Eii");
    void panel_draw_4eba40(E3Dst *, int, int);
};
void E3Pn::panel_draw_4eba40(E3Dst *d, int px, int py)
{
    int i;
    int tx = px + g_5a7ac8;
    int ty = g_5a7acc + py;
    if (tx != fx || ty != fy)
        f4eb680(tx, ty);
    d->f496340(a2c, fx - g_5a7ac8, fy - g_5a7acc, 0);
    if (fd4 & 1) {
        for (i = 0; i < n + 1; i++) {
            int c = pos[i];
            int t = (int)((double)dim[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(i) * 4) - 20) / 4)] * sc + 0.5);
            int o = base[i] + t / 2 + c;
            int e;
            if (i == 0) {
                px = t - fa8;
            } else if (i == n) {
                e = e30->f10;
                c = c - fa8;
                px = t - fa8;
                o = o + e;
            } else {
                e = e30->f10;
                c = c - fa8;
                px = t + e;
                o = o + e;
            }
            if (px > 0) {
                if (sp[i] != 0)
                    d->f4960f0(sp[i], (f04 - g_5a7ac8) + fx, c - g_5a7acc, px, (c - f08) - fy);
                rec[i].a = f04 + fx;
                rec[i].b = c;
                rec[i].c = f04 + fx;
                rec[i].d = c + px;
                if (sp[i] != 0)
                    rec[i].c = rec[i].c + sp[i]->f0c;
            }
            out[i] = o;
            if (q[i] != 0)
                d->f496340(q[i], qy[i] - g_5a7ac8, o - g_5a7acc, 0);
        }
        for (i = 0; i < n; i++)
            d->f496340(e30, fac - g_5a7ac8, pos[i + 1] - g_5a7acc, 0);
    } else {
        for (i = 0; i < n + 1; i++) {
            int c = pos[i];
            int t = (int)((double)dim[((lom_cm(lom_offmap19_2_v, lom_offmap19_2_s, 19, 20 + lom_ix(i) * 4) - 20) / 4)] * sc + 0.5);
            int o = base[i] + t / 2 + c;
            int e;
            if (i == 0) {
                px = t - fa8;
            } else if (i == n) {
                e = e30->f0c;
                c = c - fa8;
                px = t - fa8;
                o = o + e;
            } else {
                e = e30->f0c;
                c = c - fa8;
                px = t + e;
                o = o + e;
            }
            if (px > 0) {
                if (sp[i] != 0)
                    d->f495f90(sp[i], c - g_5a7ac8, (f08 - g_5a7acc) + fy, px, (c - f04) - fx);
                rec[i].a = c;
                rec[i].b = f08 + fy;
                rec[i].c = c + px;
                rec[i].d = f08 + fy;
                if (sp[i] != 0)
                    rec[i].d = rec[i].d + sp[i]->f10;
            }
            out[i] = o;
            if (q[i] != 0)
                d->f496340(q[i], o - g_5a7ac8, qy[i] - g_5a7acc, 0);
        }
        for (i = 0; i < n; i++)
            d->f496340(e30, pos[i + 1] - g_5a7ac8, fac - g_5a7acc, 0);
    }
}
