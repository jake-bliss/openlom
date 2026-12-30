#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setcontainerselectedoutlinecolor(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int c, b, a;
    float f10, fc;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&fc, &f10))
        goto bad;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&f10, &fc))
        goto bad;
    v = g->pop_inline();
    if (!script_value_decode(&v, &c, (int *)&f10, &fc))
        goto bad;
    v = g->pop_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &fc))
        goto bad;
    {
        char *o = ((B4927f0 *)imp_table)->graphic_get_container(LOM_SLOT(vm));
        if (o == 0) {
            g->set_error_message(g_557a68);
            return;
        }
        if (c >= 0 && b >= 0 && a >= 0)
            *(int *)(o + (108)) = ((B474ee0_d2 *)&g_dialog_reg)->rgb_to_pixel16(c, b, a);
        else
            *(int *)(o + (108)) = -1;
    }
    return;
bad:
    g->throw_error(0xe);
}
