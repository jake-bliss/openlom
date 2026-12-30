#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_poollength(GameScript *vm)
{
    int x = imp_table;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
