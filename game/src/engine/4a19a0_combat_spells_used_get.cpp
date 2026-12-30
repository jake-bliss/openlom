#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Tab::combat_spells_used_get(int row, int col)
{
    int *r = (int *)((char *)this + row * 200);
    return r[col];
}
