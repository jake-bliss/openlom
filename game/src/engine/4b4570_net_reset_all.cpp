#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char net_multiplayer_options[];
extern char g_5ae958[];
void __fastcall net_reset_all(G7Rt *t)
{
    t->net_close();
    int i = 0;
    do {
        t->net_assign_leader(i, -1);
        i++;
    } while (i < 16);
    ((G7Rs *)t)->net_clear_messages();
    net_pending_leave_flags = g_584444 = g_584448 = g_58444c = 0;
    ((G7GsB *)&g_state)->f483cd0();
    t->w4c10 = 0;
    ((G7M2 *)&g_5ae958)->f4a4b00(1);
    net_multiplayer_flag = 0;
    ((G7Lv2 *)&net_multiplayer_options)->net_options_load_defaults(0);
}
