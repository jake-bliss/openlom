#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_previouscity(GameScript *vm)
{
    ((W4a3B52cd50 *)&g_5a7d90[local_player_record_index])->sel_previous_city();
    ((W4a3B504ce0 *)&g_584ae8)->f504ce0(1, 0);
}
