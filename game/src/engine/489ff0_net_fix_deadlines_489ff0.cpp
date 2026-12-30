#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
struct G5Chk4 { unsigned f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5Q3 { int f5262b0() __asm__("__ZN6G12Set7f5262b0Ev"); void ring_queue_set_head(int h) __asm__("__ZN6G9Ring19ring_queue_set_headEi"); };
struct G5Q4 { int ring_queue_count() __asm__("__ZN6G9Ring16ring_queue_countEv"); char *f4c4cf0() __asm__("__ZN6G9Ring7f4c4cf0Ev"); };
struct G5PkB { unsigned *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); };
struct G5GsAT : GameState { int net_fix_deadlines_489ff0(); };
int G5GsAT::net_fix_deadlines_489ff0()
{
    int n;
    unsigned me = ((G5Chk4 *)&g_res)->f48a400();
    n = ((G5Q4 *)&net_packet_queue)->ring_queue_count();
    int h = ((G5Q3 *)((char *)lom_gv_5cd2c4))->f5262b0();
    if (0 < n) {
        do {
            char *e = ((G5Q4 *)&net_packet_queue)->f4c4cf0();
            if (*(unsigned char *)(e + 7) == me) {
                unsigned *q = ((G5PkB *)e)->f48c2b0();
                if (q != 0 && q[1] == 0 && *q != 0xfffffffe && *q > (unsigned)net_tick)
                    *q = net_tick;
            }
            n--;
        } while (n != 0);
    }
    ((G5Q3 *)((char *)lom_gv_5cd2c4))->ring_queue_set_head(h);
    net_process_messages();
    return 1;
}
