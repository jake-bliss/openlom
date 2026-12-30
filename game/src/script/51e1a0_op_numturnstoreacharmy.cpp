#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
void __cdecl op_numturnstoreacharmy(GameScript *vm)
{
    GameScript *g = vm;
    int a1;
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
            g->throw_error(0xe);
            return;
        }
    }
    int a2;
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
            g->raise_error(0xe);
            return;
        }
    }
    Entity *a = g_state.lookup_army(a2, 0x2f);
    if (a == 0) {
        g->set_error_message(msg_army_not_found);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    Entity *b = g_state.lookup_army(a1, 0x2f);
    if (b == 0) {
        g->set_error_message(g_573ea8);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    int r = w4c6_same_region3(PF(a, unsigned, 168), a->location, b->location);
    int res = r ? ((W4c6Army *)a)->f51bd60(b->location, 0, 0) : -1;
    VM_PUSH_LOCALVAL(g, 1, res);
}
