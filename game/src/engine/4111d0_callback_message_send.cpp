extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct G1CBody4111d0 {
    int w[13];
};
struct G1CMsg4111d0 : G5PktD {
    char p00[0x15];
    int v;
    G1CBody4111d0 body;
    char tail[0x108 - 0x15 - 4 - 0x34];
};
#pragma pack(pop)
struct G1CNet584ae8 {
    int f489b70(G1CMsg4111d0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall callback_message_send(G1CBody4111d0 *src, int v)
{
    G1CMsg4111d0 m;
    m.packet_init_with_type(0x5c);
    G1CBody4111d0 *p = src;
    int q = v;
    m.body = *p;
    m.v = q;
    ((G1CNet584ae8 *)&g_584ae8)->f489b70(&m);
}
