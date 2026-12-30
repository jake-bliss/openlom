#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_replaceimp(GameScript *vm)
{
    char *s;
    int id;
    char buf[100];
    {
        ScriptValue a = vm->pop_inline();
        int err = vm->error_code;
        vm->error_code = 0;
        vm->error_aux = 0;
        if (err != 0) {
            s = 0;
        } else if ((char)a.tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else {
            s = a.s;
        }
    }
    {
        ScriptValue t = vm->pop_inline();
        if (!vmc_dec_int_v(t, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    char *imp = ((B492850 *)imp_table)->graphic_get_imp(id);
    if (imp == 0) {
        vm->set_error_message(g_55c7e8);
        return;
    }
    if (!((W4b2_49b450 *)imp)->f49b450(s, 0)) {
        c3_sprintf(buf, g_55c7c0, s);
        vm->set_error_message(buf);
        return;
    }
    ((W4b2_4f6670 *)&g_584ae8)->f4f6670(imp);
}
