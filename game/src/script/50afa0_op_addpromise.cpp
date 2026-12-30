#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_addpromise(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, b, c, d, e;
    int f1, f2, f3, f4, f5, f6;
    float h1, h2, h3, h4, h5, h6;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &f1, &h1)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, &f2, &h2)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (!script_value_decode(&v, &c, &f3, &h3))
        goto err;
    v = g->pop();
    if (!script_value_decode(&v, &d, &f4, &h4))
        goto err;
    v = g->pop();
    if (!script_value_decode(&v, &e, &f5, &h5))
        goto err;
    v = g->pop();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f6, &h6)) {
err:
        g->throw_error(0xe);
        return;
    }
    char *rec = ((vm_slot) >= 0 && (vm_slot) < 16) ? player_table + ((lom_ix((vm_slot) * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(g_5739bc);
        return;
    }
    rec = (e >= 0 && e < 16) ? rec + (3440) + ((lom_ix(e * 136) - 0) / 136 * 152 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(g_57399c);
        return;
    }
    ((B50a430 *)rec)->f50a430(d, c, b, a);
}
