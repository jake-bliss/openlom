#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M450430 {
    char p00[4];
    char type;
    char p05[0x10];
    int a0;
    int a1;
    int a2;
    int a3;
    char tail[0x108 - 0x15 - 4 * 4];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q450430 {
    void f489b70(M450430 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
    void net_send_hire_unit(int a0, int a1, int a2, int a3);
};
void Q450430::net_send_hire_unit(int a0, int a1, int a2, int a3)
{
    M450430 m;
    m.f48cc40();
    m.a0 = a0;
    m.a1 = a1;
    m.type = 0x27;
    m.a2 = a2;
    m.a3 = a3;
    ((Q450430 &)g_584ae8).f489b70(&m);
}
