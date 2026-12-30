#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
#include "../../include/lom/game/script/ops_w4c1_b.h"
#include "../../include/lom/lp64.h"
void __cdecl op_unitsnapshot(GameScript *vm)
{
    int b, c, d, e, id;
    W2c1VM *g = (W2c1VM *)vm;
    {
        ScriptValue v = g->pop_raise_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &id, &fx, &ff)) {
            g->error_code = 0xe;
            g->report();
            g->error_code = 0;
            g->error_aux = 0;
                return;
        }
    }
    {
        ScriptValue v = g->pop_raise_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &b, &fx, &ff)) {
            g->raise_error(0xe);
                return;
        }
    }
    {
        ScriptValue v = g->pop_raise_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &c, &fx, &ff)) {
            g->raise_error(0xe);
                return;
        }
    }
    {
        ScriptValue v = g->pop_raise_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &d, &fx, &ff)) {
            g->raise_error(0xe);
                return;
        }
    }
    {
        ScriptValue v = g->pop_raise_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &e, &fx, &ff)) {
            g->raise_error(0xe);
                return;
        }
    }
    char *u = (id >= 0 && id < g_5cd2f0 && g_5cd2f4 != 0) ? g_5cd2f4 + ((lom_ix(id * 0x3e8) - 0) / 1000 * 1104 + 0) : 0;
    if (u == 0) {
        g->set_error_message(g_555d14);
        return;
    }
    lom_iptr r = ((B492760 *)imp_table)->graphic_get_doodad(e);
    if (r == 0) {
        g->set_error_message(g_555cf8);
        return;
    }
    ((W4c1C4219e0 *)u)->f4219e0((void *)r, id, d, c, b);
}
