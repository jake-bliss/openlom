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
#define LOM_BIND_11 __asm__("__ZN5ArmyC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5ArmyC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5ArmyC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5ArmyC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/army_unit.h"
struct Q : ArmyUnit {
    void a(int);
};
struct QG {
    void m(int *) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
extern QG path_step_pool;
#ifdef __LP64__
struct ArmyR {
    void army_read(void *);
};
#endif
struct ArmyC : ArmyA {
    virtual int vslot10(lom_iptr a);
};
int ArmyC::vslot10(lom_iptr a)
{
#ifdef __LP64__
    ((ArmyR *)this)->army_read((void *)a);
#else
    ((Q *)this)->a(a);
#endif
    if (PF(this, int, 2184) >= 0)
        path_step_pool.m(&PF(this, int, 2184));
    if (g_sort_mode == 2)
        ((Q *)this)->army_tu_414430();
    else if (((Q *)this)->army_count_boats() > 0)
        ((Q *)this)->army_tu_413550();
    else
        ((Q *)this)->army_tu_413b30();
    ((Q *)this)->army_tu_4117f0_2(1);
    lom_delete(this);
    return 1;
}

__asm__(".weak_definition __ZTV5ArmyC");
