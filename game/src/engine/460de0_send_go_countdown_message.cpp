#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/messages.h"
extern G3BRk g_rec_5a7d90[];
int __stdcall send_go_countdown_message(int x)
{
    int r = 0;
    if (g_5cd358.f4b4970()) {
        G3BMsg m;
        m.f48cc70(0x41);
        m.a = 0;
        m.b = g_rec_5a7d90[local_player_record_index].s;
        m.c = x;
        r = ((G3BHub &)g_584ae8).f489b70(&m);
    }
    return r;
}
