#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Sc::map_region_enum_cities(unsigned tag, int *p3, G9Vm *vm)
{
    ((G9Lst *)&map_entity_table)->map_region_enum_cities_list(this, tag, p3, vm);
}
