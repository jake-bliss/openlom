#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D2Un3 : ArmyUnit {
    int f407d80() __asm__("__ZN4G1BT22army_flag_bit11_407d80Ev");
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    void f41ed80(int v) __asm__("__ZN7A41ed8016army_play_speechEi");
};
struct D2Bz : G12Bt {
    D2Un3 *f52be20() __asm__("__ZN4D2Bq7bt_pickEv");
    void bt_flag(int on);
};
void D2Bz::bt_flag(int on)
{LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted type: V:__ZN4D2Bz7bt_flagEi:c:98490@src/eng/52c730_bt_flag_52c730.cpp + 0x0 as T:E7@src/eng/417930_army_tu_417930.cpp");
    int z[4];
    *(volatile int *)&z[0] = 0;
    *(volatile int *)&z[1] = 0;
    *(volatile int *)&z[2] = 0;
    *(volatile int *)&z[3] = 0;
    int *p = (int *)((char *)this + 0x18);
    int n = 0x1e;
    do {
        D2Un3 *a = (D2Un3 *)((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
        lom_uptr u;
        if (a != 0) {
            if (on == 0) {
                a->flags &= 0xffffffdf;
            } else {
                a->flags |= 0x20;
                if (a->owner == g_5a7d90[local_player_record_index].f0) {
                    D2Un3 *c = f52be20();
                    if (c != 0) {
                        if (c->f407d80() == 0) {
                            if (c->army_is_prisoner() == 0)
                                c->f41ed80(0x17);
                        }
                    }
                }
            }
            a->f34 |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 2);
        if (u != 0) {
            lom_cst(8, &(((D2Un3 *)u)->flags),  (on == 0 ? ((D2Un3 *)u)->flags & 0xfffffffd : ((D2Un3 *)u)->flags | 2));
            ((D2Un3 *)u)->f34 |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 3);
        if (u != 0) {
            lom_cst(8, &(((D2Un3 *)u)->flags),  (on == 0 ? ((D2Un3 *)u)->flags & 0xfffffffd : ((D2Un3 *)u)->flags | 2));
            ((D2Un3 *)u)->f34 |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 1);
        if (u != 0) {
            lom_cst(8, &(((D2Un3 *)u)->flags),  (on == 0 ? ((D2Un3 *)u)->flags & 0xfffffffd : ((D2Un3 *)u)->flags | 2));
            ((D2Un3 *)u)->f34 |= 2;
        }
        p += 3;
        n--;
    } while (n != 0);
    if (on != 0)
        ((Map *)&g_5ae958)->fn_4a90b0(owner);
}
