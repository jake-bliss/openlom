#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_check_level_explored(GameScript *vm)
{
    int x;
    LOM_SLOT_DECL(vm)
    {
        ScriptValue v = vm->pop_inline();
        switch (v.tag & 0xff) {
        case 1: x = v.i; break;
        case 2: x = v.i >> 8; break;
        case 4: x = (int)v.f; break;
        default:
            vm->throw_error(0xe);
            x = LOM_SLOT(vm);
        }
    }
    int found = 0;
    for (int i = 0; i < 10; i++) {
        if (g_5cd1ac[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6082988 + lom_ix(i) * 2) - 6142884) / 2)] == (short)x) {
            found = 1;
            break;
        }
    }
    ScriptValue o;
    o.tag = 1;
    o.i = found ? -1 : 0;
    vm_push_valarg(vm, o);
}
