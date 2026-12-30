#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int f4205e0() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int f420600() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f5071c0(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    void f4193e0(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void f407900() __asm__("__ZN4G1BT25combat_rally_group_407900Ev");
};
extern int g_55514c;
struct ArmyH : ArmyUnit {
    void army_helper_402330(Entity *a);
    Entity *f401810(Entity *, int, int) __asm__("__lom_abi_119ccd6d43");
    int f4019f0(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    Entity *f401760(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int f409bc0(Entity *, int) __asm__("__lom_abi_f5e1042a94");
};
void ArmyH::army_helper_402330(Entity *a)
{
    int lim;
    int rng;
    if (((Q *)a)->f4205e0() != 0) {
        lim = ((Q *)a)->f420600();
        rng = lim;
        if (lim < g_55514c)
            rng = g_55514c;
    } else {
        lim = 1;
        rng = g_55514c;
    }
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t != 0) {
        if (((~t->flags & 0x100) == 0) && g_state.f47c9e0_call(a->owner) == 0 && ((Q *)a)->f4205e0() == 0) {
            if (((ArmyUnit *)this)->army_pick_ally_409ca0(a, t) != 0)
                return;
        } else if (((Q *)t)->f407d50() == 0 && t->owner != a->owner && ((Q *)t)->f5071c0(a->owner) != 0 && (((Q *)t)->f420620() == 0 || ((Q *)t)->f458170() == 0)) {
            int la = a->location;
            int le = t->location;
            if (!same_region(PF(a, unsigned, 168), la, le) && g_state.f47c9e0_call(a->owner) != 0 && ((Q *)a)->f4205e0() == 0) {
                Entity *b = f401810(a, ((ArmyOrder *)this)->dest, 100);
                if (b != 0) {
                    lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(b->id))));
                    lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(b->id))));
                    return;
                }
            }
            int d = g_state.map.chebyshev(a->location, t->location);
            int dir = g_state.map.direction(a->location, t->location);
            if (dir == 8)
                goto stop;
            if (d > lim) {
                if (((ArmyUnit *)this)->army_step_toward(a, t, d, dir, lim, t->location) != 0)
                    return;
                Entity *n = f401760(a, ((ArmyOrder *)this)->dest, rng);
                if (n == 0)
                    return;
                lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(n->id))));
                lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(n->id))));
                return;
            }
            if (((Q *)a)->f4205e0() == 0) {
                if (f4019f0(a, t, dir) == 0)
                    return;
            } else {
                if (PF(a, int, 136) != dir) {
                    ((Q *)a)->f4193e0(dir);
                    return;
                }
                if (d >= 2) {
                    if (g_state.f47c9e0_call(a->owner) != 0) {
                        if (f409bc0(a, d) != 0) {
                            lom_cst(8, &(((ArmyOrder *)this)->kind),  (0x30));
                            return;
                        }
                        if (((ArmyUnit *)this)->army_try_shoot_408a60(a, t) == 0)
                            return;
                        if (((ArmyUnit *)this)->army_helper_4094d0(a, t) != 0)
                            return;
                    }
                    ((Q *)a)->f41efa0(4);
                    ((Q *)a)->f407900();
                    return;
                }
            }
            ((Q *)a)->f41efa0(3);
            ((Q *)a)->f407900();
            return;
        }
    }
    ((ArmyUnit *)this)->army_reset_order_to_idle(a);
stop:
    ((ArmyUnit *)this)->army_helper_401730(a);
}
