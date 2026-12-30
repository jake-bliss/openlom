#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/eng_unit.h"

int G1CArmyC::army_split_units_to_player(unsigned m, int a)
{LOM_UNSHIFTED("src/eng/424990_army_split_units_to_player.cpp: view parted flow: V:__ZN8G1CArmyC26army_split_units_to_playerEji:e:57692@src/eng/424990_army_split_units_to_player.cpp + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp");
    if (f414e50(~m, (int *)&m) == 0)
        return 0;
    Entity *e = g_state.find(m, 0);
    if (e == 0)
        return 0;
    ((G1CGS &)g_state).f41d2f0(e, a);
    ((EngUnit *)e)->orig_owner = -1;
    lom_cst(8, &(PF(e, int, 2368)),  (-1));
    PF(e, int, 2376) = -1;
    int loc = f413180(g_state.map.neighbours[((army().facing() - 4) & 7) + e->location * 8]);
    g_state.map.move_entity(e, e->location, loc);
    e->on_place();
    return 1;
}
