#include "../../include/lom/unit.h"
#pragma pack(push, 1)
struct G2rMsg {
    int f0;
    char t;
    char p5[0x10];
    int x;
    int y;
    char rest[0x108 - 0x1d];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct __attribute__((aligned(8))) G2rEnt {
    char p[0x28];
    char lom_gap_0[40]; int f28;
};
struct G2rArmy {
    int f489b70(G2rMsg *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
extern G2rArmy g_584ae8;
int __stdcall net_send_do_special_building(G2rEnt *e, int v)
{
    if (e == 0)
        return 0;
    G2rMsg m;
    m.f48cc40();
    m.t = 0x2f;
    m.x = lom_cld(8, &(e->f28));
    m.y = v;
    return g_584ae8.f489b70(&m);
}
