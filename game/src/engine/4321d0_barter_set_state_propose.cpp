#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_set_state_propose(int a)
{
    if (f18 == 7)
        return 0;
    f10 = a;
    f14 = (f8 == a) ? fc : f8;
    f18 = 1;
    return 1;
}
