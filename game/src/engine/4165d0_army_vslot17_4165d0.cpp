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
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_g4cclip.h"
#include "../../include/lom/types/c_g6sw.h"
struct Dc : G4CClip {};
struct Sub1 {
    void f42d850(Dc *, int, int) __asm__("__ZN4Self18cls7_helper_42d850EP1Pii");
    void f4b0460(Dc *, int, int) __asm__("__ZN7T4b046018cls7_helper_4b0460EP8Dc4b0460ii");
};
struct Sub2 : G6Sw {};
struct Sub3 {
    void f49cb20(int *, int *, int, int) __asm__("__ZN4G6Sw7f49cb20EPiS0_ii");
};
struct ArmyH : ArmyA {
};
struct ArmyC : ArmyH {
    virtual void vslot17(Dc *dc);
};
void ArmyC::vslot17(Dc *dc)
{
    if (PF(this, int, 2336) != 0)
        PF(this, char, 104) |= 2;
    if ((PF(this, char, 104) & 2) != 0 || PF(this, int, 40) != this->pos_x ||
        this->f18 != this->pos_y) {
        ((ArmyUnit *)this)->vslot17_call(dc);
        if (PF(this, Sub2 *, 2320) != 0) {
            Rect4 tmp;
            int yy = this->pos_y;
            int zz = PF(this, int, 2328);
            Rect4 *r = PF(this, Sub2 *, 2320)->sw_rect(&tmp, this->pos_x, zz + yy);
            dc->dirty_region_add_rect(*r);
        }
        int x = 0;
        int y = 0;
        if (PF(this, int, 2256) != 0 && PF(this, Sub3 *, 88) != 0)
            PF(this, Sub3 *, 88)->f49cb20(&x, &y, PF(this, int, 2256), -1);
        ((Sub1 *)((char *)this + ( 2248 )))->f42d850(dc, x + this->pos_x, y + this->pos_y);
        ((Sub1 *)((char *)this + ( 2224 )))->f4b0460(dc, this->pos_x, this->pos_y);
    }
}

__asm__(".weak_definition __ZTV5ArmyC");
