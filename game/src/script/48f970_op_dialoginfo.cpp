#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_dialoginfo(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int c1, c2, id;
    GameScript *g = vm;
    ScriptValue a;
    a = g->pop();
    if ((char)a.tag == 0)
        return;
    ScriptValue b = ((W2c1VM *)g)->pop_raise_inline();
    if ((char)b.tag == 0)
        return;
    ScriptValue c;
    c = g->pop();
    if ((char)c.tag == 0)
        return;
    ScriptValue d = ((W2c1VM *)g)->pop_raise_inline();
    if ((char)d.tag == 0)
        return;
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, LOM_SLOT_ADDR(vm), (int *)&f2, &f1))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c1, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &c2, (int *)&f1, &f2))
            goto bad;
    }
    {
        ScriptValue s = g->pop();
        float f1, f2;
        if (!script_value_decode(&s, &id, (int *)&f1, &f2))
            goto bad;
    }
    {
        if (((W4c3B505750 *)&g_dialog_reg)->f505750(id) != 0)
            g_dialog_dirty = 1;
        char *o = (char *)g_dialog_reg.lookup(id);
        if (o == 0) {
            g->set_error_message(g_55c384);
            return;
        }
        if (((W4c3B48D760 *)o)->dialog_set_info(c2, c1, LOM_SLOT(vm), d.tag, LOM_SVQ(d), c.tag, LOM_SVQ(c), b.tag, LOM_SVQ(b), a.tag, LOM_SVQ(a)) == 0) {
            g->set_error_message(g_55c3a8);
            return;
        }
        char *q = (char *)PF(o, lom_iptr, 208);
        if (q == 0)
            return;
        int *p = ((W4c3B48D810 *)q)->dialog_item_at(PF(o, int, 216));
        if (p == 0)
            return;
        c1 = lom_cld(8, &(p[0]));
        LOM_SLOT_SET(GameScript *, vm, p[( 2 )]);
        ((W4c3B48EA90 *)o)->dialog_set_x((((lom_win *)(PF(o, lom_iptr, 208)))->f3c) + c1);
        ((W4c3B48EB00 *)o)->dialog_set_y((((lom_win *)(PF(o, lom_iptr, 208)))->f40) + (vm_slot));
    }
    return;
bad:
    g->throw_error(0xe);
}
