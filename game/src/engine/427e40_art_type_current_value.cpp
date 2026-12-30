#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
int G1CRec80::art_type_current_value()
{
    g_vm_5a7b78->exec_checked(vals[6].tag,
#ifdef __LP64__
        lom_svpay::from_u64((unsigned long)vals[6].v),
#else
        LOM_SVI32(vals[6].v),
#endif
        1);
    GameScript *vm = g_vm_5a7b78;
    ScriptValue v = vm->pop_inline();
    int r;
    if (vm_conv_int(v, &r))
        return r;
    vm->throw_error(0xe);
    return 1;
}
