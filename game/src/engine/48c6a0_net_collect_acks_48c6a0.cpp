#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
extern unsigned net_frame_bound;
struct G5ResT { unsigned f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
void net_collect_acks_48c6a0(void)
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    int h = ((G5Q *)&net_packet_queue)->f5262b0();
    net_frame_bound = 0xffffffff;
    unsigned mask = 0;
    int i = 1;
    G5NetW *nw = (G5NetW *)network_session;
    for (;;) {
        int n;
        if (nw == 0 || (n = nw->f100) < 1)
            n = 1;
        if (i > n)
            break;
        if (nw != 0) {
            n = nw->net_local_computer_id();
            nw = (G5NetW *)network_session;
        } else {
            n = 1;
        }
        if (i != n) {
            int *e;
            if (nw != 0) {
                e = nw->net_computer_slot_by_id(i);
                nw = (G5NetW *)network_session;
            } else {
                e = 0;
            }
            if (e != 0 && e[1] != 0)
                mask = mask | 1 << i;
        }
        i = i + 1;
    }
    int more = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
    while (more != 0) {
        unsigned *q = (unsigned *)((G5PkH *)&m)->f48c2b0();
        unsigned me;
        if (q != 0 && (me = ((G5ResT *)&g_res)->f48a400(), (*(unsigned *)((char *)&m + 7) & 0xff) == me)) {
            q[1] = q[1] & mask;
            unsigned u = *q;
            if (u != 0xfffffffe && net_frame_bound >= u)
                net_frame_bound = u;
        }
        more = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
    }
    ((G5Q *)&net_packet_queue)->ring_queue_set_head(h);
}
