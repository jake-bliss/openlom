#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setplayerflagimp(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, b, a;
    EngPlayerRec *p;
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
    ScriptValue t;
    if (g->sp < g->stack_limit) {
        ScriptValue *st = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        t = st[n - 1];
    } else {
        g->throw_error(6);
        t.tag = 0;
        t.i = a;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
        return;
    }
    p = (LOM_SLOT(vm) >= 0 && LOM_SLOT(vm) < 16) ? &g_players[LOM_SLOT(vm)] : 0;
    if (p)
        ((B4bb7b0 *)p)->player_set_flag_imp(t.tag, LOM_SVQ(t), b, a);
    else
        g->set_error_message(g_55d75c);
}
