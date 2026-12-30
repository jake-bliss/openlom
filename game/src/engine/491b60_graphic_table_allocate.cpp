#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6ImpArr::graphic_table_allocate(int n)
{
    graphic_table_free();
    p = new G6Imp[n];
    if (p != 0) {
        cnt = n;
        for (int i = 0; i < cnt; i++)
            lom_cst(8, &(p[i].kind),  (0));
        return 1;
    }
    return 0;
}
