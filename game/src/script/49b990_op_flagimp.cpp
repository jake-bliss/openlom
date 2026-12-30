#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
struct __attribute__((aligned(8))) W4a1Obj12 : W4a1Obj4 {
    int pad[2];
};
void __cdecl op_flagimp(GameScript *vm)
{
    unsigned tag;
    char *s;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int n = vm->sp + 1;
        vm->sp = n;
        tag = lom_cld(8, &(st[n - 1].tag));
        s = st[n - 1].s;
    } else {
        vm->throw_error(6);
        tag = 0;
    }
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (e == 0) {
        if ((char)tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        }
    } else {
        s = 0;
    }
    W4a1Obj12 o;
    o.f49dd20(g_55d6d0);
    if (s != 0) {
        int id = ((W4a1B5a7b50 *)&g_reg_5a7b50)->graphic_new_imp(s, &o.v);
        void *p = ((W4a1B5a7b50 *)&g_reg_5a7b50)->graphic_get_imp(id);
        if (p)
            ((W4a1B49ab90 *)p)->f49ab90(1);
        VM_PUSH_LOCALVAL(vm, 1, id);
    }
}
