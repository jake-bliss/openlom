#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_center_toolip_quick(GameScript *vm)
{
    float scr;
    int x, b, y;
    GameScript *g = vm;
    ((W4c3B473930 *)g_5a9e04)->tooltip_hide();
    ScriptValue a = g->pop_inline();
    ScriptValue v;
    unsigned tg;
    lom_iptr s;
    if (W2c1ClrErr(g)) {
        s = 0;
    } else if ((a.tag & 0xff) != 8) {
        g->throw_error(0xe);
        s = 0;
    } else {
        s = LOM_P2I(LOM_SVS(char *, a));
    }
    if (s) {
        if (g->sp < g->stack_limit) {
            ScriptValue *_s = g->stack;
            int _n = g->sp + 1;
            g->sp = _n;
            v = _s[_n - 1];
        } else {
            g->throw_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &x, &b, &scr)) {
            g->throw_error(0xe);
            return;
        }
        ScriptValue w = g->pop_inline();
        LOM_SVW(v, LOM_SVV(w));
        if (!vmc_dec_int_tp(w.tag, v.i, &y)) { g->raise_error(0xe); return; }
        ((W4c3B473790 *)g_5a9e04)->f473790(y, x, s, 1, 1);
    }
}
