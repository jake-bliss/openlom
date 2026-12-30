#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_g12sl.h"
struct ArmyH : ArmyA {
    int army_find_ally_407a10();
};
int ArmyH::army_find_ally_407a10()
{
    int ret = 0;
    int found = 0;
    if (((G12Sl *)&PF(this, char, 384))->f525fc0() == 0)
        return 0;
    int lim = g_state.map.table.max_used;
    int best = -1;
    int bestd = 9999;
    Entity *last;
    if (lim >= 0) {
        int i = 0;
        do {
            Entity *e = g_state.map.table.get(i);
            if (e != 0 && e->class_id == 0) {
                last = e;
                if (e->owner == this->owner) {
                    if (((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0 && PF(e, int, 200) != 0x32 &&
                        PF(e, char, 2360) == PF(this, char, 2360) && PF(e, int, 200) != 1) {
                        lom_cst(8, &(this->f68),  ((lom_cld(8, &PF(e, int, 200)))));
                        lom_cst(8, &(this->f6c),  ((lom_cld(8, &PF(e, int, 208)))));
                        lom_cst(8, &(this->f70),  ((lom_cld(8, &PF(e, int, 216)))));
                        lom_cst(8, &(this->f74),  ((lom_cld(8, &PF(e, int, 224)))));
                        ret = 1;
                        lom_cst(8, &(PF(e, int, 240)),  (0));
                        return ret;
                    }
                    if (PF(e, int, 200) == 2)
                        found = 1;
                } else if (((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0) {
                    if (best == -1) {
                        best = lom_cld(8, &(e->id));
                        bestd = g_state.map.dist_sq(e->location, location);
                    } else {
                        int d = g_state.map.dist_sq(e->location, location);
                        if (d < bestd) {
                            best = lom_cld(8, &(e->id));
                            bestd = d;
                        }
                    }
                }
            }
            i++;
        } while (i <= lim);
    }
    if (best != -1 && found == 1) {
        lom_cst(8, &(this->f68),  (2));
        lom_cst(8, &(this->f6c),  (best));
        lom_cst(8, &(this->f70),  (-1));
        lom_cst(8, &(PF(last, int, 240)),  (0));
        ret = 1;
    }
    return ret;
}
