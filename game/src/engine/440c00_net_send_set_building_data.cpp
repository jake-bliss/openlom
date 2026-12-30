#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
int __cdecl f4d5c80(int, int) __asm__("__Z25script_tag_is_exec_objecti");
#pragma pack(push, 1)
struct M440c00 : G5PktD {
    char p00[0x15];
    int a;
    int b;
    int c;
    int d;
    char tail[0x108 - 0x25];
};
#pragma pack(pop)
struct Q440c00 {
    int f489b70(M440c00 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
int __stdcall net_send_set_building_data(int a, int b, int c, int d)
{
    if (f4d5c80(c, d))
        return 0;
    M440c00 m;
    m.packet_init_with_type(0x38);
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    return ((Q440c00 *)&g_584ae8)->f489b70(&m);
}
