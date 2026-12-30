#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap6.h"

#include "../../include/lom/game/script/ops_w4c1.h"
struct __attribute__((aligned(8))) W4c1Tko : W4c1Tk {
    char lom_gap_0[4]; int z48;
};
void __cdecl op_tickalarm(GameScript *vm)
{
    float scr;
    W4c1Tko o;
    GameScript *g = vm;
    o.n = 0;
    int x, fx;
    ScriptValue t;
    ScriptValue w;
    unsigned tg;
    int done;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &x, &fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    o.k3 = x;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.k2, &fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &x, &fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    o.k1 = x;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &x, &fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    o.k0 = x;
    {
        do {
            VM_POP_INTO(g, w);
            t = w;
            tg = t.tag & 0xff;
            if (tg == 0)
                return;
            if (tg != 5 || (t.tag & 0x100)) {
                if (o.n >= 10) {
                    g->set_error_message(g_555744);
                    return;
                }
                if (!script_value_decode(&t, &o.args[((lom_cm(lom_offmap6_v, lom_offmap6_s, 6, 24 + lom_ix(o.n) * 4) - 32) / 4)], &fx, &scr)) {
                    g->set_error_message(g_555738);
                    return;
                }
                o.n++;
            }
            done = (tg == 5 && !(t.tag & 0x100)) ? 1 : 0;
        } while (!done);
        o.tag = t.tag;
        o.payload = t.i;
    }
    {
        unsigned r = ((W4c1C40b460 *)g_5aee78)->tick_alarm_list_insert(&o, -1);
        if (g->sp != 0) {
            int n = g->sp - 1;
            g->sp = n;
            ScriptValue *s = g->stack;
            lom_cst(8, &(s[n].tag),  (1));
            lom_cst(8, &(s[n].u),  (r));
            return;
        }
        g->error_code = 3;
    }
tail:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
