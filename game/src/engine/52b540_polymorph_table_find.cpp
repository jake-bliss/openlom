#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int *G12UM::polymorph_table_find(int id)
{
    for (G12N10 *p = head; p != 0; p = p->next) {
        if (p->a == id)
            return (int *)p;
    }
    return 0;
}
