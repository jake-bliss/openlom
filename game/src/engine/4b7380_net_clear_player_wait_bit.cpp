#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern int net_multiplayer_flag;
extern unsigned g_5af164, g_5af168;
struct G8Rm { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
void G8N::net_clear_player_wait_bit(int p)
{
    unsigned m = ~(1 << p);
    g_5af164 &= m;
    g_5af168 &= m;
    unsigned r = G2C(unsigned, 19412);
    r &= m;
    G2C(unsigned, 19412) = r;
    if (net_multiplayer_flag != 0 && r == 0)
        f4b69e0();
    if (((G8Rm *)&g_res)->f48a400() == 2) {
        int a[3];
        a[0] = 1;
        a[1] = p - 1;
        ((G8Gs *)&g_state)->f461020(a);
    }
}
