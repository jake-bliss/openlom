#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Q {
    int a() __asm__("__ZN3G8N21net_local_computer_idEv");
};
extern Q *network_session;
struct ArmyH : Entity {
    int army_tu_41b670();
};
int ArmyH::army_tu_41b670()
{
    Player *p = (owner >= 0 && owner < 16) ? &g_state.players[owner] : 0;
    if (p) {
        int v = PF(p, int, 5924);
        int r;
        if (network_session)
            r = network_session->a();
        else
            r = 1;
        if (v == r)
            return 1;
    }
    return 0;
}
