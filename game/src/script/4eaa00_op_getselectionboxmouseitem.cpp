#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
struct B492820 { char *graphic_get_selection_box(int) __asm__("__ZN8G6ImpArr25graphic_get_selection_boxEi"); };
void __cdecl op_getselectionboxmouseitem(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        return;
    }
    char *o = ((B492820 *)imp_table)->graphic_get_selection_box(x);
    if (o == 0) {
        vm->set_error_message(g_572af0);
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, *(int *)(o + ( 572 )));
}
