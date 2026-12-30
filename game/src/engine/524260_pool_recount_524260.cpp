#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
void __fastcall pool_recount_524260(G12Pool *p)
{
    for (int i = 0; i < p->cnt; i++)
        for (int k = 0; k < 16; k++)
            p->arr[i].cnt[k] = 0;
    for (G12Army *a = map_entity_table.f4fbed0(0); a; a = map_entity_table.f4fbed0(LOM_PARG(a)))
        for (int j = 0; j < a->count; j++)
            p->arr[a->slots[j].v].cnt[a->owner]++;
}
