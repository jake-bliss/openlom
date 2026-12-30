#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
int G9Pg::army_group_position_to_unit_index(int a, int b)
{
    army_layout_unit_groups();
    int i = b + a * 5;
    if (i >= 0 && i < 32)
        return g_584690[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785232 + lom_ix(i) * 4) - 5817784) / 4)];
    return -1;
}
