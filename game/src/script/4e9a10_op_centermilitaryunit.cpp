#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_centermilitaryunit(GameScript *vm)
{
    int a, i1;
    float f1;
    ScriptValue v = ((W2d1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &i1, &f1)) {
        vm->throw_error(0xe);
        return;
    }
    int owner = g_5a7d90[local_player_record_index].f0;
    if (owner == combat_attacker_player || owner == combat_defender_player) {
        int r = ((W4a3B406a80 *)g_5ae958)->f406a80(owner, a);
        ((W4a3B51ab30 *)g_5876d0)->f51ab30(r % g_5ae9c4, r / g_5ae9c4, 0x140, 0xc0);
        ((W4a3B504b80 *)&g_584ae8)->f504b80();
        ((W4a3B504ce0 *)&g_584ae8)->f504ce0(1, 0);
    }
}
