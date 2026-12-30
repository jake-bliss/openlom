#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_netcomputersassigned(GameScript *vm)
{
    ((W4a1B4841b0 *)g_5aa12c)->send_computers_assigned_packet();
}
