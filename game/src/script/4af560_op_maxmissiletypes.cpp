#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h.h"
void __cdecl op_maxmissiletypes(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    int ec = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (ec) {
        vm->set_error_message(g_55ccb8);
        return;
    }
    if (!spell_missile_type_table.f4af3e0(x))
        vm->set_error_message(g_55cca0);
}
