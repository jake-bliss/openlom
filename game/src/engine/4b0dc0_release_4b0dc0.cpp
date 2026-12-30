#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7E30::f4b0dc0(int *a, int *b)
{
    G7Fc *q = imp_table.graphic_get_imp(*a);
    if (q != 0) {
        q->imp_free();
        ((G7Rm *)&g_584ae8)->f4f6670(q);
    }
    *b = -1;
}
