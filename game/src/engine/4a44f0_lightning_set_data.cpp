#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Hook::lightning_set_data(void *p, int i)
{
    return lightning_field_table.f4d6220(p, i, this);
}
