#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_animatearmy(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    int idx = ((B52d140 *)(g_slotbase + (g_curslot << 10)))->sel_get_current_army_id();
    if (idx != -1) {
        char *o = ((B482ac0 *)g_5aa12c)->f482ac0(idx, 0);
        ((W2bV30 *)o)->s12(3, 3);
    }
}
