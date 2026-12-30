#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_buttonframe(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, c, d, e;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (!script_value_decode(&v, &d, (int *)&fc, (float *)&fx) || (v = g->pop(), !script_value_decode(&v, &e, (int *)&fc, (float *)&fx))) {
        g->throw_error(0xe);
        return;
    }
    g->push(1, LOM_SVN(((B492940 *)&g_reg_5a7b50)->graphic_new_button_frame(e, d, c, b, a, LOM_SLOT(vm))));
}
