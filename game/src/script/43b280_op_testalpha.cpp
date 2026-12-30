#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
extern W4c1Dev *win_primary_surface;
void __cdecl op_testalpha(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int fx, a, b, c, d, e;
    float ff;
    GameScript *g = vm;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &c, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &b, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &a, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &e, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    int *doodad = (int *)((B492760 *)imp_table)->graphic_get_doodad(e);
    int i = 0;
    if (doodad == 0) {
        i = g->error_code;
        g->error_code = 0;
        g->error_aux = 0;
        if (i != 0) {
            g->set_error_message(g_55615c);
            return;
        }
    } else {
        int *alpha = (int *)((B492760 *)imp_table)->graphic_get_doodad(d);
        if (alpha == 0) {
            i = g->error_code;
            g->error_code = 0;
            g->error_aux = 0;
            if (i != 0) {
                g->set_error_message(g_556150);
                return;
            }
        } else {
            char *s = ((W4c1C4754c0 *)&g_584ae8)->display_lock_back_buffer();
            if (s != 0) {
                unsigned long t0 = GetTickCount();
                if (0 < LOM_SLOT(vm)) {
                    do {
                        ((W4c1C43abd0 *)s)->f43abd0(doodad, alpha, a, b, c, 0);
                        i++;
                    } while (i < LOM_SLOT(vm));
                }
                unsigned long t1 = GetTickCount();
                g->push(1, LOM_SVN((int)(t1 - t0)));
                ((W4c1C4755a0 *)&g_584ae8)->display_unlock_back_buffer(s);
                W4c1Dev *dev = win_primary_surface;
                dev->vt->f1c(dev, 0, 0, w4c1_g585170, 0, 0);
                return;
            }
            g->push(1, LOM_SVN(-1));
        }
    }
    return;
}
