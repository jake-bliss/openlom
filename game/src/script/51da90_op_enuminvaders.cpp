#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enuminvaders(GameScript *vm)
{
    W4b4AI *ai = f51d8e0();
    if (ai == 0) {
        vm->set_error_message(msg_no_ai);
        return;
    }
    ScriptValue p = vm->pop_inline();
    if (!W2c1ClrErr(vm)) {
        if ((char)p.tag == 6 && !(p.tag & 0x100))
            goto ok;
        vm->throw_error(0x12);
    }
    p.tag = 0;
ok:
    int n;
    {
        ScriptValue a = vm->pop_inline();
        if (!vmc_dec_int(&a, &n)) {
            vm->throw_error(0xe);
            return;
        }
    }
    ai->f51d6b0(vm, p.tag, LOM_SVV(p), n);
}
