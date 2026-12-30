#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_addquest(GameScript *vm)
{
    int st, id;
    {
        ScriptValue a = vm->pop_inline();
        if (!vmc_dec_int_v(a, &st)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue b = vm->pop_inline();
        if (!vmc_dec_int_v(b, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (((W4b3_4c3b60 *)quest_definition_table)->f4c3b60(id))
        ((W4b3_4c3de0 *)&quest_log)->f4c3de0(id, st);
}
