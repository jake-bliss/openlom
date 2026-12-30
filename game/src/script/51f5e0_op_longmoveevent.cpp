#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_longmoveevent(GameScript *vm)
{
    int n, id, a;
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &n, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        float g; int f;
        if (!script_value_decode(&v, &id, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = vm->pop_inline();
        float g; int f;
        if (!script_value_decode(&v, &a, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u))
        return;
    Entity *army = g_state.lookup_army(id, 0x2f);
    Entity *e = ((OhdTab *)&g_state.map.table)->f4f6000(id);
    if (u && (army || e)) {
        int loc, eid;
        if (army) { eid = lom_cld(8, &(army->id)); loc = lom_cld(8, &(army->location)); }
        else { loc = lom_cld(8, &(e->location)); eid = -1; }
        int fl = 0x40;
        if (n >= 0)
            fl = 0x20040;
        if (loc < 0 || loc >= g_state.map.loc_count) {
            vm->set_error_message(msg_invalid_destination);
            return;
        }
        ((OhdUnit *)u)->f420b80(loc, fl, a, eid, n, 0);
    } else {
        vm->set_error_message(g_573f18);
    }
}
