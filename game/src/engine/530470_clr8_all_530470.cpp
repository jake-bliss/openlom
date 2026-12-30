#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
#include "../../include/lom/lp64.h"
int __stdcall g12_530470(int *p)
{
    int v = *p;
    G12Army *a;
    for (a = map_entity_table.f4fbed0(0); a != 0; a = map_entity_table.f4fbed0(LOM_PARG(a))) {
        if (a->owner == v)
            ((G12Un48 *)a)->f30 &= 0xfffffff7;
    }
    *(int *)((char *)&g_5aa12c + (31508)) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 3, 0, 0, 0);
#endif
    return 1;
}
