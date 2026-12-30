#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_waterstrengthinregion(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct { int b; int water; float ff; int fx; int air; int land; ScriptValue v; } T;
    GameScript *g = vm;
    T.v = vm_pop_raise(g);
    if (!script_value_decode(&T.v, LOM_SLOT_ADDR(vm), &T.fx, &T.ff)) {
        g->error_code = 0xe;
        goto rep;
    }
    T.v = vm_pop_raise(g);
    if (!script_value_decode(&T.v, &T.b, (int *)&T.ff, (float *)&T.fx)) {
        g->error_code = 0xe;
        goto rep;
    }
    {
        W4b4AI *ai = f51d8e0();
        if (ai == 0) {
            g->set_error_message(msg_no_ai);
            int n = g->sp;
            if (n != 0) {
                n--;
                g->sp = n;
                lom_cst(8, &(g->stack[n].tag),  (1));
                lom_cst(8, &(g->stack[n].i),  (0));
                return;
            }
        } else {
            ai->f51ca10(T.b, LOM_SLOT(vm), &T.land, &T.water, &T.air);
            int r = T.water;
            int n = g->sp;
            if (n != 0) {
                n--;
                g->sp = n;
                lom_cst(8, &(g->stack[n].tag),  (1));
                lom_cst(8, &(g->stack[n].i),  (r));
                return;
            }
        }
        g->error_code = 3;
    }
rep:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
