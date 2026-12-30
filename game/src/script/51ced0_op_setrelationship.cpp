#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setrelationship(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, c;
    float f10, f14;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&f14, &f10))
        goto err;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &f14))
        goto err;
    v = g->pop_inline();
    if (!script_value_decode(&v, &c, (int *)&f10, &f14)) {
err:
        g->throw_error(0xe);
        return;
    }
    char *rec = ((vm_slot) >= 0 && (vm_slot) < 16) ? player_table + ((lom_ix((vm_slot) * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(g_573e0c);
        return;
    }
    if (!((B51c940 *)rec)->f51c940(c, a))
        g->set_error_message(g_573df4);
}
