#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M43dbf0 {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    char tail[0x108 - 0x19];
    M43dbf0 *f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q43dbf0 {
    void f489b70(M43dbf0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall net_send_destroy_building(Entity *e)
{
    M43dbf0 m;
    m.f48cc40();
    m.type = 0x2e;
    m.a = lom_cld(8, &(e->id));
    ((Q43dbf0 *)&g_584ae8)->f489b70(&m);
}
