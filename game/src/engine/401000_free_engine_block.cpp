#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
void __cdecl free_engine_block(void *p)
{
    if (p != 0)
        eng_dbg_free(p, eng_dbg_file, 0x3eb, 0);
}
