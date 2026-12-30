#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getqueststatus(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int fx;
    float ff;
    ScriptValue v = vm_pop_raise(g);
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &ff)) {
        g->throw_error(0xe);
    } else {
        if (!((W4b3_4c3b60 *)quest_definition_table)->f4c3b60(LOM_SLOT(vm))) {
            VM_PUSH_LOCALVAL(g, 1, -1);
            return;
        }
        int i = ((W4b3_4c3ea0 *)&quest_log)->quest_list_find(LOM_SLOT(vm));
        char *q = ((W4b3_4c3ed0 *)&quest_log)->quest_list_at(i);
        if (q != 0) {
            VM_PUSH_LOCALVAL(g, 1, ((W4b3_4c3be0 *)q)->quest_state_get_status());
            return;
        }
    }
    VM_PUSH_LOCALVAL(g, 1, -1);
}
