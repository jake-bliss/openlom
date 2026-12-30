#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setselectionbox(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int x20, x1c, jx;
    float f1, f2;
    ScriptValue a = g->pop_inline();
    ScriptValue v;
    W4C5_POPT(g, v, a);
    if (script_value_decode(&v, &x20, &jx, &f1)) {
        W4C5_POPT(g, v, a);
        if (script_value_decode(&v, &x1c, (int *)&f2, (float *)&jx)) {
            W4C5_POPT(g, v, a);
            if (script_value_decode(&v, LOM_SLOT_ADDR(vm), &jx, &f2)) {
                int *o = ((W4c5B492820 *)imp_table)->graphic_get_selection_box(LOM_SLOT(vm));
                if (o != 0)
                    ((W4c5B4ea340 *)o)->f4ea340(x1c, x20, a.tag, LOM_SVQ(a));
                return;
            }
        }
    }
    g->throw_error(0xe);
}
