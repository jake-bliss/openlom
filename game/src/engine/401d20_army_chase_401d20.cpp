#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int is_ranged() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int reach() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int pick(int) __asm__("__ZN5ArmyH18army_helper_401020EPc");
    int p420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int p458170() __asm__("__Z16gate_state_not_7v");
    int friendly(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void stop() __asm__("__ZN4G1BT25combat_rally_group_407900Ev");
    Q *get() __asm__("__ZN4G9Ct7map_getEv");
    int h(int, int, int, int, int) __asm__("__lom_abi_cc8a00dc36");
    Entity *seek(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int fight(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    int ranged(Entity *, Entity *) __asm__("__ZN5ArmyH18army_helper_4094d0EP6EntityS1_");
    void idle(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
};
extern int g_555148;
struct ArmyH : ArmyUnit {
    void army_chase_401d20(Entity *a);
};
void ArmyH::army_chase_401d20(Entity *a)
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
    lom_cst(8, &(((ArmyOrder *)this)->dest),  (lom_cld(8, &(a->location))));
    Entity *t = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (t != 0) {
        if (((Q *)t)->dead() || t->owner == a->owner || (((Q *)t)->p420620() && ((Q *)t)->p458170()) || !((Q *)t)->friendly(a->owner) || g_state.map.chebyshev(((ArmyOrder *)this)->dest, t->location) > r)
            t = 0;
    }
    if (t == 0) {
        t = qt->seek(a, ((ArmyOrder *)this)->dest, r);
        if (t == 0)
            goto fallback;
    }
    if ((!((Q *)t)->p420620() || !((Q *)t)->p458170()) && ((Q *)t)->friendly(a->owner)) {
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(t->id))));
        int d = g_state.map.chebyshev(a->location, t->location);
        int dir = g_state.map.direction(a->location, t->location);
        if (dir != 8 && d <= range) {
            if (((Q *)a)->is_ranged() != 0) {
                if (PF(a, int, 136) != dir) {
                    ((Q *)a)->turn(dir);
                    return;
                }
                if (d >= 2) {
                    if (g_state.f47c9e0_call(a->owner) == 0) {
                        ((Q *)a)->state(4);
                        return;
                    }
                    if (((Q *)a)->get()->h(a->location, PF(a, int, 2356), t->location, PF(t, int, 2356), 0x3f000000)) {
                        if (qt->ranged(a, t) != 0)
                            return;
                        ((Q *)a)->state(4);
                        ((Q *)a)->stop();
                        return;
                    }
                    goto fallback;
                }
            } else if (qt->fight(a, t, dir) == 0)
                return;
            ((Q *)a)->state(3);
            if (g_state.f47c9e0_call(a->owner) == 0)
                return;
            ((Q *)a)->stop();
            return;
        }
    }
fallback:
    qt->idle(a);
}
