#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Sc::map_region_enum_armies(unsigned tag, int *p3, G9Vm *vm)
{
    ((G9Lst *)&map_entity_table)->map_region_enum_armies_list(this, tag, p3, vm);
}
