#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_doodad(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, c, d, id;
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
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (!script_value_decode(&v, &d, (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
        return;
    }
    if (LOM_SLOT(vm) < 0 || c < 0 || b < 0 || a < 0) {
        g->set_error_message(g_572798);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    id = ((B491ef0 *)&g_reg_5a7b50)->graphic_new_doodad(d, LOM_SLOT(vm), c, b, a);
    if (id < 0)
        g->set_error_message(g_5727b4);
    g->push(1, LOM_SVN(id));
}
