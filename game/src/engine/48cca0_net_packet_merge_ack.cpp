#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
extern int g_58357c;
struct G5ResV { unsigned f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
struct G5Q6 { int f5262b0() __asm__("__ZN6G12Set7f5262b0Ev"); void ring_queue_set_head(int h) __asm__("__ZN6G9Ring19ring_queue_set_headEi"); char *f4c4cf0() __asm__("__ZN6G9Ring7f4c4cf0Ev"); };
struct G5PkN { unsigned *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); int net_packet_merge_ack(); };
int G5PkN::net_packet_merge_ack()
{
    unsigned *p = f48c2b0();
    if (p == 0)
        return 1;
    int h = ((G5Q6 *)&net_packet_queue)->f5262b0();
    int *e = (int *)((G5Q6 *)&net_packet_queue)->f4c4cf0();
    unsigned *q;
    if (e != 0) {
        do {
            q = ((G5PkN *)e)->f48c2b0();
            if (q != 0 && *e == *(int *)this)
                goto found;
            e = (int *)((G5Q6 *)&net_packet_queue)->f4c4cf0();
        } while (e != 0);
        ((G5Q6 *)&net_packet_queue)->ring_queue_set_head(h);
        return 0;
    found:
        unsigned v = *p;
        if (*p < *q)
            v = *q;
        *q = v;
        q[1] = q[1] & p[1];
        unsigned me = ((G5ResV *)&g_res)->f48a400();
        if (*((unsigned char *)e + 7) == me) {
            unsigned s = p[2];
            if ((unsigned)net_tick >= s && (unsigned)net_tick > s)
                g_58357c = net_tick - s;
        }
        ((G5Q6 *)&net_packet_queue)->ring_queue_set_head(h);
        return 1;
    }
    ((G5Q6 *)&net_packet_queue)->ring_queue_set_head(h);
    return 0;
}
