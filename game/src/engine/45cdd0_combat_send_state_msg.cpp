#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/direct.h"
extern int g_573428;
extern int g_5d2ca4;
extern char g_5cd1ac[];
extern char g_5cd198[];
#pragma pack(push, 1)
struct G3FMsg {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    int time;
    short s1[10];
    short s2[10];
    unsigned flag;
    int blk1[5];
    int blk2[5];
    char tail[0x108 - 0x75];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct G3FRes {
    int f489b70(G3FMsg *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
struct __attribute__((aligned(8))) G3FState {
    char p0[0x688];
    char lom_gap_0[976]; int f688;
    char lom_gap_1[4]; char p68c[0x4774 - 0x68c];
    char lom_gap_2[10044]; int f4774;
    char p4778[0x23098 - 0x4778];
    char lom_gap_3[14356]; int g1[5];
    int g2[5];
    char pad[0x230c4 - 0x230c0];
    int f230c4;
    void combat_send_state_msg();
};
void G3FState::combat_send_state_msg()
{
    G3FMsg m;
    int i;
    m.f48cc40();
    m.a = lom_cld(8, &(f688));
    m.type = 0x32;
    m.b = f4774;
    if (g_5d2ca4)
        m.time = g_5d2ca4 + g_573428;
    else
        m.time = GetTickCount() + g_573428;
    for (int o = 0; o < 0x14; o += 2) {
        short x = *(short *)(g_5cd198 + (lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6082968 + lom_ix(o)) - 6142864));
        *(short *)((char *)m.s1 + o) = *(short *)(g_5cd1ac + (lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6082988 + lom_ix(o)) - 6142884));
        *(short *)((char *)m.s2 + o) = x;
    }
    m.flag = 0;
    if (f230c4)
        m.flag = 1;
    for (i = 0; i < 5; i++)
        m.blk1[i] = g1[i];
    for (i = 0; i < 5; i++)
        m.blk2[i] = g2[i];
    ((G3FRes &)g_584ae8).f489b70(&m);
}
