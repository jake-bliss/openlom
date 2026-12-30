#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
void __cdecl op_numturnstoreachsprite(GameScript *vm)
{
    GameScript *g = vm;
    int sid;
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
        if (!script_value_decode(&v, &sid, &f, &fl)) {
            g->throw_error(0xe);
            return;
        }
    }
    EngUnit *u;
    if (!fetch_unit(g, &u))
        return;
    Entity *c = ((W4c6Reg *)&map_entity_table)->f4f6000(sid);
    if (c == 0) {
        g->set_error_message(g_573e94);
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    unsigned fl = PF(u, unsigned, 168);
    int r = w4c6_same_region2(fl, ((Entity *)u)->location, c->location);
    int res = r ? ((W4c6Army *)u)->f51bd60(c->location, 0, 0) : -1;
    VM_PUSH_LOCALVAL(g, 1, res);
}
