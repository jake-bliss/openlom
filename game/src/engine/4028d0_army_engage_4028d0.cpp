#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int is_ranged() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int reach() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int friendly(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    int fight(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    int move(Entity *, Entity *, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
    void idle(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
};
struct MapQL {
    int pick(int, int) __asm__("__lom_abi_4adae6eae8");
};
struct ArmyH : ArmyA {
    void army_engage_4028d0(Entity *a);
};
void ArmyH::army_engage_4028d0(Entity *a)
{
    int range;
    if (((Q *)a)->is_ranged() != 0)
        range = ((Q *)a)->reach();
    else
        range = 1;
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t == 0 || ((Q *)t)->dead() || t->owner == a->owner || !((Q *)t)->friendly(a->owner)) {
        lom_cst(8, &(((ArmyOrder *)this)->target),  (((MapQL *)&g_state.map)->pick(a->owner, a->id)));
        return;
    }
    int d = g_state.map.chebyshev(a->location, t->location);
    int dir = g_state.map.direction(a->location, t->location);
    if (dir == 8) {
        ((Q *)this)->idle(a);
        return;
    }
    if (d <= range) {
        if (((Q *)a)->is_ranged() != 0) {
            if (PF(a, int, 136) != dir) {
                ((Q *)a)->turn(dir);
                return;
            }
        } else if (((Q *)this)->fight(a, t, dir) == 0)
            return;
        ((Q *)a)->state(0xe);
        return;
    }
    ((Q *)this)->move(a, t, d, dir, range, t->location);
}
