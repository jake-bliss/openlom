#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/messages.h"
#include "../../include/lom/gsoff.h"
int __stdcall send_player_go_message(int x, int flag)
{
    int r = 0;
    if (g_5cd358.f4b4970()) {
        G3BMsg m;
        m.f48cc70(0x41);
        m.a = flag ? 1 : 2;
        m.b = x;
#ifdef __LP64__
        m.c = *(int *)((char *)&g_state + lom_gsoff(0x5024));
#else
        m.c = PF(&g_state, int, 0x5024);
#endif
        r = ((G3BHub &)g_584ae8).f489b70(&m);
    }
    return r;
}
