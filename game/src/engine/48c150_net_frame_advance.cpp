#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern "C" __declspec(dllimport) unsigned __stdcall timeGetTime(void);
#include "../../include/lom/direct.h"
extern int g_583574, g_5d1f24, g_5aa118, g_5af12c, g_583564, g_58357c, g_5835e8, g_583568, g_583550;
extern unsigned net_frame_bound, g_583554;
void f48a590(void) __asm__("__Z15net_rate_48a590v");
void f48c4a0(void) __asm__("__Z28net_queue_clear_pending_acksv");
int net_frame_advance(void)
{
    if (g_583574 == 0 && g_5d1f24 == 0 && !(g_5aa118 > 0) && g_5af12c == 0) {
        g_583564 = g_583564 + 1;
        f48a590();
        if (g_58357c != 0) {
            g_58357c = g_58357c - 1;
            g_5835e8 = (unsigned)(g_5835e8 == 0);
            if (g_5835e8 != 0) {
                g_583564 = g_583564 - 1;
                return 0;
            }
        }
        int cur = net_tick;
        if ((unsigned)cur < net_frame_bound) {
            g_583568 = g_583568 + 1;
            net_tick = cur + 1;
            g_583554 = 0;
            return 1;
        }
        if (g_583554 != 0) {
            unsigned t = timeGetTime();
            if (30000 < t - g_583554) {
                f48c4a0();
                g_583554 = 0;
                g_583550 = g_583550 + 1;
                return 0;
            }
        } else {
            g_583554 = timeGetTime();
        }
        g_583550 = g_583550 + 1;
    }
    return 0;
}
