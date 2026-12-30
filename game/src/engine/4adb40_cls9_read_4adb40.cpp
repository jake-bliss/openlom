#define LOM_BIND_0 __asm__("__ZN7T4b020019missile_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls96vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls96vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls96vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls96vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls96vslot8EPv")
#define LOM_BIND_10 __asm__("__ZN4Cls97vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls97vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls97vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#ifdef __LP64__
struct __attribute__((aligned(8))) Self {
    void missile_read_fields(void *);
char lom_gap_0[8]; };
#endif
struct T4adb40 : Entity {
    void m(int);
};
struct Cls9 : T4adb40 {
    virtual int vslot9(void *a);
};
int Cls9::vslot9(void *a)
{LOM_UNSHIFTED("src/eng/4adb40_cls9_read_4adb40.cpp: view parted base: T:T4adb40@src/eng/4adb40_cls9_read_4adb40.cpp + 0x0 as T:Entity@src/eng/4adb40_cls9_read_4adb40.cpp");
#ifdef __LP64__
    ((Self *)this)->missile_read_fields(a);
#else
    m((int)a);
#endif
    g_state.map.insert_entity(this, location);
    vslot11();
    return 1;
}

__asm__(".weak_definition __ZTV4Cls9");
