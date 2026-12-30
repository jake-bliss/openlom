#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_savescriptwindow(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    char *s;
    if (W2c1ClrErr(vm)) {
        s = 0;
    } else if ((v.tag & 0xff) == 8) {
        s = LOM_SVS(char *, v);
    } else {
        vm->throw_error(0xe);
        s = 0;
    }
    if (s) {
        int r = ((B4c9990 *)g_584d60)->script_window_save_list(s);
        VM_PUSH_LOCALVAL(vm, 1, r ? -1 : 0);
    }
}
