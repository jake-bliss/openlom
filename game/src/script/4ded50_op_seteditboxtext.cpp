#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_seteditboxtext(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    lom_iptr s;
    if (W2c1ClrErr(vm)) {
        s = 0;
    } else if ((v.tag & 0xff) != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = LOM_SVQ(v);
    }
    v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    char *o = ((B493360 *)imp_table)->graphic_get_edit_box(a);
    if (o == 0) {
        vm->set_error_message(g_572924);
        return;
    }
#ifdef __LP64__
    *(char **)(o + 8) = LOM_I2P(char *, s);
#else
    *(int *)(o + 8) = s;
#endif
}
