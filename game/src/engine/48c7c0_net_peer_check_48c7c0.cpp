#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __cdecl f48c250(int a) __asm__("__Z14is_peer_48c250i");
#ifdef __LP64__
int net_peer_check_48c7c0(void)
{
    return f48c250(network_session != 0 ? network_session->net_local_computer_id() : 1);
}
#else
void net_peer_check_48c7c0(void)
{
    f48c250(network_session != 0 ? network_session->net_local_computer_id() : 1);
}
#endif
