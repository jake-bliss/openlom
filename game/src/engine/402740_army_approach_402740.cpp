#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int is_ranged() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int reach() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int p420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int p458170() __asm__("__Z16gate_state_not_7v");
    int friendly(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void stop() __asm__("__ZN4G1BT25combat_rally_group_407900Ev");
    Entity *seek(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int fight(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    int move(Entity *, Entity *, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
    void idle(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
    void init(Entity *) __asm__("__ZN9Obj4010d024army_reset_order_to_idleEP6Entity");
};
extern int g_55514c;
struct ArmyH : ArmyUnit {
    void army_approach_402740(Entity *a);
};
void ArmyH::army_approach_402740(Entity *a)
{
    Q *qt = (Q *)this;
    int lim = g_55514c;
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t == 0 || ((Q *)t)->dead() || t->owner == a->owner || !((Q *)t)->friendly(a->owner) || (((Q *)t)->p420620() && ((Q *)t)->p458170())) {
        qt->init(a);
    } else {
        int d = g_state.map.chebyshev(a->location, t->location);
        int dir = g_state.map.direction(a->location, t->location);
        if (dir != 8) {
            if (d < 2) {
                if (qt->fight(a, t, dir) == 0)
                    return;
                ((Q *)a)->state(3);
                ((Q *)a)->stop();
                return;
            }
            if (qt->move(a, t, d, dir, 1, t->location) != 0)
                return;
            if (((Q *)a)->is_ranged() != 0) {
                if (PF(a, int, 136) != dir) {
                    ((Q *)a)->turn(dir);
                    return;
                }
                int r = ((Q *)a)->reach();
                lim = g_55514c;
                if (r >= lim)
                    lim = r;
                if (d <= r) {
                    if (d < 2) {
                        ((Q *)a)->state(3);
                        return;
                    }
                    ((Q *)a)->state(4);
                    return;
                }
            }
            Entity *s = qt->seek(a, ((ArmyOrder *)this)->dest, lim);
            if (s == 0)
                return;
            lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(s->id))));
            lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(s->id))));
            return;
        }
    }
    qt->idle(a);
}
