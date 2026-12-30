#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_currentdialog(GameScript *vm)
{
    int x = current_dialog_id;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
