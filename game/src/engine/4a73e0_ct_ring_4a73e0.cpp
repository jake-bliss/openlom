#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct E2Rg : Map {
    int ct_ring(int p, unsigned m, int ref);
};
#define E2TB (&region_map)
#define E2PRED(R, S) \
    if ((m & 0x100000) != 0) \
        R = 1; \
    else if ((m & 0x40000) != 0 && (m & 0x80000) != 0) \
        R = 1; \
    else if ((m & 0x40000) != 0) { \
        if (E2TB->ready == 0) \
            E2TB->region_map_label_connectivity(); \
        if ((S) < 0 || ref < 0 || (S) >= E2TB->n || ref >= E2TB->n) \
            R = 0; \
        else \
            R = (unsigned)(E2TB->arr[S].b == E2TB->arr[ref].b); \
    } else if ((m & 0x80000) != 0) \
        R = E2TB->map_same_region((S), ref); \
    else \
        R = 0;
#define E2PRED2(R, S) \
    if ((m & 0x100000) != 0) \
        R = 1; \
    else if ((m & 0x40000) != 0 && (m & 0x80000) != 0) \
        R = 1; \
    else if ((m & 0x40000) != 0) { \
        if (E2TB->ready == 0) \
            E2TB->region_map_label_connectivity(); \
        if ((S) < 0 || ref < 0 || (S) >= E2TB->n || ref >= E2TB->n) \
            R = 0; \
        else \
            R = (unsigned)(E2TB->arr[S].b == E2TB->arr[ref].b); \
    } else if ((m & 0x80000) != 0) { \
        if (E2TB->ready == 0) \
            E2TB->region_map_label_connectivity(); \
        if ((S) < 0 || ref < 0 || (S) >= E2TB->n || ref >= E2TB->n) \
            R = 0; \
        else \
            R = (unsigned)(E2TB->arr[S].c == E2TB->arr[ref].c); \
    } \
    else \
        R = 0;
#define E2CAND(S) \
    if (lom_cld(8, (int *)&locs[S].head) == 0 && (m & loc_flags(S)) != 0) { \
        int d = dist_sq(p, S); \
        if (d < best) { \
            unsigned r; \
            E2PRED(r, S) \
            if (r != 0) { \
                found = 1; \
                best = d; \
                bi = S; \
            } \
        } \
    }
#define E2CAND2(S) \
    if (lom_cld(8, (int *)&locs[S].head) == 0 && (m & loc_flags(S)) != 0) { \
        int d = dist_sq(p, S); \
        if (d < best) { \
            unsigned r; \
            E2PRED2(r, S) \
            if (r != 0) { \
                found = 1; \
                best = d; \
                bi = S; \
            } \
        } \
    }
int E2Rg::ct_ring(int p, unsigned m, int ref)
{
    int best = 99999;
    int bi = -1;
    if ((m & loc_flags(p)) != 0 && lom_cld(8, (int *)&locs[p].head) == 0) {
        unsigned r;
        E2PRED(r, p)
        if (r != 0)
            return p;
    }
    int x = p % lw;
    int y = p / lh;
    int c = 1;
    int found = 0;
    int lx, hx, ly, hy;
    do {
        lx = x - c;
        hx = x + c;
        ly = y - c;
        hy = y + c;
        if (lx < 0)
            lx = 0;
        if (hx >= lw - 1)
            hx = lw - 1;
        if (ly < 0)
            ly = 0;
        if (hy >= lh - 1)
            hy = lh - 1;
        int i;
        for (i = lx; i <= hx; i++) {
            int s = ly * lw + i;
            E2CAND(s)
            s = hy * lw + i;
            E2CAND(s)
        }
        for (i = ly; i <= hy; i++) {
            int s = i * lw + lx;
            E2CAND2(s)
            s = i * lw + hx;
            E2CAND2(s)
        }
        c++;
    } while (found == 0 && (lx != 0 || ly != 0 || hx != lw - 1 || hy != lh - 1));
    return bi;
}
