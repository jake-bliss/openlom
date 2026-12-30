#define LOM_BIND_0 __asm__("__ZN7T47e99020follower_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4Cls76vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN4Cls76vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls76vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls76vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls76vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls76vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls76vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls76vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN4Cls77vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls77vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls77vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_17 __asm__("__ZN4Cls77vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_g4cclip.h"
#include "../../include/lom/types/c_g6sw.h"
#include "../../include/lom/types/battle_figure.h"
struct Spr : G6Sw {};
struct Dc : G4CClip {
    void b(Dc *, int, int);
};
struct Part {
    void c(Dc *, int, int) __asm__("__ZN4Self18cls7_helper_42d850EP1Pii");
};
struct Part2 {
    void c(Dc *, int, int) __asm__("__ZN7T4b046018cls7_helper_4b0460EP8Dc4b0460ii");
};
struct Self : BattleFigure {
    void m4fd4d0(Dc *) __asm__("__ZN7Holder67vslot17EP2Dc");
};
struct Cls7 : Self {
    virtual void vslot17(Dc *dc);
};
void Cls7::vslot17(Dc *dc)
{
    if ((f34 & 2) != 0 || f14 != pos_x || f18 != pos_y) {
        m4fd4d0(dc);
        if (fb8 != 0) {
            Rect4 tmp;
            int yy = pos_y;
            yy += fbc;
            Rect4 *p = fb8->sw_rect(&tmp, pos_x, yy);
            dc->dirty_region_add_rect(*p);
        }
        int x = 0;
        int y = 0;
        if (f98 != 0 && PF(this, Spr *, 88) != 0)
            PF(this, Spr *, 88)->f49cb20(&x, &y, f98, -1);
        ((Part *)((char *)this + ( 240 )))->c(dc, x + pos_x, y + pos_y);
        ((Part2 *)((char *)this + ( 216 )))->c(dc, pos_x, pos_y);
    }
}

__asm__(".weak_definition __ZTV4Cls7");
