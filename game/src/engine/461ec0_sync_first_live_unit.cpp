#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
struct G3GEList {
    ArmyUnit *f4fbe60(ArmyUnit *cur, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
struct __attribute__((aligned(8))) G3GWorld {
    char p0[0x4848];
    char lom_gap_0[11152]; G3GEList list;
    char pad[0x22c3c - 0x4848 - 1];
    char lom_gap_1[14172]; int f22c3c;
    int f22c40;
    void sync_first_live_unit();
};
void G3GWorld::sync_first_live_unit()
{
    f22c3c = 0;
    ArmyUnit *e = list.f4fbe60(0, 0);
    if (e != 0) {
        while (e != 0) {
            if (e->f407d50() == 0)
                break;
            e = list.f4fbe60(e, 0);
        }
        if (e != 0 && e->f407d50() == 0) {
            f22c40 = lom_cld(8, &(e->id));
            for (ArmyUnit *o = list.f4fbe60(0, 0); o != 0; o = list.f4fbe60(o, 0)) {
                if ((o->flags & 0x900) != 0)
                    o->army_tu_415b10(e, e->owner != o->owner);
            }
        }
    }
}
