#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setelevationbrush(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    float f;
    if (!opse_dec_float(&v, &f)) {
        vm->throw_error(0xe);
        return;
    }
    int *p = &g_5a7d90[local_player_record_index].f8;
    *p = 1;
    g_5a7d90[local_player_record_index].fc = f;
}
