#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void __fastcall unit_type_table_release_imps(G12Pool *p)
{
    for (int i = 0; i < p->cnt; i++)
        ((G12E *)&p->arr[i])->f523160();
}
