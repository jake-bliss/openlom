#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_selectarmy(GameScript *vm)
{
    int y, xx;
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->throw_error(6);
        v.tag = 0;
        LOM_SVW(v, LOM_SVV(v));
    }
    switch (v.tag & 0xff) {
    case 1: y = v.i; break;
    case 2: y = v.i >> 8; break;
    case 4: y = (int)v.f; break;
    default: vm->raise_error(0xe); return;
    }
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->throw_error(6);
        v.tag = 0;
        LOM_SVW(v, LOM_SVV(v));
    }
    int fx;
    float ff;
    if (!script_value_decode(&v, &xx, &fx, &ff)) {
        vm->error_code = 0xe;
    } else {
        int loc = W4B4_MAP->f4a51c0(xx, y);
        int *a = W4B4_MAP->f4a8360(loc);
        int r = -1;
        if (a != 0) {
            r = lom_cld(8, &(a[(20)]));
            ((B52b640 *)(g_slotbase + local_player_record_index * 0x400))->f52b640(r);
        }
        int n = vm->sp;
        if (n != 0) {
            n--;
            vm->sp = n;
            lom_cst(8, &(vm->stack[n].tag),  (1));
            lom_cst(8, &(vm->stack[n].i),  (r));
            return;
        }
        vm->error_code = 3;
    }
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
