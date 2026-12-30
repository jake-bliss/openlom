#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12Z11::sel_clear_combat_group(char c)
{
    int hi = map_entity_high_index;
    int id;
    for (id = g_5ae998; id <= hi; id++) {
        G12En *e = ((G12Tb2 *)&map_entity_table)->f4f6000(id);
        if (e != 0 && e->kind == 0 && e->f407d50() == 0 && e->f48 == f00 && e->f5d8 == c)
            e->f5d8 = (char)0xff;
    }
}
