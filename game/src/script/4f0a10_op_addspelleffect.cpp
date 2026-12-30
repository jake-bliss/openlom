extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
void __cdecl op_addspelleffect(GameScript *vm)
{
    OhcFx s = *(OhcFx *)spell_cast_data;
    int x, y;
    {
        ScriptValue a = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &s.w[(24)], (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue a = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &s.w[0], &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue a = vm->pop_inline();
        int f; float g;
        if (!script_value_decode(&a, &y, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue a = vm->pop_inline();
        int f; float g;
        if (!script_value_decode(&a, &x, &f, &g)) { vm->throw_error(0xe); return; }
    }
    s.w[(2)] = g_state.map.loc_index(x, y);
    ((OhcGS2 *)&g_state)->f4f0780(&s);
}
