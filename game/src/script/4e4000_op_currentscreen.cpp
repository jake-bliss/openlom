#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_currentscreen(GameScript *vm)
{
    ScriptValue v;
    v.tag = 1;
    v.i = g_5a8078[local_player_record_index << 8];
    vm_push_valarg(vm, v);
}
