#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern unsigned net_saved_frame;
void lock_tick_48c130(void)
{
    net_saved_frame = net_tick;
}
