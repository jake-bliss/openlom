#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __cdecl net_run_close_wait_dialog_proc()
{
    unsigned v = g_584438;
    if ((char)v == 6 && (v & 0x100) == 0)
        game_script_vm->f4d05e0(v, LOM_GPAY(net_close_wait_dialog_proc_value));
}
