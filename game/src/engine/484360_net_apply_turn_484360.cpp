#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern int g_573428;
struct G5GsT : GameState { int net_apply_turn_484360(int *p); };
int G5GsT::net_apply_turn_484360(int *p)
{
    int same;
    if (network_session != 0) {
        int a = network_session->f390;
        int b = network_session->net_local_computer_id();
        same = a == b;
    } else {
        same = 1;
    }
    if (!same) {
        g_573428 = *p;
        net_begin_turn_4843d0();
    }
    return 1;
}
