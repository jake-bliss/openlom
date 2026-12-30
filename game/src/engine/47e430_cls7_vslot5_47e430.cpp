#define LOM_BIND_0 __asm__("__ZN7T47e99020follower_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4Cls76vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN4Cls76vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls76vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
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
#define LOM_BIND_16 __asm__("__ZN4Cls77vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN4Cls77vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/battle_figure.h"

#include "../../include/lom/types/army_unit.h"
struct Spr {
    void ph(int, int, int, int, int) __asm__("__ZN4E2Ip15imp_draw_49cd80Ejjiii");
};
struct Part {
    void a(Spr *, int, int, int) __asm__("__ZN4Self18army_helper_42d9f0EP1Oiii");
    void b(int, int, int, int) __asm__("__ZN7T4b056018army_helper_4b0560Eiiii");
    void d(int, int, int, int) __asm__("__ZN7T4b05b018army_helper_4b05b0Eiiii");
    void c(Spr *, int, int, int) __asm__("__ZN4Self18army_helper_42d910EP1Oiii");
};
extern int map_view_mode;
struct Self : Entity {
    void m4f68b0(int, int, int, void *) __asm__("__ZN4Self11entity_drawEjjiP2Pr");
};
struct Cls7 : Self {
    virtual int vslot5(int x, int y, int z);
};
int Cls7::vslot5(int x, int y, int z)
{
    if (map_view_mode != 2 && (PF(this, unsigned char, 96) & 0x32) == 0)
        return 0;
    ArmyUnit *u = g_state.find_unit(figure().f44, 0);
    if (u == 0)
        return 0;
    int k = u->f420490();
    if (k == 0)
        return 0;
    if ((this->flags & 0x40) != 0)
        k = 3;
    lom_cst(8, &(f14),  (x));
    lom_cst(8, &(f18),  (y));
    if ((this->flags & 0x80) != 0) {
        if (PF(this, Spr *, 312) != 0) {
            PF(this, Spr *, 312)->ph(x, PF(this, int, 320) + y, -1, 0, 2);
            return 1;
        }
    } else {
        if (k == 2 && PF(this, Spr *, 312) != 0)
            PF(this, Spr *, 312)->ph(x, PF(this, int, 320) + y, -1, 0, k);
        if ((PF(this, unsigned char, 96) & 2) == 0)
            ((Part *)((char *)this + ( 240 )))->a(PF(this, Spr *, 88), x, y, k);
        ((Part *)((char *)this + ( 216 )))->b(x, y, PF(this, int, 112), k);
        if ((PF(this, unsigned char, 96) & 2) == 0)
            m4f68b0(x, y, k, PF(this, void *, 328));
        ((Part *)((char *)this + ( 216 )))->d(x, y, PF(this, int, 112), k);
        if ((PF(this, unsigned char, 96) & 2) == 0)
            ((Part *)((char *)this + ( 240 )))->c(PF(this, Spr *, 88), x, y, k);
    }
    return 1;
}

__asm__(".weak_definition __ZTV4Cls7");
