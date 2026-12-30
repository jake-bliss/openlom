extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g5pktd.h"
struct G1AQr {
    void f489b70(void *) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall spell_send_magic_attack(Entity *a, Entity *b, int *src)
{LOM_UNSHIFTED("src/eng/405260_spell_send_magic_attack.cpp: view parted pointee: T:G1BEnt@src/eng/40a0e0_combat_best_cone_target.cpp + 0x0 as A:__Z23spell_send_magic_attackP6EntityS0_Pi:1"); LOM_UNSHIFTED("src/eng/405260_spell_send_magic_attack.cpp: view parted pointee: T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp + 0x0 as A:__Z23spell_send_magic_attackP6EntityS0_Pi:1");
    G1APkt m;
    ((G5PktD *)&m)->packet_init_with_type(0x44);
    m.w15 = lom_cld(8, &(a->id));
    m.w1d = lom_cld(8, &(b->id));
    m.w21 = -1;
    m.w19 = 4;
    m.b25 = 0;
#ifdef __LP64__
    __builtin_memcpy((char *)&m + __builtin_offsetof(G1APkt, body), src, 15 * 8);
#else
    for (int i = 0; i < 15; i++)
        m.body[i] = src[i];
#endif
    ((G1AQr *)&g_res)->f489b70(&m);
}
