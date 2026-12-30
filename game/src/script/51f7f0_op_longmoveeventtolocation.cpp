#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_longmoveeventtolocation(GameScript *vm)
{
    int n, loc, a;
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &n, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        float g; int f;
        if (!script_value_decode(&v, &loc, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = vm->pop_inline();
        float g; int f;
        if (!script_value_decode(&v, &a, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u))
        return;
    int fl = 0x40;
    if (n >= 0)
        fl = 0x20040;
    if (loc < 0 || loc >= g_state.map.loc_count) {
        vm->set_error_message(msg_invalid_destination);
        return;
    }
    ((OhdUnit *)u)->f420b80(loc, fl, a, -1, n, 0);
}
