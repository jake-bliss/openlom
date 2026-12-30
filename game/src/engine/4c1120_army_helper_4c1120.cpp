#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M4c {
    char p00[4];
    char type;
    char p05[0x10];
    int a1;
    char tail[0x108 - 0x19];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q4c {
    void f489b70(M4c *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
    void army_helper_4c1120(int id);
};
void Q4c::army_helper_4c1120(int id)
{
    Entity *e = g_state.find(id, 0);
    if (e) {
        M4c m;
        m.f48cc40();
        m.type = 0x17;
        m.a1 = id;
        ((Q4c &)g_584ae8).f489b70(&m);
    }
}
