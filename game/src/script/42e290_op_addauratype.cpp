#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/game/script/ops_w4c1_c.h"
void __cdecl op_addauratype(GameScript *vm)
{
    float scr;
    W4c1Au o;
    GameScript *g = vm;
    int fx;
    VM_POP_INTO(g, o.a);
    VM_POP_INTO(g, o.b);
    VM_POP_INTO(g, o.c);
    VM_POP_INTO(g, o.d);
    {
        ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &o.z24, &fx, &scr)) {
            g->raise_error(0xe);
            return;
        }
    }
    if (!g->pop_int(&o.z20))
        return;
    int r = ((W4c1C42e160 *)g_5cd334)->aura_type_table_add(&o);
    if (g->sp == 0) {
        g->raise_error(3);
    } else {
        int n = g->sp - 1;
        g->sp = n;
        ScriptValue *s = g->stack;
        lom_cst(8, &(s[n].tag),  (1));
        lom_cst(8, &(s[n].i),  (r));
    }
    if (r < 0)
        g->set_error_message(g_555eb4);
}
