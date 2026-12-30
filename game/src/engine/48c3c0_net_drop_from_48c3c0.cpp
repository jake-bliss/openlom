#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char net_packet_queue[];
int __cdecl net_drop_from_48c3c0(unsigned a)
{
    int r = 0;
    int n = ((G5Q *)&net_packet_queue)->ring_queue_count();
    if (0 < n) {
        do {
            int keep = 1;
            int *p = (int *)((G5Q *)&net_packet_queue)->f4c4cf0();
            if (*((unsigned char *)p + 7) == a && *(char *)(p + 1) != ':' && *(char *)(p + 1) != '>') {
                r = 1;
                keep = 0;
            }
            if (keep)
                ((G5Q *)&net_packet_queue)->ring_queue_push(p);
            n = n - 1;
        } while (n != 0);
    }
    return r;
}
