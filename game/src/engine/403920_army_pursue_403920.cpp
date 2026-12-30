#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int is_ranged() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int reach() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    int fight(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    int move(Entity *, Entity *, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
    void idle(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
    int p408a60(Entity *, Entity *) __asm__("__ZN5ArmyH21army_try_shoot_408a60EP6EntityS1_");
    int ranged(Entity *, Entity *) __asm__("__ZN5ArmyH18army_helper_4094d0EP6EntityS1_");
};
struct ArmyH : ArmyA {
    void army_pursue_403920(Entity *a);
};
void ArmyH::army_pursue_403920(Entity *a)
{
    Q *qt = (Q *)this;
    int range;
    if (((Q *)a)->is_ranged() != 0)
        range = ((Q *)a)->reach();
    else
        range = 1;
    Entity *t = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (t != 0 && ((~t->flags & 0x100) == 0 || t->owner == a->owner)) {
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (-1));
        return;
    }
    int d = g_state.map.chebyshev(a->location, t->location);
    int dir = g_state.map.direction(a->location, t->location);
    if (dir == 8) {
        qt->idle(a);
        return;
    }
    if (d <= range) {
        if (((Q *)a)->is_ranged() != 0) {
            if (PF(a, int, 136) != dir) {
                ((Q *)a)->turn(dir);
                return;
            }
            if (d < 2) {
                ((Q *)a)->state(3);
                return;
            }
            if (g_state.f47c9e0_call(a->owner) == 0) {
                ((Q *)a)->state(4);
                return;
            }
            if (qt->p408a60(a, t) != 0 && qt->ranged(a, t) == 0) {
                ((Q *)a)->state(4);
                return;
            }
        } else if (qt->fight(a, t, dir) != 0) {
            ((Q *)a)->state(3);
            return;
        }
    } else
        qt->move(a, t, d, dir, range, t->location);
}
