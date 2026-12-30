#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern char net_packet_queue[];
void __cdecl net_queue_clear_peer_bit(unsigned b)
{
    unsigned mask = ~(1 << b);
    int h = ((G5Q *)&net_packet_queue)->f5262b0();
    lom_iptr e = ((G5Q *)&net_packet_queue)->f4c4cf0();
    while (e != 0) {
        lom_iptr q = ((G5PkH *)e)->f48c2b0();
        if (q != 0)
            *(unsigned *)(q + 4) = *(unsigned *)(q + 4) & mask;
        e = ((G5Q *)&net_packet_queue)->f4c4cf0();
    }
    ((G5Q *)&net_packet_queue)->ring_queue_set_head(h);
}
#else
extern char net_packet_queue[];
void __cdecl net_queue_clear_peer_bit(unsigned b)
{
    unsigned mask = ~(1 << b);
    int h = ((G5Q *)&net_packet_queue)->f5262b0();
    int e = ((G5Q *)&net_packet_queue)->f4c4cf0();
    while (e != 0) {
        int q = ((G5PkH *)e)->f48c2b0();
        if (q != 0)
            *(unsigned *)(q + 4) = *(unsigned *)(q + 4) & mask;
        e = ((G5Q *)&net_packet_queue)->f4c4cf0();
    }
    ((G5Q *)&net_packet_queue)->ring_queue_set_head(h);
}
#endif
