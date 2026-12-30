#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getterraintypename(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    lom_iptr r = ((B508f70 *)terrain_types)->f508f70(id);
    if (r == 0) {
        vm->set_error_message(g_572950);
        VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(g_579274));
    } else {
        VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(LOM_I2P(char *, r)));
    }
}
