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
#define LOM_BIND_10 __asm__("__ZN4Cls97vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls97vslot11Ev")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_T49dbe0.h"
struct __attribute__((aligned(8))) K4ad010 : T49dbe0 {
    char p[0x3c];
    char lom_gap_0[60]; int link;
};
struct T4ad010 : Entity {
    char p[0xe4 - 0x4c - 8];
    K4ad010 *e4; K4ad010  *e8;
    void b(int) __asm__("__ZN4Cls47vslot13Ei");
};
struct Cls9 : T4ad010 {
    virtual void vslot13(int id);
};
void Cls9::vslot13(int id)
{
    b(id);
#ifdef __LP64__
    if (EF(K4ad010 *, 296) != 0 && EF(K4ad010 *, 296)->link == id)
        EF(K4ad010 *, 296)->army_update_49dbe0();
    if (EF(K4ad010 *, 304) != 0 && EF(K4ad010 *, 304)->link == id)
        EF(K4ad010 *, 304)->army_update_49dbe0();
#else
    if (e4 != 0 && e4->link == id)
        e4->m();
    if (e8 != 0 && e8->link == id)
        e8->m();
#endif
}

__asm__(".weak_definition __ZTV4Cls9");
