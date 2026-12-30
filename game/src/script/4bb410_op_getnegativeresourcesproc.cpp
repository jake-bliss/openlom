#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_getnegativeresourcesproc(GameScript *vm)
{
    vm_push_valarg(vm, negative_resources_proc);
}
