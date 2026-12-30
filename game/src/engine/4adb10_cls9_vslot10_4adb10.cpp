#define LOM_BIND_0 __asm__("__ZN7T4b020019missile_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls96vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls96vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls96vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls96vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls96vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls96vslot9EPv")
#define LOM_BIND_11 __asm__("__ZN4Cls97vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls97vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/units/unit_classes.h"
struct T4adb10 : Entity {
    void m(int);
};
#ifdef __LP64__
struct __attribute__((aligned(8))) Self {
    void missile_read_fields(void *);
char lom_gap_0[8]; };
#endif
struct Cls9 : T4adb10 {
    virtual int vslot10(lom_iptr a);
};
int Cls9::vslot10(lom_iptr a)
{
#ifdef __LP64__
    ((Self *)this)->missile_read_fields((void *)a);
#else
    m(a);
#endif
    lom_delete(this);
    return 1;
}

__asm__(".weak_definition __ZTV4Cls9");
