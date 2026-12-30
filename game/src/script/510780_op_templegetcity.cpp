#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_templegetcity(GameScript *vm)
{
    int x, f;
    float g;
    ScriptValue v = ((OhVMd *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &x, &f, &g)) {
        vm->throw_error(0xe);
        vm->set_error_message(g_5567d8);
        return;
    }
    OhdTsp3 *t = (OhdTsp3 *)g_state.find(x, 1);
    if (t) {
        int a;
        if (t->f50f7b0(&a)) {
            int c = map_entity_table.f452a50(a);
            if (c != -1) {
                Entity *city = g_state.find(c, 3);
                if (city && t->get_link() == city->get_link()) {
                    VM_PUSH_LOCALVAL(vm, 1, c);
                    return;
                }
            }
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, -1);
}
