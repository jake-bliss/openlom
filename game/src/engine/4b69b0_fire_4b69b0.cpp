#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void __cdecl g7_4b69b0()
{
    unsigned v = open_wait_net_dialog_proc;
    if ((char)v == 6 && (v & 0x100) == 0)
        game_script_vm->f4d05e0(v, LOM_GPAY(net_open_wait_dialog_proc_value));
}
