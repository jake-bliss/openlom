extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/c_g5pktd.h"
struct G1BRes {
    void f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void G1BGs::event_alarm_broadcast(G1BNodeC *n)
{
    char b[0x108];
    ((G5PktD *)b)->packet_init_with_type(0x5a);
#ifdef __LP64__
    __builtin_memcpy(b + 0x15, n, 14 * 8);
#else
    int i;
    int *s = (int *)n;
    int *d = (int *)(b + 0x15);
    for (i = 0xe; i != 0; i--)
        *d++ = *s++;
#endif
    ((G1BRes *)&g_584ae8)->f489b70(b);
}
