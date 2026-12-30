#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5cd358[];
struct G5XferF { void net_clear_player_wait_bit(int a) __asm__("__ZN3G8N25net_clear_player_wait_bitEi"); };
int __stdcall net_xfer_set_4843b0(int *p)
{
    ((G5XferF *)&g_5cd358)->net_clear_player_wait_bit(*p);
    return 1;
}
