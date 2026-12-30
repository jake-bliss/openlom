extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#pragma pack(push, 1)
struct M4f0 : G5PktD {
    char p00[4];
    char type;
    char p05[0x10];
    int a[15];
    char tail[0x108 - 0x15 - 60];
};
#pragma pack(pop)
struct Q4f0 { int f489b70(M4f0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70"); };
struct C4f0 { void spell_send_effect_packet(const int *src); };
void C4f0::spell_send_effect_packet(const int *src)
{
    M4f0 m;
    m.packet_init_with_type(0x1b);
#ifdef __LP64__
    __builtin_memcpy((char *)&m + __builtin_offsetof(M4f0, a), src, 15 * 8);
#else
    for (int i = 0; i < 15; i++) m.a[i] = src[i];
#endif
    ((Q4f0 &)g_584ae8).f489b70(&m);
}
