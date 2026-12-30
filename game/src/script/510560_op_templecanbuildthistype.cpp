#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
void __cdecl op_templecanbuildthistype(GameScript *vm)
{
    GameScript *g = vm;
    int x, a;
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
        if (!script_value_decode(&v, &a, &f, &fl)) {
            g->raise_error(0xe);
            g->set_error_message(g_5567d8);
            return;
        }
    }
    int id;
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &id, (int *)&fl, (float *)&f)) {
            g->throw_error(0xe);
            g->set_error_message(g_5567d8);
            return;
        }
    }
    Entity *sp = g_state.find(id, 1);
    if (sp != 0 && ((W4c6Sp *)sp)->f50f7b0(&x) != 0) {
        int k = ((W4c6Tab *)&map_entity_table)->f452a50(x);
        if (k != -1) {
            Entity *c = g_state.find(k, 3);
            if (c != 0) {
                int t = LOM_LINKINT(sp->get_link());
                int t2 = LOM_LINKIDX(c->get_link());
                if (t == t2) {
#ifdef __LP64__
                    Entity *e2;
                    for (e2 = (Entity *)((W4c6Tab *)&map_entity_table)->f4fbe60(0, 2); e2 != 0; e2 = (Entity *)((W4c6Tab *)&map_entity_table)->f4fbe60((lom_iptr)e2, 2)) {
                        if ((*(int *)((char *)(void *)((lom_iptr)(e2) | 0) + (256))) == ((int *)c)[(20)] && (unsigned)(*(int *)((char *)(void *)((lom_iptr)(e2) | 0) + (176))) == (unsigned)a) {
                            VM_PUSH_LOCALVAL(g, 1, 0);
                            return;
                        }
                    }
#else
                    for (lom_iptr t = (lom_iptr)((W4c6Tab *)&map_entity_table)->f4fbe60(0, 2); t != 0; t = (lom_iptr)((W4c6Tab *)&map_entity_table)->f4fbe60(t, 2)) {
                        if (((int *)t)[0x20] == ((int *)c)[10] && (unsigned)((int *)t)[0x16] == (unsigned)a) {
                            VM_PUSH_LOCALVAL(g, 1, 0);
                            return;
                        }
                    }
#endif
                    VM_PUSH_LOCALVAL(g, 1, -1);
                    return;
                }
            }
        }
    }
    VM_PUSH_LOCALVAL(g, 1, 0);
}
