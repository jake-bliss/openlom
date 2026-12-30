extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
struct G2aMsg431a10 {
    char b[0x100 + 8];
    void f48cc40() __asm__("__ZN6G5PktC11packet_initEv");
};
struct G2aUi431a10 {
    void f489b70(G2aMsg431a10 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void G2aUiB::barter_send_state(G2aBarter *s)
{
    G2aMsg431a10 m;
    m.f48cc40();
    m.b[4] = 0x39;
    *(G2aBarter *)(m.b + 0x15) = *s;
    ((G2aUi431a10 *)&g_584ae8)->f489b70(&m);
}
