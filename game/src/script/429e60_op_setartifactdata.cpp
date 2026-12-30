#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setartifactdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int idx;
        EngUnit *u;
        int a;
        float fb; float  fa;
        ScriptValue v;
        ScriptValue first;
    } f;
    GameScript *g = vm;
    f.first = g->pop_inline();
    if ((f.first.tag & 0xff) == 0)
        return;
    f.v = g->pop_inline();
    if (script_value_decode(&f.v, &f.a, (int *)&f.fa, &f.fb)) {
        f.v = ((W2c1VM *)g)->pop_raise_inline();
        if (script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.fb, &f.fa)) {
            int id = LOM_SLOT(vm);
            if (!fetch_unit2(g, &f.u, &f.idx))
                return;
            char *art = ((B428840 *)((char *)f.u + ((lom_ix(f.idx * 0x4c) - 0) / 76 * 120 + 0) + (384)))->art_list_find_by_key(id);
            if (art != 0) {
                if (g->sp == 0) {
                    g->throw_error(3);
                } else {
                    int n = g->sp - 1;
                    g->sp = n;
                    ScriptValue *s = g->stack;
                    lom_cst(8, &(s[n].tag),  (f.first.tag));
                    LOM_SVW(s[n], LOM_SVV(f.first));
                }
                ((B428f40 *)art)->f428f40(g, f.a);
                return;
            }
            g->set_error_message(g_555de4);
            return;
        }
    }
    g->throw_error(0xe);
}
