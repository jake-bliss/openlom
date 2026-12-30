#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int map_loc_count;
struct T4fd6b0 : EntityTable {
    void core_helper_4fd6b0();
};
void T4fd6b0::core_helper_4fd6b0()
{
    for (int i = 0; i < cap; i++) {
        Entity *e = slots[i];
        if (e != 0) {
            int loc = e->location;
            int t = loc;
            if (loc < 0 || loc >= map_loc_count)
                t = 0;
            g_state.map.move_entity(e, loc, t);
        }
    }
}
