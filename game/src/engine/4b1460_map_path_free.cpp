#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Zz::map_path_free()
{
    if (c8) {
        eng_dbg_free(c8, eng_dbg_file, 0x3f6, 0);
        c8 = 0;
    }
}
