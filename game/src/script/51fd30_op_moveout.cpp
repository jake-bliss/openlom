#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
#include "../../include/lom/types/army_unit.h"
void __cdecl op_moveout(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int n;
    if (!vmc_dec_int_tp(v.tag, v.i, &n)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u)) return;
    int fc = ((OhdUnit2 *)u)->face;
    int lc = ((OhdUnit2 *)u)->location;
    int r = ((ArmyUnit *)u)->army_nearest_free_loc(g_state.map.neighbours[((fc - 4) & 7) + lc * 8]);
    ((OhdUnit2 *)u)->f420b80(r, 0, n, -1, -1, 0);
}
