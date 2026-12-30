#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/class_grid.h"
#include <math.h>
#pragma intrinsic(atan2, sqrt)
extern double g_54db70;
extern float g_54db78;
extern int g_5ae9c4;
extern int g_5ae96c;
extern I3Rec *map_cells;
extern I3Cs g_5aa12c;
extern I3Gr g_5ae958;
struct __attribute__((aligned(8))) I3Mv {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x4c - 0x20];
    char lom_gap_2[36]; int f4c;
    char p50[0x5c - 0x50];
    int f5c;
    char p60[0x68 - 0x60];
    float f68;
    char p6c[0xa4 - 0x6c];
    I3V3 a4;
    float b0; float  b4;
    char pb8[0xbc - 0xb8];
    float bc; float  c0;
    char pc4[0xc8 - 0xc4];
    float c8; float  cc; float  d0;
    char pd4[0xec - 0xd4];
    char lom_gap_3[8]; I3V3 ec;
    char pf8[0x118 - 0xf8];
    char lom_gap_4[4]; float o118; float  o11c; float  o120;
    void cls9_tu_4adce0();
};
void I3Mv::cls9_tu_4adce0()
{
    int cm = f1c % g_5ae9c4;
    int cd = f1c / g_5ae9c4;
    float v18, v1c, v20;
    int idx;
    I3En *e = g_5aa12c.f482ac0(f5c, 0);
    if (e) {
        e->f4aeb40(&v18, &v1c, &v20);
        idx = lom_cld(8, &(e->f1c));
    } else {
        idx = f4c;
        v18 = 0;
        v1c = 0;
        v20 = map_cells[idx].b;
    }
    int ic = idx % g_5ae9c4;
    int ir = idx / g_5ae9c4;
    int dx = ic - cm;
    int dy = ir - cd;
    if (g_5ae96c != 0) {
        int m = g_5ae9c4;
        int a = m + dx;
        if (a < -dx) {
            ic += m;
            dx = a;
        } else {
            a = dx - m;
            if (a > -dx) {
                ic -= m;
                dx = a;
            }
        }
        int b = m + dy;
        if (b < -dy) {
            ir += m;
            dy = b;
        } else {
            b = dy - m;
            if (b > -dy) {
                ir -= m;
                dy = b;
            }
        }
    }
    ec = a4;
    float *po = &o118;
    double t = sqrt((double)(dx * dx + dy * dy)) / f68;
    if (e)
        e->f4ae5e0(po, (int)t, 1);
    else
        g_5ae958.f4a6600(po, ic, ir);
    double s18 = v18 + *po;
    int big = !(t < g_54db70);
    double s1c = v1c + o11c;
    *po = (float)s18;
    o11c = (float)s1c;
    o120 = v20 + o120;
    double X;
    float Y;
    if (big) {
        X = (s18 - ec.x) / t;
        Y = (float)((s1c - ec.y) / t);
    } else {
        X = s18 - ec.x;
        Y = (float)(s1c - ec.y);
    }
    double lim = f68 * g_54db78;
    X = X - b0;
    float Y2 = Y - b4;
    float nlim = (float)-lim;
    bc = (float)X;
    c0 = Y2;
    if (X < nlim) {
        bc = nlim;
    } else if (lim < X) {
        bc = (float)lim;
    }
    if (Y2 < nlim) {
        c0 = nlim;
    } else if (lim < Y2) {
        c0 = (float)lim;
    }
    float p = bc + b0;
    double q = c0 + b4;
    float ang = (float)atan2(q, p);
    float pa = p + a4.x;
    float qa = (float)(q + a4.y);
    b0 = p;
    b4 = (float)q;
    a4.x = pa;
    a4.y = qa;
    cc = pa;
    d0 = qa;
    c8 = ang;
}
