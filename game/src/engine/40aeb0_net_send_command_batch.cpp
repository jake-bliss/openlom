#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/c_g5pktd.h"
struct G1BBuf {
    void packet_init_with_type(int);
};
struct G1BRes {
    void f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
#pragma pack(push, 1)
struct G1BMsg : G5PktD {
    char hdr[0x15];
    int w[0x1f];
    char tail[0x108 - 0x15 - 0x7c];
};
#pragma pack(pop)
void __stdcall net_send_command_batch(int *a)
{
    G1BMsg m;
    m.packet_init_with_type(0x45);
    for (int i = 0; i < 0x1f; i++)
        ((int *)((char *)&m + 0x15))[i] = a[i];
    a = (int *)0;
    int n = *(short *)((char *)m.w + 2);
    if (n < 0x1e) {
        short *p = (short *)((char *)&m + 0x1b) + n * 2;
        int c = 0x1e - n;
        do {
            p[-1] = 0;
            p[0] = 0;
            p += 2;
            c--;
        } while (c != 0);
    }
    ((G1BRes *)&g_584ae8)->f489b70(&m);
}
