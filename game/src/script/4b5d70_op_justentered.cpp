#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_justentered(GameScript *vm)
{
    if (network_session) {
        int r = network_session->net_local_computer_id();
        ((W4a1B4888 *)g_5aa12c)->f4b8e20(r);
    }
}
