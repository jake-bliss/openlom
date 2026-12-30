#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Sl::lightning_free_palettes()
{
    if (p14 != 0) {
        eng_dbg_free(p14, eng_dbg_file, 0x3f6, 0);
        p14 = 0;
    }
}
