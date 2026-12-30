#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getterrainspritebartervalueproc(GameScript *vm)
{
    vm_push_valarg(vm, terrain_sprite_barter_value_proc);
}
