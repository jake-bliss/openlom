#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_mapw(GameScript *vm)
{
    ScriptValue v;
    v.i = map_grid_width;
    v.tag = 1;
    vm_push_valarg(vm, v);
}
