#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getterrainspritedeltaproc(GameScript *vm)
{
    vm_push_valarg(vm, map_terrain_sprite_delta_proc);
}
