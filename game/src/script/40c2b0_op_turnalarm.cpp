#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,20,24,28,72,76,80};
static const int lom_cs0[] = {0,4,8,12,16,20,24};
#include "../../include/lom/game/script/ops_w4c1.h"
struct __attribute__((aligned(8))) W4c1Tno : W4c1Tn {
    char lom_gap_0[4]; int z4c;
};
void __cdecl op_turnalarm(GameScript *vm)
{
    float scr;
    W4c1Tno o;
    GameScript *g = vm;
    o.n = 0;
    struct {
        int x, fx;
    } z;
    ScriptValue t;
    ScriptValue w;
    unsigned tg;
    int done;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &z.x, &z.fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    o.k4 = z.x;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.k3, &z.fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.k2, &z.fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.k1, &z.fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.k0, &z.fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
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
                if (!script_value_decode(&t, &o.args[((lom_cm(lom_cv0, lom_cs0, 7, 28 + lom_ix(o.n) * 4) - 40) / 4)], &z.fx, &scr)) {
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
        unsigned r = ((W4c1C40bec0 *)g_5aee8c)->turn_alarm_list_insert(&o, -1);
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
