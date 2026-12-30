#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#pragma pack(push, 1)
struct M41c {
    char p00[4];
    char type;
    char p05[0x10];
    int a0;
    int a1;
    int a2;
    int a3;
    char tail[0x108 - 0x25];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
int __cdecl f4d5c80(int, int) __asm__("__Z25script_tag_is_exec_objecti");
struct Q41c : GameState {
    int army_data_set_send(int a0, int a1, int a2, int a3);
};
int Q41c::army_data_set_send(int a0, int a1, int a2, int a3)
{
    M41c m;
    m.f48cc40();
    if (f4d5c80(a2, a3))
        return 0;
    m.type = 0x34;
    m.a0 = a0;
    m.a1 = a1;
    m.a2 = a2;
    m.a3 = a3;
    return ((Q41c &)g_584ae8).net_packet_send(&m);
}
