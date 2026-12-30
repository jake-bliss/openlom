#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_addquestdefinition(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    lom_iptr s;
    if (e != 0) {
        s = 0;
    } else if ((char)v.tag != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = LOM_P2I(v.s);
    }
    if (s == 0)
        VM_PUSH_LOCALVAL(vm, 1, -1);
    int r = ((B4c3b20 *)quest_definition_table)->f4c3b20(s);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
