#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getterrainspritechangeownershipproc(GameScript *vm)
{
    vm_push_valarg(vm, terrain_sprite_owner_change_proc);
}
