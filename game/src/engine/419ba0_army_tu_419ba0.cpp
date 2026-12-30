#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern Map g_5ae958;
extern char path_step_pool[];
extern int *g_5ae970;
struct Wk {
    int f427930(int) __asm__("__ZN4Bits18path_pool_get_stepEi");
};
struct ArmyH : ArmyUnit {
    int army_tu_419ba0(int id);
};
int ArmyH::army_tu_419ba0(int id)
{
    Entity *x;
    Entity *e = g_5ae958.loc_first_army(id);
    if (e != 0) {
        if (e->owner != owner)
            goto L;
        if (((ArmyUnit *)e)->army_flag_419460() != 0) {
            if (f54c != e->id) {
                if (PF(e, int, 2220) >= 0)
                    return (id == f548) + 2;
                if ((PF(e, unsigned char, 96) & 8) != 0)
                    return 2;
                int s = ((Wk *)&path_step_pool)->f427930(PF(e, int, 2184));
                return 1 + (g_5ae970[s + id * 8] == location);
            }
        } else {
            if (id == f548) {
                if (f54c != e->id &&
                    ((this->flags & 0x100000) == 0 || (e->flags & 0x100000) == 0 ||
                     PF(e, int, 2204) != f548))
                    return 3;
            } else {
                return 2;
            }
        }
    } else {
        x = g_5ae958.loc_find_of_class(id, 1);
        if (x != 0 && PF(x, int, 168) >= 0) {
        L:
            return id != f548 ? 2 : 0;
        }
    }
    return 0;
}
