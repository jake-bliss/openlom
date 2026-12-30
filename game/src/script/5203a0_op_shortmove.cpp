#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_shortmove(GameScript *vm)
{
    int loc, a, c;
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &loc, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        float g; int f;
        if (!script_value_decode(&v, &a, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = vm->pop_inline();
        float g; int f;
        if (!script_value_decode(&v, &c, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    OhdArmy *army = (OhdArmy *)g_state.lookup_army(c, 0x2f);
    if (!army) {
        vm->set_error_message(g_573f7c);
        return;
    }
    if (loc < 0 || loc >= g_state.map.loc_count) {
        vm->set_error_message(msg_invalid_destination);
        return;
    }
    army->f420b80(loc, 0, a, -1, -1, 0);
}
