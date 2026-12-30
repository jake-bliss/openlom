#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct M4223b0 : G5PktD {
    char p00[0x15];
    int a;
    int b;
    char tail[0x108 - 0x19 - 4];
};
#pragma pack(pop)
struct Q4223b0 {
    void f489b70(M4223b0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall army_tu_4223b0(int a, int b)
{
    M4223b0 m;
    m.packet_init_with_type(0x58);
    m.a = a;
    m.b = b;
    ((Q4223b0 *)&g_584ae8)->f489b70(&m);
}
