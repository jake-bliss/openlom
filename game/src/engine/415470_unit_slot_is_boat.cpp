#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) P {
    char p[0x14];
    char lom_gap_0[20]; unsigned f14;
    char lom_gap_1[4]; char q[0x138 - 0x18];
    char lom_gap_2[68]; int f138;
};
struct Q {
    P *a() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct ArmyH : ArmyA {
    int unit_slot_is_boat();
};
int ArmyH::unit_slot_is_boat()
{
    P *p = ((Q *)this)->a();
    if (p->f138 > 0 && (p->f14 & 0x80000) && !(p->f14 & 0x140000))
        return 1;
    return 0;
}
