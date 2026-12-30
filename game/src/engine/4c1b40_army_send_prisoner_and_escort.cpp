#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall army_send_prisoner_and_escort(int a, int b)
{
    G8Ent *x = ((G8Gst *)&g_5aa12c)->f482ac0(a, 0);
    int *y = ((G8Gst *)&g_5aa12c)->f485080(b, 0x2f);
    if (x != 0 && y != 0) {
        G5Pkt m;
        ((G5PktInit *)&m)->f48cc40();
        m.kind = 0x16;
        m.w15 = a;
        m.w19 = b;
        return ((G5PktSink *)&g_res)->f489b70(&m);
    }
    return 0;
}
