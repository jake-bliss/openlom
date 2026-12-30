#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_drawline(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    ScriptValue v;
    int a, b, c, d, e, f;
    float f1, f2;
    GameScript *g = vm;
    W4C4_POP_R(g, v);
    if (!script_value_decode(&v, &c, (int *)&f1, &f2)) {
        g->raise_error(0xe);
        return;
    }
    W4C4_POP_R(g, v);
    if (!script_value_decode(&v, &b, (int *)&f2, &f1)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (script_value_decode(&v, &a, (int *)&f2, &f1)) {
        v = g->pop();
        if (script_value_decode(&v, &d, (int *)&f2, &f1)) {
            v = g->pop();
            if (script_value_decode(&v, &e, (int *)&f2, &f1)) {
                v = g->pop();
                if (script_value_decode(&v, &f, (int *)&f2, &f1)) {
                    v = g->pop();
                    int h;
                    if (script_value_decode(&v, &h, (int *)&f2, &f1)) {
                        v = g->pop();
                        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f2, &f1)) {
                            g->raise_error(0xe);
                            return;
                        }
                        W4c4Pg *pg = (W4c4Pg *)((B491ec0 *)imp_table)->graphic_get_page(LOM_SLOT(vm));
                        if (pg == 0) {
                            g->set_error_message(msg_no_page);
                            return;
                        }
                        int r = pg->f47efd0(a, b, c);
                        pg->f4946d0(h, f, e, d, r);
                        return;
                    }
                }
            }
        }
    }
    g->throw_error(0xe);
}
