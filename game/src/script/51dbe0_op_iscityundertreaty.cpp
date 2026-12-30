#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
void __cdecl iscityundertreaty_q(GameScript *vm)
{
    float scr;
    GameScript *g;
    const char *msg;
    W4b4AI *ai = f51d8e0();
    if (ai == 0) {
        g = vm;
        msg = msg_no_ai;
        goto fail;
    }
    g = vm;
    {
        int id;
        int fx;
        ScriptValue v = vm_pop_raise(g);
        if (!script_value_decode(&v, &id, &fx, &scr)) {
            g->error_code = 0xe;
            goto rep;
        }
        char *c = ((W4b4Find *)g_5aa12c)->f482ac0(id, 3);
        if (c == 0) {
            msg = g_573e84;
            goto fail;
        }
        int r = ai->f51d580(c);
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (-(r != 0))); } else { (g)->throw_error(3); } } while (0);
        return;
    }
fail:
    g->set_error_message(msg);
    {
        ScriptValue z;
        z.tag = 1;
        z.i = 0;
        int n = g->sp;
        if (n != 0) {
            n--;
            g->sp = n;
            g->stack[n] = z;
            return;
        }
    }
    g->error_code = 3;
rep:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
