#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct LomImpAngle { virtual float get(); virtual void set(float a); };
#endif
void __cdecl op_playimp(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int id; int  b; int  a; int  ms;
        float f1; float  f2;
        ScriptValue v1; ScriptValue  v2;
    } f;
    GameScript *g = vm;
    {
        f.v1 = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v1, &f.ms, (int *)&f.f2, &f.f1)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        f.v1 = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v1, LOM_SLOT_ADDR(vm), (int *)&f.f1, &f.f2)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v1 = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v1, &f.b, (int *)&f.f1, &f.f2)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v1 = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v1, &f.a, (int *)&f.f1, &f.f2)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        f.v2 = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&f.v2, &f.id, (int *)&f.f1, &f.f2)) {
            g->raise_error(0xe);
            return;
        }
    }
    lom_iptr *p = (lom_iptr *)((B492850 *)imp_table)->graphic_get_imp(f.id);
    if (p == 0) {
        g->set_error_message(g_55c828);
        return;
    }
    W4c3Imp *o;
    o = new W4c3Imp(*p, 0);
    if (o == 0) {
        g->set_error_message(g_55c804);
        return;
    }
#ifdef __LP64__
    ((LomImpAngle *)((char *)o + sizeof(void *)))->set(0.0f);
#else
    ((W4c3ImpSub *)((char *)o + 4))->s1(0);
#endif
    for (int i = 0; i < LOM_SLOT(vm); i++) {
        o->f4f34c0();
        o->v6(f.a, f.b);
        ((W4c3B4753D0 *)&g_dialog_reg)->display_present_back_buffer();
        Sleep(f.ms);
    }
    o->v0(1);
}
