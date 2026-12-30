#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g7lv.h"
#include "../../include/lom/gsoff.h"
extern int g_583580, g_583584;
int __cdecl is_peer_48c250(int a)
{
    int r = a == g_583580 || a == g_583584;
    if (!r) {
#ifdef __LP64__
        char c = *((G7Lv *)((char *)&g_state + lom_gsoff(0x520)))->net_option_at(8);
        char *q = ((G7Lv *)((char *)&g_state + lom_gsoff(0x520)))->net_option_at(8);
#else
        char c = *((G7Lv *)((char *)&g_state + 0x520))->net_option_at(8);
        char *q = ((G7Lv *)((char *)&g_state + 0x520))->net_option_at(8);
#endif
        char d = q[4];
        int x = c;
        int y = d;
        r = x * y != 0;
    }
    return r;
}
