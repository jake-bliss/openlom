extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_set_state_cancel_renegotiate(int a)
{
    if (f18 == 7)
        return 0;
    if (f14 != a)
        return 0;
    if (g_5789e0.f18 != 7) {
        *this = g_5789e0;
        g_5789e0.f18 = 7;
    }
    f18 = 3;
    return 1;
}
