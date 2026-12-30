#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_thiscomputer(GameScript *vm)
{
    int r = network_session ? network_session->net_local_computer_id() : 1;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
