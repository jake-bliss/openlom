#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap5_2.h"

#include "../../include/lom/game/net/turn_sync.h"
extern const char g_55d370[];
int G8N::f4b7940(int p)
{
    if (p < 1 || p > G2C(int, 272) || p == net_local_computer_id()) {
        f5047d0(g_55d370);
        return 1;
    }
    (*(int *)((char *)this + (lom_cm(lom_offmap5_2_v, lom_offmap5_2_s, 5, 0 + lom_ix((p * 0x25 + 8))) - 0))) = 1;
    int n = G2C(int, 272);
    int i = 0;
    char *q = (char *)this + (49);
    for (; i < n && *(int *)q != 0; i++, q += 0x25)
        ;
    if (i < n) {
        ((G8Gs *)&g_state)->f4b79e0(p, i + 1);
        return 1;
    }
    ((G8Gs *)&g_state)->f4b79e0(p, net_local_computer_id());
    return 1;
}
