#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_5aeef4, g_5aeef8, g_5af12c;
struct G5ResS { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5Lst { int *f4fbed0(int *cur) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe"); };
int net_can_advance_48c550(void)
{
    int r = ((G5ResS *)&g_res)->f48a400();
    r = (r == 2 || g_5aeef4 != 0 || g_5aeef8 != 0 || g_5af12c != 0) ? 0 : 1;
    if (r != 0 && g_state.army_tu_417890() == 0) {
        int *p = ((G5Lst *)(&PF((GameState *)&g_state, char, 29656)))->f4fbed0(0);
        if (p == 0)
            return r;
        while (PF((Entity *)p, int, 2184) < 0 || (PF((Entity *)p, int, 96) & 8) != 0 || (PF((Entity *)p, int, 96) & 0x1000) != 0) {
            p = ((G5Lst *)(&PF((GameState *)&g_state, char, 29656)))->f4fbed0(p);
            if (p == 0)
                return r;
        }
    }
    return 0;
}
