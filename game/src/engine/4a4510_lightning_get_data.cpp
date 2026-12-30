#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Hook::lightning_get_data(void *p, int i)
{
    return lightning_field_table.f4d61e0(p, i, this);
}
