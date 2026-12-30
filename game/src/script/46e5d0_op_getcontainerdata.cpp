#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getcontainerdata(GameScript *vm)
{
    int sel = 0;
    int id, cid;
    float f10, fc;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &id, (int *)&fc, &f10))
        goto bad;
    if (f46da40(id) != 0) {
        v = ((W2c1VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &sel, (int *)&f10, &fc))
            goto bad;
    }
    v = g->pop_inline();
    if (!script_value_decode(&v, &cid, (int *)&f10, &fc))
        goto bad;
    {
        char *o = ((B4927f0 *)imp_table)->graphic_get_container(cid);
        if (o != 0) {
            ((W4c3B46E080 *)o)->f46e080(id, sel, g);
            return;
        }
        g->set_error_message(g_5579d4);
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (0)); } else { (g)->throw_error(3); } } while (0);
    }
    return;
bad:
    g->throw_error(0xe);
}
