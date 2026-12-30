#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
void __cdecl op_deselectfaith(GameScript *vm)
{
    int n;
    if (network_session != 0)
        n = network_session->net_local_computer_id();
    else
        n = 1;
    ((W4a4B4b7b10 *)&g_state)->f4b7b10(n - 1, -1);
}
