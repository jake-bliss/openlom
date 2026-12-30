#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_currentunitsexpense(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int idx, r0, r2, r3;
    int f1;
    float f2;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f1, &f2)) {
        g->throw_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &idx, &f1, &f2)) {
        g->raise_error(0xe);
        return;
    }
    char *rec = (idx >= 0 && idx < 16) ? player_table + ((lom_ix(idx * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (rec == 0)
        return;
    r3 = ((B4be000 *)rec)->f4be000(3, LOM_SLOT(vm));
    r0 = ((B4be000 *)rec)->f4be000(0, LOM_SLOT(vm));
    r2 = ((B4be000 *)rec)->f4be000(2, LOM_SLOT(vm));
    VM_PUSH_LOCALVAL(g, 1, r3);
    VM_PUSH_LOCALVAL(g, 1, r0);
    VM_PUSH_LOCALVAL(g, 1, r2);
}
