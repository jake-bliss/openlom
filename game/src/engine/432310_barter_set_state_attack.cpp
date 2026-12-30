#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_set_state_attack(int a, int b)
{
    if (f18 == 7)
        return 0;
    f10 = a;
    f14 = (f8 == a) ? fc : f8;
    f18 = 6;
    if (b)
        f1d |= 1;
    else
        f1d &= ~1;
    return 1;
}
