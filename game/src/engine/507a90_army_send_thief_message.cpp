#include "../../include/lom/unit.h"
#pragma pack(push, 1)
struct G11P13 {
    char h0[4];
    char kind;
    char h5[0x15 - 5];
    int w15, w19, w1d, w21, w25;
    char tail[0x108 - 0x29];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct G11P13s {
    int f489b70(void *pkt) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
extern G11P13s g_584ae8;
void __stdcall army_send_thief_message(int a, int b, int c, int d, int e)
{
    G11P13 m;
    m.f48cc40();
    m.w15 = a;
    m.w19 = b;
    m.w1d = c;
    m.kind = 0x13;
    m.w21 = d;
    m.w25 = e;
    g_584ae8.f489b70(&m);
}
