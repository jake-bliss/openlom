#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Pg::army_unit_group_count()
{
    if (cnt == 0)
        return 0;
    return army_layout_unit_groups() + 1;
}
