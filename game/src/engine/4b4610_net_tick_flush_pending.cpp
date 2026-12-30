#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Rs::net_tick_flush_pending()
{
    if (net_multiplayer_flag != 0) {
        f4b6f70();
        ((G7GsB *)&g_state)->f483cf0();
    }
}
