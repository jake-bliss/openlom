#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_getvirtualspellknowledge(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int k;
    if (!vmc_dec_int(&v, &k)) {
        vm->raise_error(0xe);
        return;
    }
#ifdef __LP64__
    if (k < 0xa8 && k >= 0) {
#else
    if (k <= 0xa8 && k >= 0) {
#endif
        ScriptValue r;
        r.tag = 1;
        r.i = g_586a4c[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5794380 + lom_ix(k) * 4) - 5827892) / 4)] ? -1 : 0;
        vm_push_valarg(vm, r);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
