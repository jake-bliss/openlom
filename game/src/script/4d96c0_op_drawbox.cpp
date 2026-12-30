#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_drawbox(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    ScriptValue v;
    int c, b, a, y2, x2, y1, id;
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
        if (script_value_decode(&v, &y2, (int *)&f2, &f1)) {
            v = g->pop();
            if (script_value_decode(&v, &x2, (int *)&f2, &f1)) {
                v = g->pop();
                if (script_value_decode(&v, &y1, (int *)&f2, &f1)) {
                    v = g->pop();
                    if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f2, &f1)) {
                        v = g->pop();
                        if (!script_value_decode(&v, &id, (int *)&f2, &f1)) {
                            g->raise_error(0xe);
                            return;
                        }
                        W4c4Pg2 *pg = (W4c4Pg2 *)((B491ec0 *)imp_table)->graphic_get_page(id);
                        if (pg == 0) {
                            g->set_error_message(msg_no_page);
                            return;
                        }
                        int r = pg->f47efd0(a, b, c);
                        int x1 = LOM_SLOT(vm);
                        if (x2 < x1) {
                            int t = x1;
                            x1 = x2;
                            x2 = t;
                        }
                        if (y2 < y1) {
                            int t = y1;
                            y1 = y2;
                            y2 = t;
                        }
                        pg->f497270(x1, y1, x2 + (1 - x1), (y2 - y1) + 1, r);
                        return;
                    }
                }
            }
        }
    }
    g->throw_error(0xe);
}
