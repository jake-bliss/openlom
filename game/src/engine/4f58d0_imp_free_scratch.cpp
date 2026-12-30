#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
extern void *g_584ac8;
extern int g_584acc;
void imp_free_scratch()
{
    if (g_584ac8 != 0) {
        eng_dbg_free(g_584ac8, str_storm_h_path_newerstorm, 0x3f6, 0);
        g_584ac8 = 0;
        g_584acc = 0;
    }
}
