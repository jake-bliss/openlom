#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Lv::net_options_turn_time_limit_ms()
{
    int r = 0;
    char c = *net_option_at(2);
    switch ((int)net_option_at(2)[4] * (int)c) {
    case 0:
        r = 30000;
        break;
    case 1:
        r = 60000;
        break;
    case 2:
        r = 180000;
        break;
    case 3:
        r = 300000;
        break;
    }
    return r;
}
