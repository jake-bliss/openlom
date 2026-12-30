#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getavecombatunitdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float jf, jf2;
    int ji, x1c, x20, cnt = 0, sum = 0, r18, r14;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &x1c, &ji, &jf)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &x20, &ji, &jf2)) {
        g->raise_error(0xe);
        return;
    }
    v = g->pop();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &ji, &jf)) {
        g->throw_error(0xe);
        return;
    }
    int hi = map_entity_high_index;
    int i = g_5ae998;
    for (; i <= hi; i++) {
        char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
        if (o != 0 && W4C5F(o, 8) == 0 && W4C5F(o, 144) == x20 && (int)(signed char)o[( 2360 )] == x1c) {
            W4c5S527b *s = (W4c5S527b *)(o + (384));
            int val;
            if (s->unit_get_attr_total(LOM_SLOT(vm), &r18) == 0) {
                if (s->f527fa0(LOM_SLOT(vm), &r14) == 0)
                    continue;
                val = r14 >> 8;
            } else {
                val = r18;
            }
            sum += val;
            cnt++;
        }
    }
    if (cnt != 0) {
        VM_PUSH_LOCALVAL(g, 1, sum / cnt);
    } else {
        VM_PUSH_LOCALVAL(g, 1, 0);
    }
}
