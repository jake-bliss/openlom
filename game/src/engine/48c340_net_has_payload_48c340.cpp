#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
int net_has_payload_48c340(void)
{
    int r = 0;
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    int h = ((G5Q *)&net_packet_queue)->f5262b0();
    int n = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
    while (n != 0 && r == 0) {
        if (((G5PkH *)&m)->f48c2b0() != 0)
            r = 1;
        n = ((G5Q *)&net_packet_queue)->ring_queue_pop(&m);
    }
    ((G5Q *)&net_packet_queue)->ring_queue_set_head(h);
    return r;
}
