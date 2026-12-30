#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#ifdef __LP64__
struct L492 { long f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#else
typedef B492de0 L492;
#endif
#include "../../include/lom/lp64.h"
void __cdecl op_getfontheight(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    char *o = (char *)((L492 *)imp_table)->f492de0(x);
    if (o == 0) {
        vm->set_error_message(g_5728d4);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, *(int *)(o + ( 12 )));
}
