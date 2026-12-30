#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_setbuttonnofeedback(GameScript *vm)
{
    float fc, f10;
    int a;
    ScriptValue v = vm->pop_inline();
    int b;
    if (!vmc_dec_int(&v, &b)) {
        vm->raise_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!script_value_decode(&v, &a, (int *)&f10, &fc)) {
        vm->throw_error(0xe);
        return;
    }
    char *o = ((B493330_d2 *)imp_table)->graphic_get_button(a);
    if (o == 0) {
        vm->set_error_message(msg_no_button);
        return;
    }
    if (b != 0)
        *(unsigned *)(o + (24)) |= 8;
    else
        *(unsigned *)(o + (24)) &= ~8u;
}
