#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
#include "../../include/lom/lp64.h"
extern char g_5727ec[], g_5727d8[], g_572798[];
void __cdecl op_setdoodadinfo(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    ScriptValue v;
    int d4, d3, d2, d1, pid;
    float f1, f2;
    GameScript *g = vm;
    W4C4_POP_R(g, v);
    if (script_value_decode(&v, &d4, (int *)&f1, &f2)) {
        W4C4_POP_R(g, v);
        if (!script_value_decode(&v, &d3, (int *)&f2, &f1)) {
            g->raise_error(0xe);
            return;
        }
        W4C4_POP_R(g, v);
        if (!script_value_decode(&v, &d2, (int *)&f2, &f1)) {
            g->raise_error(0xe);
            return;
        }
        W4C4_POP_R(g, v);
        if (!script_value_decode(&v, &d1, (int *)&f2, &f1)) {
            g->raise_error(0xe);
            return;
        }
        W4C4_POP_R(g, v);
        if (!script_value_decode(&v, &pid, (int *)&f2, &f1)) {
            g->raise_error(0xe);
            return;
        }
        v = g->pop();
        if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f2, &f1)) {
            if (d1 < 0 || d2 < 0 || d3 < 0 || d4 < 0) {
                g->set_error_message(g_572798);
                return;
            }
            unsigned *pg = ((B491ec0 *)imp_table)->graphic_get_page(pid);
            if (pg == 0) {
                g->set_error_message(g_5727ec);
                return;
            }
            int *o = (int *)((B492760 *)imp_table)->graphic_get_doodad(LOM_SLOT(vm));
            if (LOM_SLOT(vm) < 0) {
                g->set_error_message(g_5727d8);
                return;
            }
            o[(2)] = d1;
            o[(3)] = d2;
            o[(4)] = d3;
            o[(5)] = d4;
            lom_cst(8, &(o[0]),  ((long)pg));
            return;
        }
    }
    g->throw_error(0xe);
}
