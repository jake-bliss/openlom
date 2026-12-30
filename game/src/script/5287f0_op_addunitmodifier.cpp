#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
void __cdecl op_addunitmodifier(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    W4c6AMod m;
    W4c6RmUnit *u;
    int r;
    int idx;
    {
        int f;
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
        if (!script_value_decode(&v, &r, &f, &scr)) {
            g->raise_error(0xe);
            return;
        }
        m.d[2] = r;
    }
    {
        int f;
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
        if (!script_value_decode(&v, &r, &f, &scr)) {
            g->raise_error(0xe);
            return;
        }
        m.d[6] = r;
    }
    {
        int f;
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
        if (!script_value_decode(&v, &r, &f, &scr)) {
            g->raise_error(0xe);
            return;
        }
        m.d[5] = r;
    }
    {
        int f;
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
        if (!script_value_decode(&v, &r, &f, &scr)) {
            g->raise_error(0xe);
            return;
        }
        m.d[4] = r;
    }
    if (!g->pop_int(&r))
        return;
    m.d[3] = r;
    if (!g->pop_int(&r))
        return;
    m.d[1] = r;
    {
        int f;
        ScriptValue v;
        VM_POP_INTO(g, v);
        if (!script_value_decode(&v, &r, &f, &scr)) {
            g->raise_error(0xe);
            return;
        }
        m.d[0] = r;
    }
    if (fetch_unit2(g, (EngUnit **)&u, &idx)) {
        ((W4c6ASlot *)(u->slots + ((lom_ix(idx * 0x4c) - 0) / 76 * 120 + 0)))->unit_add_effect(&m);
        if (m.d[5] >= 0)
            u->f41dc40();
    }
}
