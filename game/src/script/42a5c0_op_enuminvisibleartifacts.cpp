#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_enuminvisibleartifacts(GameScript *vm)
{
    ScriptValue v = vm_pop_raise(vm);
    unsigned t = v.tag;
    if (vmc_41da00(vm) == 0) {
        if ((char)t != 6 || (t & 0x100)) {
            w4b1_raise(vm, 0x12);
            t = 0;
        }
    } else {
        t = 0;
    }
    if ((char)t == 6 && !(t & 0x100)) {
        ScriptValue w = w4b1_pop(vm);
        int idx;
        if (!vm_conv_int(w, &idx)) {
            w4b1_raise(vm, 0xe);
            return;
        }
        char *u;
        if (!fetch_unit(vm, (EngUnit **)&u))
            return;
        if (idx >= 0 && idx < LOM_UCOUNT(u)) {
            g_555d74 = LOM_UREALID(u);
            g_555d70 = idx;
            ((W4b1_428b40 *)(USLOT(u, idx)))->f428b40(vm, t, (long)LOM_SVV(v).v);
            return;
        }
        vm->set_error_message(g_555df8);
    }
}
