#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_addclosestarmyrequest(GameScript *vm)
{
    ScriptValue v1 = vm->pop_inline();
    if ((v1.tag & 0xff) == 0)
        return;
    ScriptValue v2 = vm->pop_inline();
    if ((v2.tag & 0xff) == 0)
        return;
    int b;
    EngUnit *u;
    {
        ScriptValue w = vm->pop_inline();
        if (!vmc_dec_int(&w, &b)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (fetch_unit(vm, &u) == 0)
        return;
    { extern unsigned long lom_sv_box(unsigned, unsigned long) __asm__("_lom_sv_box"); ScriptValue h2 = v2, h1 = v1; LOM_SVW(h2, lom_svpay::from_u64(lom_sv_box(h2.tag, LOM_SVV(h2).v))); LOM_SVW(h1, lom_svpay::from_u64(lom_sv_box(h1.tag, LOM_SVV(h1).v))); ((B437380 *)g_5ccedc)->ai_add_closest_army_request(u, b, h2, h1); }
}
