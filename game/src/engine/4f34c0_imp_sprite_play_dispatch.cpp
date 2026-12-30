#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Dq { int f4f3550() __asm__("__ZN5G10Ob7f4f3550Ev"); };
struct G10Dp {
    char p[0x34];
    char lom_gap_0[8]; unsigned fl;
    int k38;
    char lom_gap_1[4]; char q[4];
    unsigned char *k40;
    int f4f3550() __asm__("__ZN5G10Ob7f4f3550Ev");
    int f4f35a0() __asm__("__ZN1S1fEv$0d180843");
    int imp_sprite_play_once() __asm__("__ZN5G10Ob20imp_sprite_play_onceEv");
    int imp_sprite_play_chain() __asm__("__ZN5G10Ob21imp_sprite_play_chainEv");
    int imp_sprite_play_dispatch();
};
int G10Dp::imp_sprite_play_dispatch()
{
    if (lom_cld(8, &(k38)) == 0)
        return 0;
    int r;
    switch (*k40 & 7) {
    case 0:
        r = f4f3550();
        break;
    case 1:
        return f4f35a0();
    case 2:
        r = imp_sprite_play_once();
        break;
    case 3:
        r = imp_sprite_play_chain();
        break;
    case 4:
        r = ((G10Dq *)this)->f4f3550();
        break;
    default:
        r = 0;
    }
    unsigned f = fl;
    if (r)
        f |= 0x100;
    else
        f &= ~0x100u;
    fl = f;
    return r;
}
