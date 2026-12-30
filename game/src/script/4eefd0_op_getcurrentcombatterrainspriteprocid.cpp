#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getcurrentcombatterrainspriteprocid(GameScript *vm)
{
    ScriptValue v;
    v.i = combat_terrain_sprite_proc_id;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
