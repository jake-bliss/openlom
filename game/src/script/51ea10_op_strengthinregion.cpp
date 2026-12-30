#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_strengthinregion(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int b, fx;
    float ff;
    GameScript *g = vm;
    ScriptValue v = vm_pop_raise(g);
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->error_code = 0xe;
        goto rep;
    }
    v = vm_pop_raise(g);
    if (!script_value_decode(&v, &b, (int *)&ff, (float *)&fx)) {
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
            int r = ai->f51c9e0(b, LOM_SLOT(vm));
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
