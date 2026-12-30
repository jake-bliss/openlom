#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DArmyPair::autocalc_get_unit_fate(int side, int i, int *out)
{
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
        return 0;
    }
    if (i >= 0 && i < s->unit_count) {
        *out = p[i];
        return 1;
    }
    return 0;
}
