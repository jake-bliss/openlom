#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) P {
    char p[0x164];
    char lom_gap_0[100]; int kind;
};
struct Q {
    P *a() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct ArmyH : ArmyA {
    char *army_helper_401020(char *a);
};
char *ArmyH::army_helper_401020(char *a)
{
    if (owner == 15) {
        P *p = ((Q *)&PF(this, char, 384))->a();
        if (p != 0) {
            switch (p->kind) {
            case 5:
            case 12:
            case 21:
            case 34:
                return (LOM_UNSHIFTED("src/eng/401020_army_helper_401020.cpp:22: +: object of unknown layout"), a + 8);
            case 3:
            case 4:
            case 10:
            case 11:
            case 20:
            case 22:
            case 24:
            case 25:
            case 26:
            case 31:
            case 35:
            case 36:
                return (LOM_UNSHIFTED("src/eng/401020_army_helper_401020.cpp:35: +: object of unknown layout"), a + 6);
            default:
                return (LOM_UNSHIFTED("src/eng/401020_army_helper_401020.cpp:37: +: object of unknown layout"), a + 4);
            }
        }
    }
    return a;
}
