#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
struct OgBp {
};
void __cdecl canupgradebuilding_q(GameScript *vm)
{LOM_UNSHIFTED("src/vm/442ec0_op_canupgradebuilding.cpp: view parted flow: V:__Z20canupgradebuilding_qP10GameScript:c:57945@src/vm/442ec0_op_canupgradebuilding.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/vm/442ec0_op_canupgradebuilding.cpp: view parted flow: V:__Z20canupgradebuilding_qP10GameScript:d:57981@src/vm/442ec0_op_canupgradebuilding.cpp + 0x0 as T:T44ede0@src/eng/44ede0_city_check_building_cost.cpp");
    lom_iptr t = 0;
    int x;
    {
        ScriptValue a = ((OgVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &x, &f, &g)) { vm->throw_error(0xe); return; }
    }
    int ok;
    Entity *c = g_state.find(x, 2);
    Entity *d = g_state.find(x, 3);
    if (c != 0) {
        Entity *l = c->get_link();
        ok = c->bldg_tu_43e820_4(&t, OG_FLD(c, 176), OG_FLD(c, 184) + 1, l);
    } else if (d != 0) {
        Entity *l = d->get_link();
        ok = d->city_check_building_cost(&t, 0, (*(int *)((char *)(void *)((lom_iptr)(d) | 0) + (304))) + 1, l);
    } else {
        vm->set_error_message(g_556710);
        ok = 0;
    }
    vm_push_tp(vm, 1, ok ? -1 : 0);
}
