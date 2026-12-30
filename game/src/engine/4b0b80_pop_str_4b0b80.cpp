#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
lom_uptr __stdcall g7_4b0b80(unsigned tag, int *pl, int p3)
{
    if (tag == 0)
        return 0;
#ifdef __LP64__
    if (tag == 0xffffffffu)
        lom_dbg_tn("bad", tag, (long)pl, p3, 0);
#endif
    G7Un *vm;
    if ((char)tag == 6 && (tag & 0x100) == 0) {
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, p3);
    }
    game_script_vm->f4d05e0(tag, LOM_SVP(pl));
    vm = game_script_vm;
    unsigned t;
    int *pq;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s = vm->stack;
        int n = vm->sp + 1;
        vm->sp = n;
        t = lom_cld(8, &(s[n - 1].tag));
        pq = LOM_SVS(int *, s[n - 1]);
    } else {
        vm->throw_error(6);
        t = 0;
    }
    t &= 0xff;
    if (t == 0)
        return 0;
#ifdef __LP64__
    return t == 8 ? (lom_uptr)pq : 0;
#else
    return (unsigned)pq & ((t != 8) - 1);
#endif
}
