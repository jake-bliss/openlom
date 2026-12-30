#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/script/ops_w4c1.h"
struct __attribute__((aligned(8))) W4c1Dco : W4c1Dc {
    char lom_gap_0[4]; int z44;
};
void __cdecl op_discoveralarm(GameScript *vm)
{
    float scr;
    W4c1Dco o;
    GameScript *g = vm;
    o.n = 0;
    int fx;
    ScriptValue t;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &o.a2, &fx, &scr)) {
            g->error_code = 0xe;
            goto tail;
        }
    }
    {
        ScriptValue v2 = g->pop();
        if (!script_value_decode(&v2, &o.a1, &fx, &scr)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v3 = g->pop();
        if (!script_value_decode(&v3, &o.a0, &fx, &scr)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue w;
        unsigned tg;
        int done;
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
                if (!script_value_decode(&t, &o.args[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(o.n) * 4) - 40) / 4)], &fx, &scr)) {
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
    if (o.f40dfb0()) {
        unsigned r = ((W4c1C40e0b0 *)g_5aeec0)->discover_alarm_list_insert(&o, -1);
        if (g->sp != 0) {
            int n = g->sp - 1;
            g->sp = n;
            ScriptValue *s = g->stack;
            lom_cst(8, &(s[n].tag),  (1));
            lom_cst(8, &(s[n].u),  (r));
            return;
        }
    } else {
        g->set_error_message(g_55577c);
        if (g->sp != 0) {
            int n = g->sp - 1;
            g->sp = n;
            ScriptValue *s = g->stack;
            lom_cst(8, &(s[n].tag),  (1));
            lom_cst(8, &(s[n].i),  (-1));
            return;
        }
    }
    g->error_code = 3;
tail:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
