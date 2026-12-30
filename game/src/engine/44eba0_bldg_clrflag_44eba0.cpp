#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4City6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN4City7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4City7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN4City7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN4City7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN4City7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN4City7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
struct City : Entity {
    virtual int vslot6(int a);
};
int City::vslot6(int a)
{LOM_UNSHIFTED("src/eng/44eba0_bldg_clrflag_44eba0.cpp: view parted base: T:Self@src/eng/44eba0_bldg_clrflag_44eba0.cpp + 0x0 as T:Entity@src/eng/44eba0_bldg_clrflag_44eba0.cpp");
    if (flags & 8) {
        flags &= ~8;
        vslot11();
        return 1;
    }
    return 0;
}

__asm__(".weak_definition __ZTV4City");
