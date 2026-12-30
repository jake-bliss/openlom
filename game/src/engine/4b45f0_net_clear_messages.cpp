#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Rs::net_clear_messages()
{
    net_packet_queue.ring_queue_reset();
    f4b4a50();
    ((G7GsB *)&g_state)->f483cd0();
}
