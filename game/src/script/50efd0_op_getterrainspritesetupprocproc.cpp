#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getterrainspritesetupprocproc(GameScript *vm)
{
    vm_push_valarg(vm, terrain_sprite_setup_proc);
}
