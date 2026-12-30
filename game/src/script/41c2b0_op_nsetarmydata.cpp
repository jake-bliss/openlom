#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
void __cdecl op_nsetarmydata(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    if ((v.tag & 0xff) == 0)
        return;
    int field, id;
    {
        ScriptValue w = vm->pop_inline();
        if (!vmc_dec_int(&w, &field)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue w = vm->pop_inline();
        if (!vmc_dec_int(&w, &id)) {
            vm->raise_error(0xe);
            return;
        }
    }
    if (id >= -7 && id <= -3) {
        vm->set_error_message(g_555994);
        return;
    }
    Entity *e = g_state.lookup_army(id, 0x2f);
    if (e == 0) {
        vm->set_error_message(msg_no_army);
        return;
    }
    ((OgGS *)&g_state)->f41c490(id, field, v);
}
