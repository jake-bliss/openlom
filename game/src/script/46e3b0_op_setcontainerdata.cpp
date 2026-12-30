#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setcontainerdata(GameScript *vm)
{
    int sel = 0;
    int id, c1, c2, cid;
    float f18, f14;
    GameScript *g = vm;
    ScriptValue keep = g->pop_inline();
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &id, (int *)&f14, &f18))
        goto bad;
    if (f46da40(id) != 0) {
        v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &sel, (int *)&f18, &f14))
            goto bad;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &cid, (int *)&f18, &f14))
        goto bad;
    {
        char *o = ((B4927f0 *)imp_table)->graphic_get_container(cid);
        if (o == 0) {
            g->set_error_message(g_5579b4);
            return;
        }
        if (g->sp == 0) {
            g->throw_error(3);
        } else {
            ScriptValue *s = g->stack;
            int n = g->sp - 1;
            g->sp = n;
            s[n] = keep;
        }
        ((W4c3B46DA60 *)o)->f46da60(id, sel, g);
    }
    return;
bad:
    g->throw_error(0xe);
}
