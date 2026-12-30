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
#define LOM_BIND_13 __asm__("__ZN5ArmyC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5ArmyC7vslot15Ev")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/army_unit.h"
struct Q {
    int a(int, int, int *) __asm__("__lom_abi_b59eeafc86");
};
struct Self : ArmyA {
};
struct ArmyC : Self {
    virtual int vslot16(int *p);
};
int ArmyC::vslot16(int *p)
{
    int t[5];
    int i, k, r;
    ((ArmyUnit *)this)->vslot16_call_3(p);
    r = 0;
    if (((ArmyUnit *)this)->army_is_prisoner())
        return 0;
    for (i = 0; i < unit_count; i++) {
        if (((Q *)&slots[i])->a(id, i, t)) {
            for (k = 0; k < 5; k++)
                p[k] += t[k];
            r = 1;
        }
    }
    return r;
}

__asm__(".weak_definition __ZTV5ArmyC");
