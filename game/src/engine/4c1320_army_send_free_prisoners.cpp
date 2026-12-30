#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall army_send_free_prisoners(int a, int b, int c, char d)
{
    G8Ent *x = ((G8Gst *)&g_5aa12c)->f482ac0(a, 0);
    if (x == 0)
        return (int)x;
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    m.kind = 0x15;
    m.w15 = a;
    m.w19 = b;
    m.w1d = c;
    *(char *)&m.w21 = d;
    return ((G5PktSink *)&g_res)->f489b70(&m);
}
