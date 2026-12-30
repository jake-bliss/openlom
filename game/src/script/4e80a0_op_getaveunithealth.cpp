#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
void __cdecl op_getaveunithealth(GameScript *vm)
{
    float jf;
    int ji, x18, x1c, acc1, t;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &x1c, &ji, &jf)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &x18, &ji, &jf)) {
        g->raise_error(0xe);
        return;
    }
    int hi = map_entity_high_index;
    int i = g_5ae998;
    int acc2 = 0;
    acc1 = 0;
    for (; i <= hi; i++) {
        char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
        if (o == 0 || W4C5F(o, 8) != 0 || W4C5F(o, 144) != x18 || (int)(signed char)o[( 2360 )] != x1c || (~W4C5F(o, 96) & 0x100) == 0)
            continue;
        W4c5S527 *s = (W4c5S527 *)(o + (384));
        if (acc2 == 0) {
            t = 0;
            s->unit_get_attr_total(0x2f, &t);
            int *r = s->f521e00();
            if (r != 0)
                acc2 = r[(95)] * t;
        }
        if (s->unit_is_polymorphed() != 0) {
            int n = s->unit_get_original_type();
            char *p;
            if (n >= 0 && n < g_5cd2f0 && g_5cd2f4 != 0)
                p = g_5cd2f4 + ((lom_ix(n * 1000) - 0) / 1000 * 1104 + 0);
            else
                p = 0;
            if (p != 0 && W4C5F(p, 380) == 1)
                s->unit_get_attr_total(0x2f, &acc2);
        }
        acc1 += W4C5F(o, 392);
    }
    if (acc1 == 0 || acc2 == 0) {
        VM_PUSH_LOCALVAL(g, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(g, 1, acc1 * 100 / acc2);
    }
}
