#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getquestdefinition(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    int id = -1, fx;
    ScriptValue v = vm_pop_raise(g);
    if (!script_value_decode(&v, &id, &fx, &scr)) {
        g->throw_error(0xe);
        VM_PUSH_LOCALVAL(g, 1, 0);
    } else if (!((W4b3_4c3b60 *)quest_definition_table)->f4c3b60(id)) {
        VM_PUSH_LOCALVAL(g, 1, 0);
    } else {
        char **q = ((W4b3_4c3b00 *)quest_definition_table)->ptr_array_at(id);
        if (q == 0) {
            VM_PUSH_LOCALVAL(g, 1, 0);
        } else {
            VM_PUSH_LOCALVAL(g, 8, LOM_SVP(*q));
        }
    }
}
