#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct D4Ct : Map {
    int map_search_rings_for_free_loc(int a, unsigned m);
};
int D4Ct::map_search_rings_for_free_loc(int a, unsigned m)
{
    int best = 0x1869f;
    int bestloc = -1;
    int found;
    int idx;
    int x;
    int x0, x1, y0, y1;
    if (m & loc_flags(a)) {
        if (!map_loc_occupied_by_army(a)) {
            Loc *t = &locs[a];
            if (lom_cld(8, (int *)&t->head) == 0) return a;
            if (!(t->flags & 0xa00000)) {
                Entity *e = loc_find_of_class(a, 1);
                if (e && (e->flags & 0x40)) return a;
            } else
                return a;
        }
    }
    found = 0;
    int cy, cx;
    cx = a % lw - (cy = a / lh);
    int ylo = cy - 1;
    int yhi = cy + 1;
    do {
        x0 = cx + ylo;
        x1 = cx + yhi;
        y0 = ylo;
        y1 = yhi;
        if (x0 < 0) x0 = 0;
        if (x1 >= lw - 1) x1 = lw - 1;
        if (ylo < 0) y0 = 0;
        if (yhi >= lh - 1) y1 = lh - 1;
        for (x = x0; x <= x1; x++) {
            idx = y0 * lw + x;
            if (lom_cld(8, (int *)&locs[idx].head) == 0 && (m & loc_flags(idx))) {
                int d = dist_sq(a, idx);
                if (d < best && !map_loc_occupied_by_army(idx)) { best = d; bestloc = idx; found = 1; }
            }
            idx = y1 * lw + x;
            if (lom_cld(8, (int *)&locs[idx].head) == 0 && (m & loc_flags(idx))) {
                int d = dist_sq(a, idx);
                if (d < best && !map_loc_occupied_by_army(idx)) { best = d; bestloc = idx; found = 1; }
            }
        }
        for (x = y0; x <= y1; x++) {
            idx = x * lw + x0;
            if (lom_cld(8, (int *)&locs[idx].head) == 0 && (m & loc_flags(idx))) {
                int d = dist_sq(a, idx);
                if (d < best && !map_loc_occupied_by_army(idx)) { best = d; bestloc = idx; found = 1; }
            }
            idx = x * lw + x1;
            if (lom_cld(8, (int *)&locs[idx].head) == 0 && (m & loc_flags(idx))) {
                int d = dist_sq(a, idx);
                if (d < best && !map_loc_occupied_by_army(idx)) { best = d; bestloc = idx; found = 1; }
            }
        }
        ylo--;
        yhi++;
    } while (!found && (x0 != 0 || y0 != 0 || x1 != lw - 1 || y1 != lh - 1));
    if (bestloc == -1) return a;
    return bestloc;
}
