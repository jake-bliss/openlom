#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct G1CBody40f070 {
    int w[19];
};
struct G1CMsg40f070 : G5PktD {
    char p00[0x15];
    G1CBody40f070 body;
    char tail[0x108 - 0x15 - 0x4c];
};
#pragma pack(pop)
struct G1CNet40f070 {
    int f489b70(G1CMsg40f070 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
#ifdef __LP64__
extern "C" void lom_brain_pack(const void *node, int *w);
#endif
void __stdcall champion_brain_send(G1CBody40f070 *src)
{
    G1CBody40f070 *p = src;
    G1CMsg40f070 m;
    m.packet_init_with_type(0x5b);
#ifdef __LP64__
    lom_brain_pack(p, m.body.w);
#else
    m.body = *p;
#endif
    ((G1CNet40f070 *)&g_584ae8)->f489b70(&m);
}
