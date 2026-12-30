#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_geteditboxtext(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, n;
    char *o;
    ScriptValue pv;
    if (!vmc_dec_int(&v, &a)) {
        vm->error_code = 0xe;
        goto rep;
    }
    o = ((B493360 *)imp_table)->graphic_get_edit_box(a);
    if (o == 0) {
        vm->set_error_message(g_572924);
        return;
    }
    pv.tag = 8;
#ifdef __LP64__
    pv.p = *(void **)(o + 8);
#else
    pv.i = *(int *)(o + 8);
#endif
    n = vm->sp;
    if (n != 0) {
        n--;
        vm->sp = n;
        vm->stack[n] = pv;
        return;
    }
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
