#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getchampionbrainavailable(GameScript *vm)
{
    ScriptValue v = ((W2c2VM *)vm)->pop_raise_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto report;
    }
    {
        lom_iptr o = LOM_P2I(((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id));
        if (o == 0) {
            vm->set_error_message(g_5557ac);
            VM_PUSH_LOCALVAL(vm, 1, 0);
            return;
        }
        {
            unsigned f = *(unsigned *)(o + 0x10);
            ScriptValue r; r.tag = 1; r.i = (f & 1) ? -1 : 0; vm_push_valarg(vm, r);
            return;
        }
    }
report:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
