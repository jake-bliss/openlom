#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void __cdecl time_wait_turn_wrap_4b6ef0(const char *msg, int v)
{
    int t = v - 1;
    if ((unsigned)(t - net_tick) > 1)
        g_state.time_wait_turn_482760(t);
}
