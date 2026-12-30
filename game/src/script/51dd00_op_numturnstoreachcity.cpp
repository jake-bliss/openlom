#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
void __cdecl op_numturnstoreachcity(GameScript *vm)
{
    GameScript *g = vm;
    int cid;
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
        if (!script_value_decode(&v, &cid, &f, &fl)) {
            g->raise_error(0xe);
            return;
        }
    }
    int aid;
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
        if (!script_value_decode(&v, &aid, &f, &fl)) {
            g->raise_error(0xe);
            return;
        }
    }
    Entity *a = g_state.lookup_army(aid, 0x2f);
    if (a == 0) {
        g->set_error_message(msg_army_not_found);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    Entity *c = g_state.find(cid, 3);
    if (c == 0) {
        g->set_error_message(g_573e84);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    int r = w4c6_same_region(PF(a, unsigned, 168), a->location, c->location);
    int res = r ? ((W4c6Army *)a)->f51bd60(c->location, 0, 0) : -1;
    ScriptValue pv;
    pv.tag = 1;
    pv.i = res;
    int n = g->sp;
    if (n != 0) {
        n--;
        g->sp = n;
        g->stack[n] = pv;
    } else {
        g->raise_error(3);
    }
}
