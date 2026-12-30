#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_unwieldartifact(GameScript *vm)
{
    ScriptValue v = w4b1_pop(vm);
    int a, idx;
    if (!vm_conv_int(v, &a))
        goto bad;
    v = w4b1_pop(vm);
    if (!vm_conv_int(v, &idx))
        goto bad;
    {
        char *u;
        if (!fetch_unit(vm, (EngUnit **)&u))
            return;
        if (idx >= 0 && idx < LOM_UCOUNT(u)) {
            char *r = ((B428840 *)(USLOT(u, idx)))->art_list_find_by_key(a);
            if (r == 0) {
                vm->set_error_message(g_555da0);
                return;
            }
            ((W4b1_4297b0 *)g_5aa12c)->f4297b0(u, idx, a, 0);
            return;
        }
        vm->set_error_message(g_555df8);
    }
    return;
bad:
    w4b1_raise(vm, 0xe);
}
