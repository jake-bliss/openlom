#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct M41e7f0 : G5PktD {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    char tail[0x108 - 0x1d];
};
#pragma pack(pop)
#ifdef __LP64__
struct Q41e7f0 {
    int f489b70(M41e7f0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
    int army_stop_send(int id);
    Entity *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
};
int Q41e7f0::army_stop_send(int id)
{
    M41e7f0 m;
    if (f485080(id, 0x2f) != 0) {
        m.packet_init_with_type(0x10);
        m.a = id;
        m.b = 0;
        return ((Q41e7f0 *)&g_584ae8)->f489b70(&m);
    }
    return 0;
}
#else
struct Q41e7f0 {
    void f489b70(M41e7f0 *m);
    void army_stop_send(int id);
    Entity *f485080(int, int);
};
void Q41e7f0::army_stop_send(int id)
{
    M41e7f0 m;
    if (f485080(id, 0x2f) != 0) {
        m.packet_init_with_type(0x10);
        m.a = id;
        m.b = 0;
        ((Q41e7f0 *)&g_584ae8)->f489b70(&m);
    }
}
#endif
