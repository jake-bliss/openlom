#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_getdisplaymode(GameScript *vm)
{
    int x = *((signed char *)g_5a8084 + (local_player_record_index << 10));
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    vm_push_valarg(vm, v);
}
