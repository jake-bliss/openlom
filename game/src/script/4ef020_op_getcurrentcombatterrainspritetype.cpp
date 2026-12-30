#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getcurrentcombatterrainspritetype(GameScript *vm)
{
    ScriptValue v;
    v.i = current_combat_terrain_sprite_type;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
