#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
void G9Tm::region_map_label_connectivity()
{
    EnterCriticalSection(cs);
    short t2 = 1;
    short tag = t2;
    if (region_map_alloc_work_queue()) {
        int i = 0;
        if (ac > 0) {
            int off = 0;
            do {
                a0[1 + off] = a0[1 + off] & 1;
                i++;
                off += 6;
                *(short *)(a0 - 4 + off) = 0;
            } while (i < ac);
        }
        i = 0;
        if (ac > 0) {
            int off = 0;
            do {
                if (*(short *)(a0 + 2 + off) == 0) {
                    region_map_flood_land_label(i, tag);
                    tag++;
                    if (tag <= 0) {
                        g_584ae8.f5047d0(g_55da0c);
                        tag = 1;
                    }
                }
                i++;
                off += 6;
            } while (i < ac);
        }
        i = 0;
        if (ac > 0) {
            int off = 0;
            do {
                a0[1 + off] = a0[1 + off] & 1;
                i++;
                *(short *)(a0 + 4 + off) = 0;
                off += 6;
            } while (i < ac);
        }
        i = 0;
        if (ac > 0) {
            int off = 0;
            do {
                if (*(short *)(a0 + 4 + off) == 0) {
                    region_map_flood_water_label(i, t2);
                    t2++;
                    if (t2 <= 0) {
                        g_584ae8.f5047d0(g_55d9f8);
                        t2 = 1;
                    }
                }
                i++;
                off += 6;
            } while (i < ac);
        }
        region_map_free_work_queue();
        f1b8 = 1;
    }
    LeaveCriticalSection(cs);
}
