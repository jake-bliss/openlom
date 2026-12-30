#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
G9V2 G9Lt::f4ea470(int idx, int kind)
{
    G9V2 v;
    unsigned u = 0;
    if (kind <= 3 && (idx < 0 || idx >= n20c)) {
        v.t = 1;
        v.p = 0;
        return v;
    }
    switch (kind) {
    case 0:
        v.t = 1;
        v.p = r[idx].x0;
        return v;
    case 1:
        v.t = 1;
        v.p = r[idx].x4;
        return v;
    case 2:
    case 3:
        v.t = 1;
        v.p = r[idx].x8;
        return v;
    case 4:
        v.t = 1;
        v.p = n20c;
        return v;
    case 5:
        v.t = 1;
        v.p = a0;
        return v;
    case 6:
        v.t = 1;
        v.p = a4;
        return v;
    case 7:
        v.t = 1;
        v.p = a8;
        return v;
    case 8:
        v.t = n210;
        v.p = n214;
        return v;
    case 9:
        u = ui_selection_box_get_mask();
    }
    v.t = 1;
    v.p = u;
    return v;
}
