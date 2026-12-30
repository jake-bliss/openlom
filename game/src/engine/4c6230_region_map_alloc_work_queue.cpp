#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Tm::region_map_alloc_work_queue()
{
    region_map_free_work_queue();
    f1b4 = LOM_P2I(eng_dbg_alloc(ac << 2, eng_dbg_file, 0x3fa, 0));
    return f1b4 != 0;
}
