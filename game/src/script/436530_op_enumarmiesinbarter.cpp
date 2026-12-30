#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
struct B435ac0 { void barter_enum_armies(GameScript *vm, int n, unsigned tag, lom_svpay p) __asm__("__ZN9G2aBarter18barter_enum_armiesEP5G2aVmij9lom_svpay"); };
void __cdecl op_enumarmiesinbarter(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    if ((char)a.tag != 0) {
        ScriptValue b = vm->pop_inline();
        int n;
        if (!vmc_dec_int_tp(b.tag, b.i, &n)) {
            vm->throw_error(0xe);
            return;
        }
        ((B435ac0 *)g_584cd4)->barter_enum_armies(vm, n, a.tag, LOM_SVV(a));
    }
}
