#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M44f230 {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    int c;
    char tail[0x108 - 0x21];
    M44f230 *f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q44f230 {
    void f489b70(M44f230 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall net_send_set_city_building_data(int a, int b, int c)
{
    M44f230 m;
    m.f48cc40();
    m.a = a;
    m.b = b;
    m.type = 0x2c;
    m.c = c;
    ((Q44f230 *)&g_584ae8)->f489b70(&m);
}
