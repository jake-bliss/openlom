#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
extern int g_579438[];
int Map::fn_455c60(Entity *e)
{
    int loc = e->location;
    if (loc < 0 || loc >= loc_count)
        return 99;
    unsigned lf = locs[loc].flags;
    int cls = e->class_id;
    int armed = 0;
    if (cls == 0) {
        if (e->flags & 0x8000000)
            armed = 1;
    } else if (cls == 7) {
        if (e->flags & 0x10)
            armed = 1;
    }
    int idx;
    if (lf & 0x2000)
        idx = 0;
    else if (lf & 0x4000)
        idx = 1;
    else if (lf & 0x20000)
        idx = cls == 1 ? 2 : 1;
    else if (lf & 0x8000)
        idx = (cls == 1 || armed) ? 3 : 0;
    else if (lf & 0x10000)
        idx = (cls == 1 || armed) ? 4 : 1;
    else
        idx = 5;
    return g_579438[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5739576 + lom_ix(idx) * 4) - 5771616) / 4)];
}
