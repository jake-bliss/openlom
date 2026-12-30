#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_previousarmymps(GameScript *vm)
{
    ((W4a1Rec *)&g_5a7d90[local_player_record_index])->f52cb40();
    ((W4a1B504ce0 *)&g_584ae8)->f504ce0(1, 0);
}
