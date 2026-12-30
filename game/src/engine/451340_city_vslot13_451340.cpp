#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4City6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN4City7vslot11Ev")
#define LOM_BIND_13 __asm__("__ZN4City7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN4City7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN4City7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN4City7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
struct Sub13 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(int a);
};
struct T451340 : Entity {
    void base(int a) __asm__("__ZN4Cls47vslot13Ei");
};
struct City : T451340 {
    virtual void vslot13(int a);
};
void City::vslot13(int a)
{LOM_UNSHIFTED("src/eng/451340_city_vslot13_451340.cpp: view parted base: T:ArmyA@src/eng/451340_city_vslot13_451340.cpp + 0x0 as T:Entity@src/eng/451340_city_vslot13_451340.cpp");
    flags |= 8;
    base(a);
    if (city_army != 0)
        ((Sub13 *)city_army)->v13(a);
}

__asm__(".weak_definition __ZTV4City");
