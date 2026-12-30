#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7T2 *G7T2::net_options_ctor()
{
    net_options_load_defaults(0);
    return this;
}
