#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
void __cdecl op_longmovemerge(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int x1c, x20, x14, x18;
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
        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f, &fl)) {
            g->throw_error(0xe);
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
        if (!script_value_decode(&v, &x1c, (int *)&fl, (float *)&f)) {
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
        if (!script_value_decode(&v, &x20, (int *)&fl, (float *)&f)) {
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
        if (!script_value_decode(&v, &x14, (int *)&fl, (float *)&f)) {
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
        if (!script_value_decode(&v, &x18, (int *)&fl, (float *)&f)) {
            g->raise_error(0xe);
            return;
        }
    }
    W4c6Boat *a = (W4c6Boat *)g_state.lookup_army(x18, 0x2f);
    W4c6Boat *b = (W4c6Boat *)g_state.lookup_army(x14, 0x2f);
    if (a == 0 || b == 0) {
        g->set_error_message(msg_army_not_found);
        return;
    }
    unsigned m0 = a->f4207b0(x20);
    unsigned m1 = b->f4207b0(x1c);
    unsigned m = m1 & m0;
    unsigned fl = (LOM_SLOT(vm) < 0) - 1 & 0x80000;
    if (!w4c6_same_region3(m, a->location, b->location)) {
        int id = ((W4c6Mp2 *)w4c6f4c6fc0())->f4aba70(a->location, b->location, m0, m1);
        if (id < 0) {
            OutputDebugStringA(g_573efc);
            return;
        }
        a->f420b80(id, fl | 0x108040, x20, b->real_id, LOM_SLOT(vm), 0);
        b->f420b80(id, fl | 0x108040, x1c, a->real_id, LOM_SLOT(vm), 0);
        return;
    }
    if (x20 != 0)
        a->f420b80(b->location, fl | 0x8040, x20, b->real_id, LOM_SLOT(vm), 0);
    if (x1c != 0)
        b->f420b80(a->location, fl | 0x8040, x1c, a->real_id, LOM_SLOT(vm), 0);
}
