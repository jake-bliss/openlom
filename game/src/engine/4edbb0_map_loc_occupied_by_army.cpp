#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ct::map_loc_occupied_by_army(int p)
{
    int hi = f34;
    int i = f40;
    if (i > hi)
        return 0;
    do {
        G9Ey *e = ((G9Cc *)&map_entity_table)->f4f6000(i);
        if (e != 0 && e->f4 == 0 && (~e->f30 & 0x100) != 0 && e->f407d70() == 0 && e->f407d60() == 0 && e->f407d80() == 0 && e->f1c == p)
            return 1;
        i++;
    } while (i <= hi);
    return 0;
}
