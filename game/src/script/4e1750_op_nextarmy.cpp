#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
void __cdecl op_nextarmy(GameScript *vm)
{
    ((W4a4B52c930 *)&g_5a7d90[local_player_record_index])->sel_next_army();
    ((W4a4B504ce0 *)&g_584ae8)->f504ce0(1, 0);
}
