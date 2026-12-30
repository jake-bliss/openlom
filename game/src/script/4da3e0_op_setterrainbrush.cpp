#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setterrainbrush(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    int *p = &g_5a7d90[local_player_record_index].f4;
    *p = x;
    g_5a7d90[local_player_record_index].f8 = 0;
}
