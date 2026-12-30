#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
extern int neighbor8_dx[];
extern int normal_nbr_dy[];
extern float g_54da80;
#ifdef __LP64__
float g_lom_edge_worldx;
float g_lom_edge_clipx;
#endif
struct Self : Map {
    float *fn_4a5f40(float *out, int x, int y);
};
float *Self::fn_4a5f40(float *out, int x, int y)
{
    char bad[8];
    float p[11];
    int j, ax, ay;
    bad[0] = bad[1] = bad[2] = bad[3] = bad[4] = bad[5] = bad[6] = bad[7] = 0;
#ifdef __LP64__
    for (j = 0; j < 11; j++)
        p[j] = 0.0f;
    p[1] = g_lom_edge_clipx;
    p[5] = g_lom_edge_worldx;
#endif
    ax = x;
    ay = y;
    if (wrap == 0) {
        if (x == cw && y == ch) {
            ax = x - 1;
            ay = y - 1;
        } else if (x == cw)
            ax = x - 1;
        else if (y == ch)
            ay = y - 1;
    }
    float base = f4a5210_call(ax, ay);
    for (j = 0; j < 8; j++) {
        int nx = neighbor8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622304 + lom_ix(j) * 4) - 5625156) / 4)] + x;
        if ((nx < 0 || cw <= nx) && wrap == 0)
            bad[j] = 1;
        else
            p[j] = f4a5210_call(nx, normal_nbr_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622336 + lom_ix(j) * 4) - 5625188) / 4)] + y) - base;
    }
    float fy = g_54da80;
    float fx = g_54da80;
    float fz = 0.0f;
    for (j = 0; j < 8; j++) {
        if (bad[j] == 0) {
            int k = (j + 1) & 7;
            float xj = (float)neighbor8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622304 + lom_ix(j) * 4) - 5625156) / 4)];
            float xk = (float)neighbor8_dx[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622304 + lom_ix(k) * 4) - 5625156) / 4)];
            float yk = (float)normal_nbr_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622336 + lom_ix(k) * 4) - 5625188) / 4)];
            float pj = p[j];
            float pk = p[k];
            fx = (xk * pj - pk * xj) + fx;
            fy = (pk * (float)normal_nbr_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622336 + lom_ix(j) * 4) - 5625188) / 4)] - yk * pj) + fy;
            fz = (yk * xj - xk * (float)normal_nbr_dy[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622336 + lom_ix(j) * 4) - 5625188) / 4)]) + fz;
        }
    }
    float len = (float)sqrt(fy * fy + fx * fx + fz * fz);
    p[2] = base;
    p[0] = (float)(x - (cw >> 1));
    p[1] = (float)(y - (ch >> 1));
    p[6] = fy / len;
    p[7] = fx / len;
    p[8] = fz / len;
    for (j = 0; j < 11; j++)
        out[j] = p[j];
    return out;
}
