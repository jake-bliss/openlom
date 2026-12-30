#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setbuttonsticker(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int st, fx;
    float f;
    {
        ScriptValue a = g->pop_inline();
        if (!vmc_dec_int_v(a, &st)) {
            g->raise_error(0xe);
            return;
        }
    }
    ScriptValue b;
    VM_POP_INTO(g, b);
    if (!script_value_decode(&b, LOM_SLOT_ADDR(vm), &fx, &f)) {
        g->throw_error(0xe);
        return;
    }
    W4b3Btn *p = W4B3_CTLS->graphic_get_button(LOM_SLOT(vm));
    if (p == 0) {
        g->set_error_message(g_572874);
        return;
    }
    void *d = W4B3_DOODS->graphic_get_doodad(st);
    lom_cst(8, &(p->f8),  (0));
    p->f4 = d;
}
