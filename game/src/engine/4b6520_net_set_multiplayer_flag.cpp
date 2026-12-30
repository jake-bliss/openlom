#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#include "../../include/lom/gsoff.h"
#endif
void __stdcall net_set_multiplayer_flag(int a)
{
    net_multiplayer_flag = a;
#ifdef __LP64__
    ((G7T2 *)((char *)&g_state + lom_gsoff(0x520)))->net_options_load_defaults(0);
#else
    ((G7T2 *)((char *)&g_state + 0x520))->net_options_load_defaults(0);
#endif
}
