#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern unsigned net_saved_frame, net_frame_bound;
void net_frame_restore(void)
{
    net_tick = net_saved_frame;
    net_frame_bound = net_saved_frame;
}
