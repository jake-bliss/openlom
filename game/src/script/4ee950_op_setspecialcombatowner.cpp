#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setspecialcombatowner(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, b;
    float fc, f10;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&fc, &f10))
        goto err;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&f10, &fc))
        goto err;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &fc)) {
err:
        g->throw_error(0xe);
        return;
    }
    char *rec = ((vm_slot) >= 0 && (vm_slot) < 16) ? player_table + ((lom_ix((vm_slot) * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(msg_no_player);
        return;
    }
    ((B4ee920 *)rec)->f4ee920(LOM_SLOT(vm), b, a);
}
