#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
unsigned G9Tm::region_map_id_at_cell(int i)
{
    if (i >= 0 && i < ac)
        return (unsigned char)a0[i * 6];
    return -1;
}
