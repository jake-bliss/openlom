#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Tm::region_map_free_work_queue()
{
    if (f1b4 != 0) {
        eng_dbg_free(LOM_I2P(void *, f1b4), eng_dbg_file, 0x3f6, 0);
        f1b4 = 0;
    }
}
