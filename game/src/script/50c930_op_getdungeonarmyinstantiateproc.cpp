#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_getdungeonarmyinstantiateproc(GameScript *vm)
{
    vm_push_valarg(vm, dungeon_army_instantiate_proc);
}
