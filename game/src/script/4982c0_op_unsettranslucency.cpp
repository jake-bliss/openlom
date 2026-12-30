#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_unsettranslucency(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    unsigned *d = ((B491ec0 *)imp_table)->graphic_get_page(id);
    if (d == 0)
        vm->set_error_message(g_55c700);
    else
        d[(10)] &= ~0x10u;
}
