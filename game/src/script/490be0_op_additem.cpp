#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_additem(GameScript *vm)
{
    int c1, c2, c3, id;
    ScriptValue a = ((W2c1VM *)vm)->pop_raise_inline();
    if ((char)a.tag == 0)
        return;
    ScriptValue b = ((W2c1VM *)vm)->pop_raise_inline();
    if ((char)b.tag == 0)
        return;
    ScriptValue c = ((W2c1VM *)vm)->pop_raise_inline();
    if ((char)c.tag == 0)
        return;
    {
        ScriptValue s = ((W2c1VM *)vm)->pop_raise_inline();
        int f;
        float g;
        if (!script_value_decode(&s, &c1, &f, &g)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int f;
        float g;
        if (!script_value_decode(&s, &c2, &f, &g))
            goto bad;
    }
    {
        ScriptValue s = vm->pop();
        int f;
        float g;
        if (!script_value_decode(&s, &c3, &f, &g))
            goto bad;
    }
    {
        ScriptValue s = vm->pop();
        int f;
        float g;
        if (!script_value_decode(&s, &id, &f, &g))
            goto bad;
    }
    {
        char *o = (char *)g_dialog_reg.lookup(id);
        if (o == 0) {
            vm->set_error_message(g_55c384);
            return;
        }
        int r = ((W4c3B48D970 *)o)->dialog_add_item(c3, c2, c1, c.tag, LOM_SVQ(c), b.tag, LOM_SVQ(b), a.tag, LOM_SVQ(a));
        if (r < 0) {
            if (r == -1)
                vm->set_error_message(g_55c4fc);
            else if (r == -2)
                vm->set_error_message(g_55c4d8);
            else if (r == -3)
                vm->set_error_message(g_55c4b4);
            else if (r == -4)
                vm->set_error_message(g_55c494);
            else
                vm->set_error_message(g_55c484);
            r = -1;
        }
        ScriptValue pv;
        pv.tag = 1;
        pv.i = r;
        vm->push_value(pv);
    }
    return;
bad:
    vm->throw_error(0xe);
}
