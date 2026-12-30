#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g1bt.h"
struct QM : G1BT {
};
int __stdcall army_find_cone_dir(Entity *a, Entity *b, int c)
{
    int o2;
    Entity *o1;
    int i;
    for (i = 0; i < 25; i++) {
        int loc = ((QM *)&g_state.map)->combat_cone_cell(a->location, c, i, &o2, &o1);
        if (loc != -1) {
            Entity *e = g_state.map.loc_find_of_class(loc, 0);
            if (e != 0 && e->id == b->id)
                return c;
        }
    }
    for (int j = 0; j < 8; j++) {
        if (j != c) {
            for (i = 0; i < 25; i++) {
                int loc = ((QM *)&g_state.map)->combat_cone_cell(a->location, j, i, &o2, &o1);
                if (loc != -1) {
                    Entity *e = g_state.map.loc_find_of_class(loc, 0);
                    if (e != 0 && e->id == b->id)
                        return j;
                }
            }
        }
    }
    return -1;
}
