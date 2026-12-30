#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_getblockon(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        return;
    }
    int r = g_5a8088[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5931144 + lom_ix((local_player_record_index << 8) + x) * 4) - 5965324) / 4)];
    ScriptValue o;
    o.tag = 1;
    o.i = r;
    vm_push_valarg(vm, o);
}
