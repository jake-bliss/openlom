#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern char str_storm_h_path_newerstorm[];
void *G10Ob::imp_sprite_delete(unsigned char fl)
{
    f4f2d40();
    if ((fl & 1) && this != 0)
        eng_dbg_free(this, str_storm_h_path_newerstorm, 0x3eb, 0);
    return this;
}
