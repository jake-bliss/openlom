#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setitem(GameScript *vm)
{
    int c1, c2, c3, c4, id;
    ScriptValue a, b, c;
    VM_POP_INTO(vm, a);
    VM_POP_INTO(vm, b);
    VM_POP_INTO(vm, c);
    {
        ScriptValue s = vm->pop();
        int f;
        float g;
        if (!script_value_decode(&s, &c1, &f, &g))
            goto bad;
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
        if (!script_value_decode(&s, &c4, &f, &g))
            goto bad;
    }
    {
        ScriptValue s = vm->pop();
        int f;
        float g;
        if (!script_value_decode(&s, &id, &f, &g)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        char *o = (char *)g_dialog_reg.lookup(id);
        if (o == 0) {
            vm->set_error_message(g_55c384);
            return;
        }
        if (((W4c3B48D8B0 *)o)->dialog_set_item(c4, c3, c2, c1, c.tag, LOM_SVQ(c), b.tag, LOM_SVQ(b), a.tag, LOM_SVQ(a)) == 0)
            vm->set_error_message(g_55c51c);
    }
    return;
bad:
    vm->throw_error(0xe);
}
