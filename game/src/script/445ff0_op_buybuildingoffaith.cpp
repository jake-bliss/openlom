#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
void __cdecl op_buybuildingoffaith(GameScript *vm)
{
    int o1, o2, o3, o4, id;
    {
        ScriptValue a = ((OgVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&a, &o1, &f, &g)) { vm->raise_error(0xe); return; }
    }
    {
        ScriptValue a = vm->pop();
        float g; int f;
        if (!script_value_decode(&a, &o2, (int *)&g, (float *)&f)) goto bad;
    }
    {
        ScriptValue a = vm->pop();
        float g; int f;
        if (!script_value_decode(&a, &o3, (int *)&g, (float *)&f)) goto bad;
    }
    {
        ScriptValue a = vm->pop();
        float g; int f;
        if (!script_value_decode(&a, &o4, (int *)&g, (float *)&f)) goto bad;
    }
    {
        ScriptValue a = vm->pop();
        float g; int f;
        if (!script_value_decode(&a, &id, (int *)&g, (float *)&f)) goto bad;
    }
    if (id == -3)
        id = ( lom_cld ( 8 , & OG_FLD(g_5ae94c, 80 ) ));
    {
        Entity *d = g_state.find(id, 3);
        Entity *c = g_state.find(id, 2);
        if (d == 0 && c == 0) {
            if (id == -1) {
                vm->set_error_message(g_556824);
                return;
            }
            Entity *sp = g_state.find(id, 1);
            if (sp != 0) {
                int x;
                if (((OgSp *)sp)->f50f7b0(&x) != 0) {
                    int k = map_entity_table.f452a50(x);
                    if (k != -1) {
                        Entity *b = g_state.find(k, 3);
                        if (b != 0 && sp->get_link() == b->get_link()) {
                            ((OgGS *)&g_state)->f44f1c0(id, o4, o3, o2, o1);
                            return;
                        }
                    }
                }
            }
        }
    }
    ((OgGS *)&g_state)->f44f1c0(id, o4, o3, o2, o1);
    return;
bad:
    vm->throw_error(0xe);
}
