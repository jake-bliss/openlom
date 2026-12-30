#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Bt::f52b640(int id)
{
    selection_clear();
    G12Ent *e = map_entity_table.f4f6000(id);
    if (e == 0)
        return 0;
    if (e->v3c() == owner) {
        switch (e->kind) {
        case 0:
            f52b6f0(id, 0);
            return 1;
        case 1:
            sel_select_terrain_sprite(id);
            break;
        case 2:
            sel_select_building(id);
            return 1;
        case 3:
            sel_select_city(id);
            return 1;
        }
        return 1;
    }
    return 0;
}
