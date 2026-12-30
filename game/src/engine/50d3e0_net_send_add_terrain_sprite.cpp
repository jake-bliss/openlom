#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M50 {
    char p00[4];
    char type;
    char p05[0x10];
    int a1;
    int a2;
    int a3;
    char tail[0x108 - 0x21];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q50 {
    void f489b70(M50 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
    void net_send_add_terrain_sprite(int a, int b, int c);
};
void Q50::net_send_add_terrain_sprite(int a, int b, int c)
{
    M50 m;
    m.f48cc40();
    m.a1 = a;
    m.a2 = b;
    m.type = 0x19;
    m.a3 = c;
    ((Q50 &)g_584ae8).f489b70(&m);
}
