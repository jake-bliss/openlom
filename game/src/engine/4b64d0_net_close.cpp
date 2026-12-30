#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Ow::net_close()
{
    net_multiplayer_flag = 0;
    if (o) {
        o->v17();
        if (o)
            o->d(1);
        o = 0;
    }
    net_packet_queue.ring_queue_reset();
    return 1;
}
