#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G1DQ4 {
    char p[0xc38];
    int f38, f3c;
};
#ifdef __LP64__
extern ScriptValue lom_autocalc_should_proc;
#endif
int __fastcall autocalc_should_run(G1DQ4 *self, unsigned unused, GameScript *vm, int a, int b)
{
#ifdef __LP64__
    if ((char)lom_autocalc_should_proc.tag == 0)
        return 0;
#else
    if (PF(self, char, 0xc38) == 0)
        return 0;
#endif
    VM_PUSH_LOCALVAL(vm, 1, a);
    VM_PUSH_LOCALVAL(vm, 1, b);
#ifdef __LP64__
    vm->exec_checked(lom_autocalc_should_proc.tag, LOM_SVV(lom_autocalc_should_proc), -1);
#else
    vm->exec_checked(PF(self, int, 0xc38), LOM_SVI32(PF(self, int, 0xc3c)), -1);
#endif
    ScriptValue v = vm->pop_inline();
    switch (v.tag & 0xff) {
    case 1:
        return v.i;
    case 2:
        return v.i >> 8;
    case 4:
        return (int)v.f;
    }
    vm->throw_error(0xe);
    return a;
}
