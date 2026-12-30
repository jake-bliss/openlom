#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_currentdialogitem(GameScript *vm)
{
    int x = current_dialog_item_index;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
