#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_getregiontoinvade(GameScript *vm)
{
    void *o = w4a3_f51d8e0();
    if (o == 0) {
        vm->set_error_message(msg_no_ai);
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        int r = ((W4a3B51d560 *)o)->f51d560();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
