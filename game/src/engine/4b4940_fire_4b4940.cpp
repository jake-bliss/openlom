#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __cdecl g7_4b4940()
{
    if (g_5843e4 != 0 && (char)g_5843e8 == 6 && (g_5843e8 & 0x100) == 0)
        game_script_vm->f4d05e0(g_5843e8, LOM_GPAY(net_stat_log_proc_value));
}
