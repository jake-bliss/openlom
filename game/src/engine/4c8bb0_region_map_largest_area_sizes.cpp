#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
struct Self {
    short *recs;
    int pad4; int  pad8;
    int n;
    char lom_gap_0[4]; char lom_to_lock[LOM_SZ(0x1bc - 0x10, 456)];
    char cs[0x18];
    void region_map_largest_area_sizes(int *max_a, int *max_b);
};
void Self::region_map_largest_area_sizes(int *max_a, int *max_b)
{
    EnterCriticalSection(cs);
    int i;
    short *h = (short *)script_dbg_alloc(n * 2, script_dbg_file, 0x3fa, 0);
    memset(h, 0, n * 2);
    for (i = 0; i < n; i++) {
        int k = *(short *)((char *)recs + i * 6 + 2);
        if (k >= 0 && k < n)
            h[k]++;
    }
    *max_a = 0;
    for (i = 0; i < n; i++)
        if (*max_a < h[i])
            *max_a = h[i];
    memset(h, 0, n * 2);
    for (i = 0; i < n; i++) {
        int k = *(short *)((char *)recs + i * 6 + 4);
        if (k >= 0 && k < n)
            h[k]++;
    }
    *max_b = 0;
    for (i = 0; i < n; i++)
        if (*max_b < h[i])
            *max_b = h[i];
    ENG_FREE(h);
    LeaveCriticalSection(cs);
}
