#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Fx {
    int f532820(int, int, int, int, int) __asm__("__lom_abi_cc8a00dc36");
};
struct Qe {
    int f4205e0() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int f420600() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
    int f506110(Entity *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
    void f4193e0(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    Fx *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct ArmyH : ArmyUnit {
    void army_attack_step_408870(Entity *a);
    Entity *f401760(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int f4019f0(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
};
void ArmyH::army_attack_step_408870(Entity *a)
{
    int range, d, dir;
    if (((Qe *)a)->f4205e0() != 0)
        range = ((Qe *)a)->f420600();
    else
        range = 1;
    Entity *t = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (t != 0) {
        if (((Qe *)t)->f407d50() == 0 && t->owner != a->owner &&
            (((Qe *)t)->f420620() == 0 || ((Qe *)t)->f458170() == 0) && ((Qe *)a)->f506110(t) != 0 &&
            g_state.map.chebyshev(a->location, t->location) <= range) {
        } else {
            t = 0;
        }
    }
    if (t == 0)
        t = f401760(a, a->location, range);
    if (t != 0 && (((Qe *)t)->f420620() == 0 || ((Qe *)t)->f458170() == 0)) {
        d = g_state.map.chebyshev(a->location, t->location);
        dir = g_state.map.direction(a->location, t->location);
        if (dir == 8) {
            ((ArmyUnit *)this)->army_helper_401730(a);
            return;
        }
        if (d > range)
            return;
        if (((Qe *)a)->f4205e0() != 0) {
            if (PF(a, int, 136) != dir) {
                ((Qe *)a)->f4193e0(dir);
                return;
            }
            if (d < 2) {
                ((Qe *)a)->f41efa0(3);
                return;
            }
            if (g_state.f47c9e0_call(a->owner) == 0) {
                ((Qe *)a)->f41efa0(4);
                return;
            }
            if (((Qe *)a)->map_get()->f532820(a->location, PF(a, int, 2356), t->location, PF(t, int, 2356), 0x3f000000) != 0)
                ((Qe *)a)->f41efa0(4);
        } else if (f4019f0(a, t, dir) != 0) {
            ((Qe *)a)->f41efa0(3);
        }
    } else {
        ((ArmyUnit *)this)->army_helper_401730(a);
    }
}
