#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setsliderbar(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int x14, x18, x1c, x20, jx;
    float f1, f2;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (script_value_decode(&v, &x14, (int *)&f2, &f1)) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (script_value_decode(&v, &x18, (int *)&f1, &f2)) {
            v = ((W2c2VM *)g)->pop_raise_inline();
            if (script_value_decode(&v, &x1c, (int *)&f1, &f2)) {
                v = ((W2c2VM *)g)->pop_raise_inline();
                if (!script_value_decode(&v, &x20, (int *)&f1, &f2)) {
                    g->raise_error(0xe);
                    return;
                }
                v = ((W2c2VM *)g)->pop_raise_inline();
                if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f1, &f2)) {
                    g->raise_error(0xe);
                    return;
                }
                int *o = ((W4c5B492790 *)imp_table)->graphic_get_slider(LOM_SLOT(vm));
                if (o == 0) {
                    g->set_error_message(g_573088);
                    return;
                }
                o[1] = x20;
                o[2] = x1c;
                o[3] = x18;
                o[4] = x14;
                ((W4c5B4eb680 *)o)->f4eb680(o[(102)], o[(103)]);
                return;
            }
        }
    }
    g->throw_error(0xe);
}
