extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_set_state_renegotiate(int a)
{
    if (f18 == 7)
        return 0;
    if (f14 != a)
        return 0;
    g_5789e0 = *this;
    f18 = 2;
    return 1;
}
