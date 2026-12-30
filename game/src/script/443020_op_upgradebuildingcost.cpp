#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
struct OgBp {
};
void __cdecl op_upgradebuildingcost(GameScript *vm)
{LOM_UNSHIFTED("src/vm/443020_op_upgradebuildingcost.cpp: view parted flow: V:__Z22op_upgradebuildingcostP10GameScript:c:57937@src/vm/443020_op_upgradebuildingcost.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/vm/443020_op_upgradebuildingcost.cpp: view parted flow: V:__Z22op_upgradebuildingcostP10GameScript:d:57974@src/vm/443020_op_upgradebuildingcost.cpp + 0x0 as T:T44ede0@src/eng/44ede0_city_check_building_cost.cpp");
    int *t = 0;
    int id;
    {
        ScriptValue a = ((OgVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &id, &f, &g)) { vm->raise_error(0xe); return; }
    }
    Entity *c = g_state.find(id, 2);
    Entity *d = g_state.find(id, 3);
    if (c != 0) {
        Entity *l = c->get_link();
        c->bldg_tu_43e820_4((lom_iptr *)&t, OG_FLD(c, 176), OG_FLD(c, 184) + 1, l);
    } else if (d != 0) {
        Entity *l = d->get_link();
        d->city_check_building_cost((lom_iptr *)&t, 0, (*(int *)((char *)(void *)((lom_iptr)(d) | 0) + (304))) + 1, l);
    } else {
        vm->set_error_message(g_556710);
    }
    if (t == 0) {
        for (int i = 0; i < 5; i++)
            VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 2, t[4]);
    VM_PUSH_LOCALVAL(vm, 1, 0);
    {
        ScriptValue o;
        o.tag = 2;
        o.i = t[5];
        VM_PUSH_STRUCT(vm, o);
    }
    {
        ScriptValue o;
        o.tag = 2;
        o.i = t[6];
        VM_PUSH_STRUCT(vm, o);
    }
    {
        ScriptValue o;
        o.tag = 2;
        o.i = t[3];
        VM_PUSH_STRUCT(vm, o);
    }
}
