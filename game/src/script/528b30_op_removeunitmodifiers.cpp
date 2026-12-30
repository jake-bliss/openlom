#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
void __cdecl op_removeunitmodifiers(GameScript *vm)
{
    GameScript *g = vm;
    int a1, a2, a3, a4, e;
    W4c6RmUnit *u;
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &a1, &f, &fl)) {
            g->raise_error(0xe);
            return;
        }
    }
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &a2, (int *)&fl, (float *)&f)) {
            goto bad;
        }
    }
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &a3, (int *)&fl, (float *)&f)) {
            goto bad;
        }
    }
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &a4, (int *)&fl, (float *)&f)) {
            goto bad;
        }
    }
    u = (W4c6RmUnit *)g_state.lookup_army(a4, 0x2f);
    if (u != 0 && a3 >= 0 && a3 < u->cnt) {
        ((W4c6RmSlot *)(u->slots + ((lom_ix(a3 * 0x4c) - 0) / 76 * 120 + 0)))->unit_remove_effects(a1, a2);
        u->f41dc40();
        return;
    }
    e = g->error_code;
    g->error_code = 0;
    g->error_aux = 0;
    if (e != 0)
        g->set_error_message(g_5742d0);
    return;
bad:
    g->throw_error(0xe);
}
