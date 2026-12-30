#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DArmyPair::autocalc_count_units_with_fate(int side, int val, unsigned *mask)
{
    int n = 0;
    *mask = 0;
    int *p;
    ArmyC *s;
    switch (side) {
    case 0:
        p = u;
        s = &a;
        break;
    case 1:
        p = v;
        s = &b;
        break;
    default:
        return -1;
    }
    int i = 0;
    if (0 < s->unit_count) {
        do {
            if (*p == val) {
                *mask = *mask | 1 << (i & 0x1f);
                n++;
            }
            i++;
            p++;
        } while (i < s->unit_count);
    }
    return n;
}
