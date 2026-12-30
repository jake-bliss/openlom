#define LOM_BIND_0 __asm__("__ZN4Self16army_dtor_419cd0Ej")
#define LOM_BIND_1 __asm__("__ZN5ArmyC6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN5ArmyC6vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN5ArmyC6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5ArmyC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5ArmyC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN5ArmyC6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5ArmyC6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN5ArmyC6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN5ArmyC7vslot10El")
#define LOM_BIND_11 __asm__("__ZN5ArmyC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5ArmyC7vslot13Ei")
#define LOM_BIND_14 __asm__("__ZN5ArmyC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_g12sl.h"
struct ArmyC : ArmyA {
    virtual int vslot14();
};
int ArmyC::vslot14()
{
    int i, max = 1;
    for (i = 0; i < unit_count; i++)
        if (max < ((G12Sl *)&slots[i])->unit_get_sight_radius())
            max = ((G12Sl *)&slots[i])->unit_get_sight_radius();
    return max;
}

__asm__(".weak_definition __ZTV5ArmyC");
