#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_enumnetworkgames(GameScript *vm)
{
    if (network_session)
        network_session->enum_games();
    int r;
    if (network_session)
        r = network_session->num_games;
    else
        r = 1;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
