#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall army_send_move_prisoners(int a0, int a1, int a2, int a3, int a4)
{
    G8Ent *x = ((G8Gst *)&g_5aa12c)->f482ac0(a0, 0);
    G8Ent *y = ((G8Gst *)&g_5aa12c)->f482ac0(a2, 0);
    if (x != 0 && y != 0) {
        G8Sv s;
        s.f10 = lom_cld(8, &(*(int *)((char *)y + (56))));
        s.f14 = a4;
        s.f20 = a1;
        s.f0 = a2;
        s.f4 = a0;
        s.f1c = -1;
        s.f8 = a3;
        s.f18 = 0x40;
        ((G8Gst *)&g_5aa12c)->f47c570(&s, 0);
        return 1;
    }
    return 0;
}
