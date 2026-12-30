#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
int G9Pg::army_unit_index_to_group_position(int key, int *a, int *b, int flag)
{
    *a = -1;
    *b = -1;
    if (flag != 0)
        army_layout_unit_groups();
    int i;
    for (i = 0; i < 32; i++) {
        if (g_584690[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785232 + lom_ix(i) * 4) - 5817784) / 4)] == key)
            break;
    }
    if (i >= 32) {
        *a = 2;
        *b = 3;
        return 0;
    }
    *a = i / 5;
    *b = i % 5;
    if (*a < 0 || 2 < *a)
        *a = 2;
    if (*b < 0 || 3 < *b)
        *b = 3;
    return 1;
}
