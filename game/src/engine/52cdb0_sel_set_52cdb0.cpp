#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct D2Hs : G12Z7 {
    char pad[0x400 - 748];
    void f52c730(int on) __asm__("__ZN4D2Bz7bt_flagEi");
};
struct __attribute__((aligned(8))) D2Un7 {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    void f41fda0() __asm__("__ZN5Ar41f16army_center_viewEv");
};
struct D2Rd {
    void f481610(int v) __asm__("__ZN10E2Gs48161013time_set_viewEi");
};
struct D2Mm {
    void f51ab30(int a, int b, int c, int d) __asm__("__ZN7E4GBase3v10Eiiii");
};
extern int g_5ae9c4;
struct __attribute__((aligned(8))) D2Gm {
    char p00[0x232a4];
    char lom_gap_0[1428]; int cur;
    char p232a8[0x23590 - 0x232a8];
    char dummy;
    int sel_set(int sel);
    void f5000f0(int v) __asm__("__ZN4D5Sc19scene_switch_5000f0Ei");
};
int D2Gm::sel_set(int sel)
{
    int isOne = g_5a7d90[local_player_record_index].f2e8 == 1;
    int r;
    D2Un7 *u;
    int pos;
    ((D2Hs *)((char *)this + cur * 0x400 + (145468)))->f52c730(0);
    cur = sel;
    if (!isOne)
        ((D2Rd *)((char *)lom_gv_5aa12c))->f481610(*(int *)((char *)this + sel * 0x400 + (146212)));
    ((D2Hs *)((char *)this + cur * 0x400 + (145468)))->f52c730(1);
    r = ((D2Hs *)((char *)this + cur * 0x400 + (145468)))->sel_get_current_army_id();
    if (r < 0) {
        if (((D2Hs *)((char *)this + cur * 0x400 + (145468)))->sel_get_current_city_id() < 0)
            ((D2Hs *)((char *)this + cur * 0x400 + (145468)))->sel_next_army();
    } else {
        u = (D2Un7 *)((G12Cb *)&g_5aa12c)->f482ac0(r, 0);
        if (g_5a7d90[local_player_record_index].f2e8 != 6 && u != 0) {
            u->f41fda0();
            pos = lom_cld(8, &(u->f1c));
            ((D2Mm *)((char *)&g_584ae8 + (12000)))->f51ab30(pos % g_5ae9c4, pos / g_5ae9c4, 0x140, 0xc0);
        }
    }
    if (!isOne)
        f5000f0(*(int *)((char *)this + cur * 0x400 + (146212)));
    return 1;
}
