#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_distractorder(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int a, fx, z, pay = 0;
    unsigned tag;
    float ff;
    do { if ((g)->sp < (g)->stack_limit) { ScriptValue *_s = (g)->stack; int _n = (g)->sp + 1; (g)->sp = _n; (tag) = lom_cld(8, &(_s[_n - 1].tag)); (pay) = lom_cld(8, &(_s[_n - 1].i)); } else { (g)->throw_error(6); (tag) = 0; } } while (0);
    if (!vmc_dec_int_tp(tag, pay, LOM_SLOT_ADDR(vm)))
        goto bad;
    {
        ScriptValue w;
        VM_POP_INTO(g, w);
        if (!script_value_decode(&w, &a, &fx, &ff)) {
            g->throw_error(0xe);
            return;
        }
    }
    do { if ((g)->sp < (g)->stack_limit) { ScriptValue *_s = (g)->stack; int _n = (g)->sp + 1; (g)->sp = _n; (tag) = lom_cld(8, &(_s[_n - 1].tag)); (pay) = lom_cld(8, &(_s[_n - 1].i)); } else { (g)->throw_error(6); (tag) = 0; } } while (0);
    if (!vmc_dec_int_tp(tag, pay, &z)) {
bad:
        g->raise_error(0xe);
        return;
    }
    if (((W4c2Ar2 *)g_579458)->f45a620(z, &a, LOM_SLOT_ADDR(vm))) {
        int r = ((W4c2Cs2 *)(g_5aa12c + ( 29616 )))->f4a51c0(a, LOM_SLOT(vm));
        ((W4c2Cs *)g_5aa12c)->f407550(z, r);
    }
}
