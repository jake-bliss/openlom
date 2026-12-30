#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_583574, g_5aeef4, g_5aeef8;
extern unsigned net_frame_bound, g_583540[];
void f48cdf0(void) __asm__("__Z15net_stats_resetv");
void net_frame_reset(void)
{
    net_frame_bound = 0xffffffff;
    g_583574 = 0;
    net_tick = 0;
    g_583540[0] = 0;
    g_583540[1] = 0;
    g_583540[2] = 0;
    f48cdf0();
    g_5aeef4 = 1;
    g_5aeef8 = 1;
}
