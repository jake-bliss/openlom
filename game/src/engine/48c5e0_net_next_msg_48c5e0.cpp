#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
extern unsigned net_frame_bound;
int __cdecl f4b6ef0(const char *fmt, unsigned v) __asm__("__Z26time_wait_turn_wrap_4b6ef0PKci");
int f48c550(void) __asm__("__Z22net_can_advance_48c550v");
void net_next_msg_48c5e0(void)
{
    if (f48c550() != 0) {
        G5Pkt m;
        ((G5PktInit *)&m)->f48cc40();
        int h = ((G5Q *)&net_packet_queue)->f5262b0();
        unsigned v = net_frame_bound;
        int n = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
        while (n != 0) {
            unsigned *q = (unsigned *)((G5PkH *)&m)->f48c2b0();
            if (q != 0 && (((*((unsigned char *)&m + 8) & 2) == 0 || m.kind == '1' || m.kind == '2') && (q[1] == 0 && *q != 0xfffffffe)) && *q < v)
                v = *q;
            n = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
        }
        ((G5Q *)&net_packet_queue)->ring_queue_set_head(h);
        if (v != 0xffffffff && v > (unsigned)net_tick)
            f4b6ef0("'NEXT-MESSAGE'", v);
    }
}
