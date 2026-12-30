#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_compresscontainer(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    void *o = ((W4a2B4927f0 *)&g_reg_5a7b50)->graphic_get_container(id);
    if (o)
        ((W4a2B46cfd0 *)o)->f46cfd0();
}
