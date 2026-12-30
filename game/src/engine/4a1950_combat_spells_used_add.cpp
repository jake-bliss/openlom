#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Tab::combat_spells_used_add(int row, int val)
{
    int i = 0;
    int *p = (int *)((char *)this + row * 200);
    for (;;) {
        if (*p == val)
            return;
        if (*p == -1)
            break;
        i++;
        p++;
        if (i < 0x32)
            continue;
        return;
    }
    *(int *)((char *)this + (i + row * 0x32) * 4) = val;
}
