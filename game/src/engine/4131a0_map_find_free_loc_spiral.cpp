#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct LoQ {
    int f4c6600(int) __asm__("__ZN1T17army_count_same_bEi");
    int f4c6630(int) __asm__("__ZN1T17army_count_same_cEi");
};
struct MapQL : Map {
    int map_find_free_loc_spiral(int a0, unsigned mask, int flag, int thr);
};
#define CAND(L)                                                         \
    if (locs[L].head == 0 && (mask & loc_flags(L))) {                   \
        d = dist_sq(a0, L);                                             \
        if (d < best && !((Map *)this)->map_loc_occupied_by_army(L)) {                                  \
            int v = flag ? ((LoQ *)&region_map)->f4c6600(L) : ((LoQ *)&region_map)->f4c6630(L); \
            if (v >= thr) {                                             \
                best = d;                                               \
                res = L;                                                \
                found = 1;                                              \
            }                                                           \
        }                                                               \
    }
int MapQL::map_find_free_loc_spiral(int a0, unsigned mask, int flag, int thr)
{
    int best = 0x1869f;
    int res = -1;
    int d, loc;
    if ((mask & loc_flags(a0)) && !((Map *)this)->map_loc_occupied_by_army(a0)) {
        if (locs[a0].head == 0)
            return a0;
        if (locs[a0].flags & 0xa00000)
            return a0;
    }
    int found = 0;
    int dd = a0 % lw;
    int y = a0 / lh;
    dd -= y;
    int ylo = y - 1;
    int yhi = y + 1;
    int xlo, xhi, cy0, cy1, i;
    do {
        xlo = dd + ylo;
        xhi = dd + yhi;
        cy0 = ylo;
        cy1 = yhi;
        if (xlo < 0)
            xlo = 0;
        if (xhi >= lw - 1)
            xhi = lw - 1;
        if (cy0 < 0)
            cy0 = 0;
        if (cy1 >= lh - 1)
            cy1 = lh - 1;
        for (i = xlo; i <= xhi; i++) {
            loc = cy0 * lw + i;
            CAND(loc)
            loc = cy1 * lw + i;
            CAND(loc)
        }
        for (i = cy0; i <= cy1; i++) {
            loc = i * lw + xlo;
            CAND(loc)
            loc = i * lw + xhi;
            CAND(loc)
        }
        ylo--;
        yhi++;
    } while (!found && (xlo != 0 || cy0 != 0 || xhi != lw - 1 || cy1 != lh - 1));
    if (res == -1)
        return a0;
    return res;
}
