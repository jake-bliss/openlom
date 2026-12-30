#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
int __cdecl f4d5c80(int, int) __asm__("__Z25script_tag_is_exec_objecti");
#pragma pack(push, 1)
struct M41ca40 {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    int c;
    int d;
    int e;
    char tail[0x108 - 0x29];
    M41ca40 *f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
#pragma pack(pop)
struct Q41ca40 {
    int f489b70(M41ca40 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
int __stdcall unit_data_set_send(int a, int b, int c, int d, int e)
{
    M41ca40 m;
    m.f48cc40();
    if (f4d5c80(d, e))
        return 0;
    m.a = a;
    m.b = b;
    m.type = 0x35;
    m.c = c;
    m.d = d;
    m.e = e;
    return ((Q41ca40 *)&g_584ae8)->f489b70(&m);
}
