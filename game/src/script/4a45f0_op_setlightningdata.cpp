#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setlightningdata(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    if ((v.tag & 0xff) == 0)
        return;
    int id;
    {
        ScriptValue w = vm->pop_inline();
        if (!vmc_dec_int(&w, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (lightning_current == 0) {
        vm->set_error_message(g_55c988);
        return;
    }
    LOM_PUSHCOPY(vm, v);
    ((B4a44f0 *)lightning_current)->lightning_set_data(vm, id);
}
