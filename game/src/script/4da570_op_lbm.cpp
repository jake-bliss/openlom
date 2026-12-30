#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_lbm(GameScript *vm)
{
    char *s;
    char buf[300];
    {
        ScriptValue v = vm->pop_inline();
        int e = vm->error_code;
        vm->error_code = 0;
        vm->error_aux = 0;
        if (e != 0) {
            s = 0;
        } else if ((char)v.tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else {
            s = v.s;
        }
    }
    if (s != 0) {
        int id = W4B3_PAGES->graphic_load_page_lbm(s);
        if (id < 0) {
            c3_sprintf(buf, g_5726bc, s);
            vm->set_error_message(buf);
        }
        ScriptValue o;
        o.tag = 1;
        o.i = id;
        vm_push_valarg(vm, o);
    }
}
