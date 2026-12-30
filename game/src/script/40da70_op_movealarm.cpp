#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/script/ops_w4c1.h"
struct W4c1Mo : W4c1Mv {
    char lom_gap_0[4]; int z44;
};
void __cdecl op_movealarm(GameScript *vm)
{
    float scr;
    W4c1Mo o;
    GameScript *g = vm;
    o.n = 0;
    ScriptValue v;
    int fx;
    if (g->sp < g->stack_limit) {
        ScriptValue *s0 = g->stack;
        int n0 = g->sp + 1;
        g->sp = n0;
        v = s0[n0 - 1];
    } else {
        g->raise_error(6);
        v.tag = 0;
    }
    if (!script_value_decode(&v, &o.id, &fx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    VM_POP_INTO(g, o.a);
    if ((o.a.tag & 0xff) != 5) {
        g->set_error_message(g_555738);
        return;
    }
    if (o.a.tag & 0x100) {
        g->set_error_message(g_555738);
        return;
    }
    unsigned tg;
    int done;
    do {
        VM_POP_INTO(g, v);
        tg = v.tag & 0xff;
        if (tg == 0)
            return;
        if (tg != 5 || (v.tag & 0x100)) {
            if (o.n >= 10) {
                g->set_error_message(g_555744);
                return;
            }
            int *p = &o.args[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(o.n) * 4) - 40) / 4)];
            switch (tg) {
            case 1: *p = v.i; break;
            case 2: *p = v.i >> 8; break;
            case 4: *p = (int)v.f; break;
            default:
                g->set_error_message(g_555738);
                return;
            }
            o.n++;
        }
        done = (tg == 5 && !(v.tag & 0x100)) ? 1 : 0;
    } while (!done);
    o.b = v;
    unsigned r = ((W4c1C40d5f0 *)g_5aeeb0)->move_alarm_list_insert(&o, -1);
    if (g->sp != 0) {
        int n = g->sp - 1;
        g->sp = n;
        ScriptValue *s = g->stack;
        lom_cst(8, &(s[n].tag),  (1));
        lom_cst(8, &(s[n].u),  (r));
    } else {
        g->throw_error(3);
    }
}
