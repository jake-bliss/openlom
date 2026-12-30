#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Lt::f4ea340(int idx, int kind, unsigned type, lom_iptr val)
{
    int v;
    n22c = 1;
    switch (type & 0xff) {
    case 4:
        v = (int)*(float *)&val;
        break;
    case 2:
        v = LOM_SZ32(val) >> 8;
        break;
    case 1:
        v = LOM_SZ32(val);
        break;
    default:
        if (kind != 8)
            return;
        v = kind;
    }
    if (kind > 3 || (idx >= 0 && idx < n20c)) {
        switch (kind) {
        case 0: r[idx].x0 = v; return;
        case 1: r[idx].x4 = v; return;
        case 2:
        case 3: r[idx].x8 = v; return;
        case 4:
            if (v >= 0 && v < 0x20) {
                n20c = v;
                return;
            }
            break;
        case 5: a0 = v; return;
        case 6: a4 = v; return;
        case 7: a8 = v; return;
        case 8:
            n210 = type;
            n214 = val;
            return;
        case 9: ui_selection_box_set_mask(v);
        }
    }
}
