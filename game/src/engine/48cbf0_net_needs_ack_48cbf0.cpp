#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5ResU { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
int __cdecl f48c250(int a) __asm__("__Z14is_peer_48c250i");
struct G5PkL { int net_needs_ack_48cbf0(int a); };
int G5PkL::net_needs_ack_48cbf0(int a)
{
    int r = 0;
    int c0 = ((G5ResU *)&g_res)->f48a400();
    char c;
    if (c0 != 2 || f48c250(a) != 0 || (c = *((char *)this + 4), c == 0x1f) || c == '2' || c == '>')
        r = 1;
    return r;
}
