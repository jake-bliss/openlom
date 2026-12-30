#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_session_cancel(int a)
{
    if (f8 == a && f18 == 0) {
        f18 = 7;
        g_5aa12c.barter_send_state(&g_584cd4);
        return 1;
    }
    return 0;
}
