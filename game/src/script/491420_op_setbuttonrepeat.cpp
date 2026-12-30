#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_setbuttonrepeat(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    EngDialog *d;
    if (fetch_dialog(vm, &d)) {
        int *r = ((B48d810 *)d)->dialog_item_at(a);
        if (r == 0) {
            vm->set_error_message(g_55c54c);
            return;
        }
        int *b = ((W4a1B493330 *)&g_reg_5a7b50)->graphic_get_button(r[(4)]);
        if (b == 0) {
            vm->set_error_message(g_55c52c);
            return;
        }
        b[(6)] |= 0x10;
    }
}
