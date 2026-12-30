#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int is_ranged() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int reach() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int pick(int) __asm__("__ZN5ArmyH18army_helper_401020EPc");
    int p420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int p458170() __asm__("__Z16gate_state_not_7v");
    int friendly(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    Entity *seek(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int fight(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    int p408a60(Entity *, Entity *) __asm__("__ZN5ArmyH21army_try_shoot_408a60EP6EntityS1_");
    int ranged(Entity *, Entity *) __asm__("__ZN5ArmyH18army_helper_4094d0EP6EntityS1_");
};
extern int g_555148;
struct ArmyH : ArmyA {
    int army_strike_403a90(Entity *a);
};
int ArmyH::army_strike_403a90(Entity *a)
{
    Q *qt = (Q *)this;
    int range;
    int r;
    if (((Q *)a)->is_ranged() != 0) {
        range = ((Q *)a)->reach();
        r = ((Q *)a)->pick(range);
    } else {
        range = 1;
        r = ((Q *)a)->pick(g_555148);
    }
    Entity *t = qt->seek(a, a->location, r);
    if (t != 0) {
        if (((Q *)t)->p420620() && ((Q *)t)->p458170())
            return 0;
        if (((Q *)t)->friendly(a->owner)) {
            lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(t->id))));
            int d = g_state.map.chebyshev(a->location, t->location);
            int dir = g_state.map.direction(a->location, t->location);
            if (dir != 8 && d <= range) {
                if (((Q *)a)->is_ranged() != 0) {
                    if (d < 2) {
                        ((Q *)a)->state(3);
                        return 1;
                    }
                    if (PF(a, int, 136) != dir) {
                        ((Q *)a)->turn(dir);
                        return 1;
                    }
                    if (g_state.f47c9e0_call(a->owner) == 0) {
                        ((Q *)a)->state(4);
                        return 1;
                    }
                    if (qt->p408a60(a, t) != 0 && qt->ranged(a, t) == 0) {
                        ((Q *)a)->state(4);
                        return 1;
                    }
                } else if (qt->fight(a, t, dir) != 0) {
                    ((Q *)a)->state(3);
                    return 1;
                }
            }
        }
    }
    return 0;
}
