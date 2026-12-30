#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct G3MMsg {
    char p00[4];
    char type;
    char p05[0x10];
    char a;
    char b;
    char tail[0x108 - 0x17];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
extern int g_583574;
struct __attribute__((aligned(8))) G3MCombat {
    char p0[0x6a8];
    char lom_gap_0[1008]; char f6a8;
    char p6a9[0xc84 - 0x6a9];
    char lom_gap_1[916]; char fc84;
    char pc85[0x4fec - 0xc85];
    char lom_gap_2[9732]; int f4fec;
    int f4ff0;
    int combat_send_end_msg();
};
struct G3MRes {
    int f489b70(G3MMsg *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
int G3MCombat::combat_send_end_msg()
{
    if (g_583574 == 0 && f4fec == 0 && f4ff0 == 0) {
        G3MMsg m;
        m.f48cc40();
        m.type = 0x3a;
        m.a = f6a8;
        m.b = fc84;
        int r = ((G3MRes &)g_584ae8).f489b70(&m);
        f4fec = 1;
        return r;
    }
    return 0;
}
