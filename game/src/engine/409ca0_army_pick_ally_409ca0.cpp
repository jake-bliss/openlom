#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
extern int g_555148;
struct ArmyH : ArmyUnit {
    int army_pick_ally_409ca0(Entity *a, Entity *b);
    Entity *f401760(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
};
int ArmyH::army_pick_ally_409ca0(Entity *a, Entity *b)
{
    if (((ArmyUnit *)a)->f4205e0() != 0)
        return 0;
    int r = ((ArmyUnit *)a)->army_helper_401020(g_555148);
    lom_cst(8, &(((ArmyOrder *)this)->dest),  (lom_cld(8, &(a->location))));
    Entity *t = f401760(a, a->location, r);
    if (t != 0 && (((ArmyUnit *)t)->f420620() == 0 || ((ArmyUnit *)t)->gate_state_not_7_of() == 0) && ((ArmyUnit *)t)->army_is_visible_to_player(a->owner) != 0) {
        lom_cst(8, &(((ArmyOrder *)this)->target),  (lom_cld(8, &(t->id))));
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(t->id))));
        return 1;
    }
    int hi = g_state.map.table.max_used;
    int best = -1;
    int bestd = 9999;
    int i = 0;
    if (hi >= 0) {
        do {
            Entity *e = g_state.map.table.get(i);
            if (e != 0 && e->class_id == 0 && e->owner == b->owner &&
                PF(e, char, 2360) == PF(b, char, 2360) && ((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0 &&
                ((ArmyUnit *)e)->army_is_visible_to_player(a->owner) != 0) {
                if (best == -1) {
                    best = lom_cld(8, &(e->id));
                    bestd = g_state.map.dist_sq(a->location, e->location);
                } else {
                    int d = g_state.map.dist_sq(a->location, e->location);
                    if (d < bestd) {
                        best = lom_cld(8, &(e->id));
                        bestd = d;
                    }
                }
            }
            i++;
        } while (i <= hi);
    }
    if (best != -1) {
        lom_cst(8, &(((ArmyOrder *)this)->target),  (best));
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (best));
        return 1;
    }
    return 0;
}
