#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    Entity *seek(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
};
struct MapQL {
    int pick(int, int) __asm__("__lom_abi_4adae6eae8");
};
struct Pm {
    int *look(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct Pn {
    void go() __asm__("__ZN5E3Ord18order_apply_4f20e0Ev");
};
struct ArmyH : ArmyUnit {
    void army_guard_403180(Entity *a);
};
void ArmyH::army_guard_403180(Entity *a)
{
    Q *qt = (Q *)this;
    Entity *t;
    if (g_state.f47c9e0_call(a->owner) && ((ArmyUnit *)a)->army_helper_409b90() && (t = qt->seek(a, a->location, 4)) != 0 && (!((ArmyUnit *)t)->f420620() || !((ArmyUnit *)t)->gate_state_not_7_of()) && ((ArmyUnit *)t)->army_is_visible_to_player(a->owner)) {
        ((ArmyUnit *)qt)->army_reset_order_to_idle(a);
        lom_cst(8, &(((ArmyOrder *)this)->kind),  (0x30));
        lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(t->id))));
        return;
    }
    int *obj = ((Pm *)((char *)&g_state + ( 31288 )))->look(*(int *)((ArmyOrder *)this)->path);
    if (obj == 0) {
        ((ArmyUnit *)qt)->army_reset_order_to_idle(a);
        return;
    }
    if (((ArmyUnit *)a)->army_tu_41cdf0_2((int *)((ArmyOrder *)this)->path) == 0) {
        ((ArmyUnit *)qt)->army_reset_order_to_idle(a);
        return;
    }
    int lim = obj[(2)];
    t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t == 0 || ((ArmyUnit *)t)->f407d50() || t->owner == a->owner || (((ArmyUnit *)t)->f420620() && ((ArmyUnit *)t)->gate_state_not_7_of()) || !((ArmyUnit *)t)->army_is_visible_to_player(a->owner)) {
        int id = ((MapQL *)&g_state.map)->pick(a->owner, a->id);
        lom_cst(8, &(((ArmyOrder *)this)->target),  (id));
        t = g_state.find(id, 0);
        if (t == 0 || !((ArmyUnit *)a)->army_flag29_clear_506110(t)) {
            ((ArmyUnit *)qt)->army_reset_order_to_idle(a);
            goto idle;
        }
    }
    {
        int d = g_state.map.chebyshev(a->location, t->location);
        int dir = g_state.map.direction(a->location, t->location);
        if (dir != 8) {
            if (lim > 0 && d > lim) {
                ((ArmyUnit *)qt)->army_step_toward(a, t, d, dir, lim, t->location);
                return;
            }
            if (PF(a, int, 136) != dir) {
                ((ArmyUnit *)a)->army_tu_4193e0_3(dir);
                return;
            }
            if (((ArmyUnit *)a)->army_tu_41cdf0_2((int *)((ArmyOrder *)this)->path) == 0) {
                ((ArmyUnit *)qt)->army_reset_order_to_idle(a);
                return;
            }
            ((Pn *)((ArmyOrder *)this)->path)->go();
            return;
        }
    }
idle:
    ((ArmyUnit *)qt)->army_helper_401730(a);
}
