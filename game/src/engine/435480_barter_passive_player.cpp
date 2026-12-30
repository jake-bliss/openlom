#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_passive_player()
{
    int r = f435440();
    if (r < 0)
        return -1;
    int o = f8;
    if (r == o)
        o = fc;
    return o;
}
