#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_ishost(GameScript *vm)
{
    int r;
    if (network_session) { int h = network_session->f390; r = h == network_session->net_local_computer_id(); } else r = 1;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
