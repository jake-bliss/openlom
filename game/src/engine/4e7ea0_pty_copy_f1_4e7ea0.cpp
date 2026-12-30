#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
void G9Pg::f4e7ea0()
{
    int hi = map_entity_high_index;
    for (int i = g_5ae998; i <= hi; i++) {
        G9Pg *o = map_entity_table.f4f6000(i);
        if (o != 0 && *(int *)((char *)o + (8)) == 0 && *(int *)((char *)o + (144)) == *(int *)((char *)this + (144))) {
            int r = ((G9En *)((char *)o + (384)))->f525fc0();
            int s = *((char *)o + (2360));
#ifdef __LP64__
            if (r < 0)
                *lom_uref(lom_urow(this, s), 0x14) = 0;
            else
                *lom_uref(lom_urow(this, s), 0x14) = *lom_uref(lom_urow(o, 0), 0x14);
#else
            if (r < 0)
                *(int *)((char *)this + 0xd8 + s * 0x4c) = 0;
            else
                *(int *)((char *)this + 0xd8 + s * 0x4c) = *(int *)((char *)o + 0xd8);
#endif
        }
    }
}
