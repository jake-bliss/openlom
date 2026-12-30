#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_editbox(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, c, d, e;
    lom_iptr s;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx))
        goto err;
    v = g->pop();
    if (W2c1ClrErr(g)) {
        s = 0;
    } else if ((v.tag & 0xff) == 8) {
        s = LOM_P2I(LOM_SVS(char *, v));
    } else {
        g->throw_error(0xe);
        s = 0;
    }
    v = g->pop();
    if (!script_value_decode(&v, &d, (int *)&fc, (float *)&fx))
        goto err;
    v = g->pop();
    if (!script_value_decode(&v, &e, (int *)&fc, (float *)&fx))
        goto err;
    v = g->pop();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    g->push(1, LOM_SVN(((B493420 *)&g_reg_5a7b50)->graphic_new_edit_box(e, d, s, c, b, a, LOM_SLOT(vm))));
    return;
err:
    g->throw_error(0xe);
}
