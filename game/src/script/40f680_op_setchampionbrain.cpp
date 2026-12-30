#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap5.h"

#include "../../include/lom/game/script/ops_w4c1.h"
void __cdecl op_setchampionbrain(GameScript *vm)
{
    float scr;
    W4c1Cb o;
    GameScript *g = vm;
    o.n = 0;
    ScriptValue v;
    unsigned t;
    int a, b;
    struct { int fx; int pad[2]; } T;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &T.fx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, &T.fx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    do {
        VM_POP_INTO(g, v);
        t = v.tag & 0xff;
        if (t == 0)
            return;
        if (t != 5 || (v.tag & 0x100)) {
            if (o.n >= 10) {
                g->set_error_message(g_555744);
                return;
            }
            int *p = &o.args[((lom_cm(lom_offmap5_v, lom_offmap5_s, 5, 28 + lom_ix(o.n) * 4) - 40) / 4)];
            switch (t) {
            case 1: *p = v.i; break;
            case 2: *p = v.i >> 8; break;
            case 4: *p = (int)v.f; break;
            default:
                g->set_error_message(g_555738);
                return;
            }
            o.n++;
        }
    } while (!(t == 5 && !(v.tag & 0x100)));
    o.a = a;
    o.b = b;
    o.tag = v.tag;
    o.payload = v.i;
    int r = ((W4c1C40efd0 *)g_5aeed0)->champion_brain_list_set(&o);
    if (g->sp == 0) {
        g->throw_error(3);
    } else {
        int n = g->sp - 1;
        g->sp = n;
        ScriptValue *s = g->stack;
        lom_cst(8, &(s[n].tag),  (1));
        lom_cst(8, &(s[n].u),  (r));
    }
}
