#define LOM_BIND_0 __asm__("__ZN7T4b020019missile_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls96vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls96vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls96vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls96vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls96vslot9EPv")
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
#include "../../include/lom/types/c_g6sw.h"
struct Spr : G6Sw {};
struct Cls9 : Entity {
    virtual int vslot3(int *q);
};
int Cls9::vslot3(int *q)
{LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp: view parted base: T:Self@src/eng/4ad2b0_rect_hit_4ad2b0.cpp + 0x0 as T:Entity@src/eng/4ad2b0_rect_hit_4ad2b0.cpp");
    Rect4 a, b;
    if (PF(this, Spr *, 88) != 0 && ((Entity *)this)->id >= 0) {
        PF(this, Spr *, 88)->sw_rect(&a, ((Entity *)this)->pos_x, ((Entity *)this)->pos_y);
        if (a.c >= q[0] && a.d >= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:18: []: object of unknown layout"), q[1]) && a.a <= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:18: []: object of unknown layout"), q[2]) && a.b <= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:18: []: object of unknown layout"), q[3]))
            return 1;
        if (PF(this, Spr *, 296) != 0) {
            a = *PF(this, Spr *, 296)->sw_rect(&b, ((Entity *)this)->pos_x, PF(this, int, 288) + ((Entity *)this)->pos_y);
            if (a.c >= q[0] && a.d >= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:22: []: object of unknown layout"), q[1]) && a.a <= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:22: []: object of unknown layout"), q[2]) && a.b <= (LOM_UNSHIFTED("src/eng/4ad2b0_rect_hit_4ad2b0.cpp:22: []: object of unknown layout"), q[3]))
                return 1;
        }
    }
    return 0;
}

__asm__(".weak_definition __ZTV4Cls9");
