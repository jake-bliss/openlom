#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall army_send_stealth_mode(int a, int b)
{
    G8Ent *e = ((G8Gst *)&g_5aa12c)->f482ac0(a, 0);
    if (e != 0) {
        if (e->f4c2330() > 0 && e->f506340() != 0) {
            G5Pkt m;
            ((G5PktInit *)&m)->f48cc40();
            m.kind = 0x11;
            m.w15 = a;
            m.w19 = b;
            return ((G5PktSink *)&g_res)->f489b70(&m);
        }
    }
    return 0;
}
