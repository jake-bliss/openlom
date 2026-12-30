#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) P {
    char p[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char q[0x164 - 0x20];
    char lom_gap_2[68]; int kind;
};
struct Q {
    P *a() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct ArmyH : ArmyA {
    int cls9_helper_40a9a0();
};
int ArmyH::cls9_helper_40a9a0()
{
    P *p = ((Q *)&PF(this, char, 384))->a();
    return p->kind == 0x16 && p->f1c == 3;
}
