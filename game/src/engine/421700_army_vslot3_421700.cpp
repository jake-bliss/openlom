#define LOM_BIND_0 __asm__("__ZN4Self16army_dtor_419cd0Ej")
#define LOM_BIND_1 __asm__("__ZN5ArmyC6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN5ArmyC6vslot2Eii")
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
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_g6sw.h"
struct G6SwI : G6Sw {
    int *sw_rect(int *, int, int) __asm__("__ZN4I5Sw7sw_rectEPiii");
};
#include "../../include/lom/types/army_unit.h"
struct ArmyH : ArmyA {
};
struct ArmyC : ArmyH {
    virtual int vslot3(int *r);
};
int ArmyC::vslot3(int *r)
{
    if (((ArmyUnit *)this)->vslot3_call(r) != 0)
        return 1;
    if (((ArmyUnit *)((char *)this + ( 2224 )))->cls7_helper_4b0860(r, this->pos_x, this->pos_y) != 0)
        return 1;
    if (((ArmyUnit *)((char *)this + ( 2248 )))->fx_set_intersects_rect(r, this->pos_x, this->pos_y) != 0)
        return 1;
    if (PF(this, G6SwI *, 2320) != 0) {
        int b[4];
        PF(this, G6SwI *, 2320)->sw_rect(b, this->pos_x, PF(this, int, 2328) + this->pos_y);
        if (b[2] >= r[0] && b[3] >= (LOM_UNSHIFTED("src/eng/421700_army_vslot3_421700.cpp:39: []: object of unknown layout"), r[1]) && b[0] <= (LOM_UNSHIFTED("src/eng/421700_army_vslot3_421700.cpp:39: []: object of unknown layout"), r[2]) && b[1] <= (LOM_UNSHIFTED("src/eng/421700_army_vslot3_421700.cpp:39: []: object of unknown layout"), r[3]))
            return 1;
    }
    return 0;
}

__asm__(".weak_definition __ZTV5ArmyC");
