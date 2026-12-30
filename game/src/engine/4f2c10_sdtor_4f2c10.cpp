#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
extern char g_54de30[];
extern char str_storm_h_path_newerstorm[];
struct G10Sv {
    void *sdtor_4f2c10(unsigned char fl);
};
void *G10Sv::sdtor_4f2c10(unsigned char fl)
{
    *(char **)this = g_54de30;
    if ((fl & 1) && this != 0)
        eng_dbg_free(this, str_storm_h_path_newerstorm, 0x3eb, 0);
    return this;
}
