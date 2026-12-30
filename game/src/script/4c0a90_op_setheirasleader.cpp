#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_setheirasleader(GameScript *vm)
{
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        int id = *(int *)((char *)u + (144));
        EngPlayerRec *p = (id >= 0 && id < 16) ? &g_players[id] : 0;
        if (p == 0) {
            vm->set_error_message(g_55d918);
            return;
        }
        if (!((W2PR *)p)->player_set_heir_as_leader(u, idx))
            vm->set_error_message(g_55d8f0);
    }
}
