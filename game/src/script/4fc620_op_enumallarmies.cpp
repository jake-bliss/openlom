#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumallarmies(GameScript *vm)
{
    ScriptValue v = ((W2d1VM *)vm)->pop_raise_inline();
    unsigned tg = v.tag;
    lom_svpay pv = LOM_SVV(v);
    if (vmc_41da00(vm) == 0) {
        if ((char)tg != 6 || (tg & 0x100)) {
            vm->throw_error(0x12);
            tg = 0;
            W2d1ClrErr(vm);
        }
    } else {
        tg = 0;
    }
    if ((unsigned char)tg) {
        W4a2E *e = ((W4a2B4fbed0 *)map_entity_table)->f4fbed0(0);
        while (e != 0) {
            W4a2E *n = ((W4a2B4fbed0 *)map_entity_table)->f4fbed0(e);
            int r = e->f28;
            VM_PUSH_LOCALVAL(vm, 1, r);
            vm->exec_value(tg, pv);
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                break;
            e = n;
        }
    }
}
