#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#define CAND(L) \
    do { \
        int l_ = (L); \
        if (locs[l_].head == 0 && (mask & loc_flags(l_))) { \
            int d = dist_sq(from, l_); \
            if (d < best && !map_loc_occupied_by_army(l_) && !(locs[l_].flags & 0x200)) { \
                best = d; \
                found = l_; \
                hit = 1; \
            } \
        } \
    } while (0)
int MapB9::near_free(int from, unsigned mask)
{
    int i;
    int best = 99999;
    int found = -1;
    if ((mask & loc_flags(from)) && !map_loc_occupied_by_army(from) && locs[from].head == 0 && !(locs[from].flags & 0x200))
        return from;
    int hit = 0;
    int x = from % lw;
    int y = from / lh;
    int r = 1;
    int cxlo, cxhi, cylo, cyhi;
    do {
        cxlo = x - r;
        cxhi = x + r;
        cylo = y - r;
        cyhi = y + r;
        if (cxlo < 0)
            cxlo = 0;
        if (cxhi >= lw - 1)
            cxhi = lw - 1;
        if (cylo < 0)
            cylo = 0;
        if (cyhi >= lh - 1)
            cyhi = lh - 1;
        for (i = cxlo; i <= cxhi; i++) {
            CAND(cylo * lw + i);
            CAND(cyhi * lw + i);
        }
        for (i = cylo; i <= cyhi; i++) {
            CAND(i * lw + cxlo);
            CAND(i * lw + cxhi);
        }
        r++;
    } while (!hit && (cxlo != 0 || cylo != 0 || cxhi != lw - 1 || cyhi != lh - 1));
    if (found == -1)
        return from;
    return found;
}
