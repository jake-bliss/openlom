#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
#ifdef __LP64__
struct L492 { long f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#else
typedef B492de0 L492;
#endif
#include "../../include/lom/lp64.h"
void __cdecl op_setpathballfont(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->throw_error(0xe);
        return;
    }
    *(long *)&g_5a9dec = ((L492 *)imp_table)->f492de0(id);
}
