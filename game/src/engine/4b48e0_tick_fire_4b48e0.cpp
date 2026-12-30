#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
int __cdecl g7_4b48e0()
{
    int r = 0;
    if (net_current_screen == 2) {
        unsigned long now = timeGetTime();
        if (100 < now - net_game_select_callback_last_ms) {
            unsigned v = net_game_select_callback;
            if ((char)v == 6 && (v & 0x100) == 0)
                game_script_vm->f4d05e0(v, LOM_GPAY(net_game_select_proc_value));
            r = 1;
            net_game_select_callback_last_ms = now;
        }
    }
    return r;
}
