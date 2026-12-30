#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getchampionbrainname(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    {
        lom_iptr o = LOM_P2I(((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id));
        if (o == 0) {
            vm->set_error_message(g_5557b8);
            VM_PUSH_LOCALVAL(vm, 1, 0);
        } else {
            ScriptValue r;
            r.tag = *(unsigned *)(o + LOM_SZ(0x14, 0x18));
            r.i = *(int *)(o + LOM_SZ(0x18, 0x20));
            vm_push_valarg(vm, r);
        }
    }
}
