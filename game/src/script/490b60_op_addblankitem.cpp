#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_addblankitem(GameScript *vm)
{
    EngDialog *d;
    if (!fetch_dialog(vm, &d))
        return;
    int r = ((W2Dl *)d)->dialog_add_blank_item();
    if (r < 0)
        vm->set_error_message(g_55c478);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
