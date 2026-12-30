#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_movetoward(GameScript *vm)
{
    int n, loc;
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        float g; int f;
        if (!script_value_decode(&v, &loc, (int *)&g, (float *)&f)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &n, &f, &g)) {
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
    int d = g_state.map.direction(loc, ((OhdUnit2 *)u)->location);
    if (d < 0) return;
    int p = g_5ae970[d + loc * 8];
    p = ((OhdMapQ *)&g_state.map)->f4a6f60(p, ((OhdUnit2 *)u)->mv);
    if (!((OhdUnit2 *)u)->f420890(p)) return;
    ((OhdUnit2 *)u)->f420b80(p, 0, n, -1, -1, 0);
}
