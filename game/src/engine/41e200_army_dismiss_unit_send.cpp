#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M41e200 {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    char tail[0x108 - 0x19 - 4];
    M41e200 *f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q41e200 {
    void f489b70(M41e200 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall army_dismiss_unit_send(int a, int b)
{
    M41e200 m;
    m.f48cc40();
    m.type = 0xa;
    m.a = a;
    m.b = b;
    ((Q41e200 *)&g_584ae8)->f489b70(&m);
}
