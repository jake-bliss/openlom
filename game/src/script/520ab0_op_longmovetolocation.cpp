#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_longmovetolocation(GameScript *vm)
{
    int loc, a;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int_tp(v.tag, v.i, &loc)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        float g; int f;
        if (!script_value_decode(&v, &a, (int *)&g, (float *)&f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u)) return;
    if (loc < 0 || loc >= g_state.map.loc_count) {
        vm->set_error_message(msg_invalid_location);
        return;
    }
    ((OhdUnit2 *)u)->f420b80(loc, 0x40, a, -1, -1, 0);
}
