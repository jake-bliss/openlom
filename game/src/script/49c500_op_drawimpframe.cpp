#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_drawimpframe(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int a3; int  a4; int  a5; int  a1; int  a2;
        float f2; float  f1;
        ScriptValue v; ScriptValue  v6;
    } f;
    GameScript *g = vm;
    {
        f.v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v, &f.a1, (int *)&f.f1, &f.f2)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v, &f.a2, (int *)&f.f2, &f.f1)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v, &f.a3, (int *)&f.f2, &f.f1)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v, &f.a4, (int *)&f.f2, &f.f1)) {
            g->raise_error(0xe);
            return;
        }
    }
    f.v = g->pop();
    if (script_value_decode(&f.v, &f.a5, (int *)&f.f2, &f.f1)) {
        f.v6 = g->pop();
        if (script_value_decode(&f.v6, LOM_SLOT_ADDR(vm), (int *)&f.f1, &f.f2)) {
            lom_iptr *p = (lom_iptr *)((B492850 *)imp_table)->graphic_get_imp(LOM_SLOT(vm));
            if (p == 0) {
                g->set_error_message(g_55c8a0);
                return;
            }
            W4c3Imp *o = new W4c3Imp(*p, 0);
            o->f4f31f0(*p, f.a5, f.a4, f.a3);
            o->v6(f.a2, f.a1);
            ((W4c3B4753D0 *)&g_dialog_reg)->display_present_back_buffer();
            return;
        }
    }
    g->throw_error(0xe);
}
