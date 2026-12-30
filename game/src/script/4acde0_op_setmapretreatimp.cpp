#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_setmapretreatimp(GameScript *vm)
{
    ScriptValue v;
    for (int i = 8; i >= 0; i--) {
        v = vm->pop_inline();
        if (!vmc_dec_int(&v, &g_55cb30[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622576 + lom_ix(i) * 4) - 5625428) / 4)]))
            vm->throw_error(0xe);
    }
}
