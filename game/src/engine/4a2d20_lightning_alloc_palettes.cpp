#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Sl::lightning_alloc_palettes(int n)
{
    if (n < 1)
        return 0;
    lightning_free_palettes();
    p14 = (int *)eng_dbg_alloc(n << 9, eng_dbg_file, 0x3fa, 0);
    if (p14 == 0)
        return 0;
    nc = n;
    n10 = 0;
    return 1;
}
