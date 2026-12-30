#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_enumnetworkcomputers(GameScript *vm)
{
    if (network_session)
        network_session->enum_computers();
    int r;
    if (network_session && network_session->num_computers >= 1)
        r = network_session->num_computers;
    else
        r = 1;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
