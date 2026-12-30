#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct M451150 : G5PktD {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    char name[0x1f];
    char tail[0x108 - 0x38];
};
#pragma pack(pop)
struct Q451150 {
    void f489b70(M451150 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall net_send_set_city_name(int a, const char *s)
{
    M451150 m;
    m.packet_init_with_type(0x37);
    m.a = a;
    strncpy(m.name, s, 0x1f);
    m.name[0x1e] = 0;
    ((Q451150 *)&g_584ae8)->f489b70(&m);
}
