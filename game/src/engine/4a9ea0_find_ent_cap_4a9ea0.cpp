#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char map_entity_table[];
extern char map_entity_high_index[];
extern char g_5ae998[];
int __stdcall g7_4a9ea0(int a, int b)
{
    int hi = *(int *)&map_entity_high_index;
    int i = *(int *)&g_5ae998;
    if (i > hi)
        return -1;
    for (; i <= hi; i++) {
        G7En *e = ((G7Etab *)&map_entity_table)->f4f6000(i);
        if (e != 0 && e->f4 == 0 && e->f48 == a &&
            ((b == 0x80000 && ((G7Cap *)((char *)e + (384)))->f521e70() != 0) ||
             (b == 0x40000 && ((G7Cap *)((char *)e + (384)))->f521e50() != 0) ||
             (b == 0x100000 && ((G7Cap *)((char *)e + (384)))->f521e30() != 0)))
            return e->f1c;
    }
    return -1;
}
