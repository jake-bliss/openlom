#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct L492 { long f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#else
typedef B492de0 L492;
#endif
void __cdecl op_fontallocatedpage(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        return;
    }
    char *o = (char *)((L492 *)imp_table)->f492de0(x);
    if (o == 0) {
        vm->set_error_message(g_572718);
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    do { ScriptValue _v; _v.tag = (1); lom_sv_put(_v, ((*(int *)(o + (7188)) & 1) ? -1 : 0)); int _n = (vm)->sp; if (_n != 0) { _n--; (vm)->sp = _n; (vm)->stack[_n] = _v; } else { (vm)->throw_error(3); } } while (0);
}
#else
void __cdecl op_fontallocatedpage(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->raise_error(0xe);
        return;
    }
    char *o = (char *)((B492de0 *)imp_table)->f492de0(x);
    if (o == 0) {
        vm->set_error_message(g_572718);
        VM_PUSH_LOCALVAL(vm, 1, 0);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, (*(int *)(o + 0x1c10) & 1) ? -1 : 0);
}
#endif
