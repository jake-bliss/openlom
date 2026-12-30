#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_crop(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    W4c3Rc r;
    GameScript *g = vm;
    float f1, f2;
    {
        ScriptValue s = g->pop();
        if (!script_value_decode(&s, &r.d, (int *)&f1, &f2)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = g->pop();
        if (!script_value_decode(&s, &r.c, (int *)&f2, &f1)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = g->pop();
        if (!script_value_decode(&s, &r.b, (int *)&f2, &f1)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = g->pop();
        if (!script_value_decode(&s, &r.a, (int *)&f2, &f1)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = g->pop();
        if (!script_value_decode(&s, LOM_SLOT_ADDR(vm), (int *)&f2, &f1)) {
            g->throw_error(0xe);
            return;
        }
    }
    if (((W4c3B491C20 *)imp_table)->graphic_slot_at(LOM_SLOT(vm)) == 0) {
        g->set_error_message(g_55c598);
        return;
    }
    int n = ((W4c3B4925F0 *)imp_table)->graphic_new_crop(LOM_SLOT(vm), r);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (n)); } else { (g)->throw_error(3); } } while (0);
}
