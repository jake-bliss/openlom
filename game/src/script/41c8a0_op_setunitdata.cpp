#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
void __cdecl op_setunitdata(GameScript *vm)
{
    ScriptValue val = vm->pop_inline();
    if ((val.tag & 0xff) == 0)
        return;
    ScriptValue w = vm->pop_inline();
    int what;
    if (!vmc_dec_int(&w, &what)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    int idx;
    if (!fetch_unit2(vm, &u, &idx))
        return;
    if ((char *)u == combat_attacker_army || (char *)u == combat_defender_army || (char *)u == g_5ab344 || (char *)u == g_5ab920) {
        vm->set_error_message(g_5559c8);
        return;
    }
    vm_push_valarg(vm, val);
    f41de50((Entity *)u, idx, what, vm);
}
