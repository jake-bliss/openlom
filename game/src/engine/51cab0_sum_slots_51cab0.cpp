#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/types/c_G11U.h"
struct D2Sl : G11U {
    void sum_slots_51cab0(G9Ob *o, unsigned mask, int *a, int *b, int *c);
};
void D2Sl::sum_slots_51cab0(G9Ob *o, unsigned mask, int *a, int *b, int *c)
{
    int i;
    *a = 0;
    *b = 0;
    *c = 0;
    for (i = 0; i < 16; i++) {
        if (mask & diplomacy_get_relationship(i)) {
            int x, y, z;
            o->map_region_get_strengths(i, &x, &y, &z);
            *a += x;
            *b += y;
            *c += z;
        }
    }
}
