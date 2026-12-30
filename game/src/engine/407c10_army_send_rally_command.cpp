#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/c_g5pktd.h"
struct G1BRes {
    void f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall army_send_rally_command(int a)
{
    char b[0x108];
    if (g_state.find(a, 0) == 0)
        return;
    ((G5PktD *)b)->packet_init_with_type(0x44);
    *(int *)(b + 0x15) = a;
    *(int *)(b + 0x19) = 0x17;
    b[0x25] = 0;
    ((G1BRes *)&g_584ae8)->f489b70(b);
}
