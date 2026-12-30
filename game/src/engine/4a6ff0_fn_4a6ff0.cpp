#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct ObsL {
    char map_same_region(int a, int b) __asm__("__ZN4G7Tb15map_same_regionEii");
};
struct Self : Map {
    int fn_4a6ff0(int from, unsigned mask, int ref);
};
int Self::fn_4a6ff0(int from, unsigned mask, int ref)
{
    int best = 99999;
    int found = -1;
    int i;
    int ok;
    if ((mask & loc_flags(from)) != 0 && locs[from].head == 0) {
        if (mask & 0x100000)
            ok = 1;
        else if ((mask & 0x40000) && (mask & 0x80000))
            ok = 1;
        else if (mask & 0x40000) {
            if (region_map.ready == 0)
                region_map.region_map_label_connectivity();
            if (from < 0 || ref < 0 || region_map.n <= from || region_map.n <= ref)
                ok = 0;
            else
                ok = region_map.arr[from].b == region_map.arr[ref].b;
        } else if (mask & 0x80000)
            ok = ((ObsL *)&region_map)->map_same_region(from, ref);
        else
            ok = 0;
        if (ok)
            return from;
    }
    for (i = 0; i < loc_count; i++) {
        if (locs[i].head == 0 && (mask & loc_flags(i))) {
            int m;
            if (mask & 0x100000)
                m = 1;
            else if ((mask & 0x40000) && (mask & 0x80000))
                m = 1;
            else if (mask & 0x40000) {
                if (region_map.ready == 0)
                    region_map.region_map_label_connectivity();
                if (i >= 0 && ref >= 0 && i < region_map.n && ref < region_map.n)
                    m = region_map.arr[i].b == region_map.arr[ref].b;
                else
                    m = 0;
            } else if (mask & 0x80000) {
                if (region_map.ready == 0)
                    region_map.region_map_label_connectivity();
                if (i >= 0 && ref >= 0 && i < region_map.n && ref < region_map.n)
                    m = region_map.arr[i].c == region_map.arr[ref].c;
                else
                    m = 0;
            } else
                m = 0;
            if (m) {
                int d = chebyshev(from, i);
                if (d < best) {
                    best = d;
                    found = i;
                }
            }
        }
    }
    return found;
}
