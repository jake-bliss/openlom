#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_setpagepalette(GameScript *vm)
{
    int a, b;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!vmc_dec_int(&v, &b)) {
        vm->throw_error(0xe);
        return;
    }
    unsigned *src = ((B491ec0 *)imp_table)->graphic_get_page(a);
    unsigned *dst = ((B491ec0 *)imp_table)->graphic_get_page(b);
    if (src == 0) {
        vm->set_error_message(g_572660);
        return;
    }
    if (dst == 0) {
        vm->set_error_message(g_57264c);
        return;
    }
    if (lom_cld(8, &(dst[(8)])) == 0) {
        vm->set_error_message(g_57262c);
        return;
    }
    lom_cst(8, &(dst[(8)]),  (lom_cld(8, &(src[(8)]))));
}
