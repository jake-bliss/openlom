#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_longmoveattack(GameScript *vm)
{
    int a, b, c;
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &a, &f, &g)) { vm->raise_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
        float g; int f;
        if (!script_value_decode(&v, &b, (int *)&g, (float *)&f)) { vm->raise_error(0xe); return; }
    }
    {
        ScriptValue v = vm->pop();
        float g; int f;
        if (!script_value_decode(&v, &c, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    OhdArmy *army = (OhdArmy *)g_state.lookup_army(c, 0x2f);
    Entity *e0 = g_state.find(b, 0);
    Entity *e2 = g_state.find(b, 2);
    Entity *e3 = g_state.find(b, 3);
    Entity *e1 = g_state.find(b, 1);
    if (army && (e0 || e2 || e3 || e1)) {
        int loc, id;
        if (e0) { id = lom_cld(8, &(e0->id)); loc = lom_cld(8, &(e0->location)); }
        else if (e2) { loc = lom_cld(8, &(e2->location)); id = -1; }
        else if (e3) { loc = lom_cld(8, &(e3->location)); id = -1; }
        else { loc = lom_cld(8, &(e1->location)); id = -1; }
        if (loc < 0 || loc >= g_state.map.loc_count) {
            vm->set_error_message(msg_invalid_destination);
            return;
        }
        army->f420b80(loc, 0x10040, a, id, -1, 0);
    } else if (!army) {
        vm->set_error_message(g_573ed8);
    } else {
        vm->set_error_message(g_573ec0);
    }
}
