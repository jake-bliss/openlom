#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_is_active()
{
    if (f18 == 7 || f18 == 0)
        return 0;
    return 1;
}
