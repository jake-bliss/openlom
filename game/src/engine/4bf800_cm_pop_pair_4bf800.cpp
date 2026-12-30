#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
struct CmPr {
    int a;
    lom_iptr b;
};
int G8Cm::f4bf800(int *out, int k)
{
    G8Vm *vm = *(G8Vm **)&game_script_vm;
    G8Pr e;
    e.a = 1;
    e.b = k;
    if (vm->cnt != 0) {
        int n = vm->cnt - 1;
        vm->cnt = n;
        G8Pr *b = (G8Pr *)vm->st;
        b[n] = e;
    } else {
        *(int *)((char *)vm + (248)) = 3;
        vm->f4d4550();
        *(int *)((char *)vm + (248)) = 0;
        *(int *)((char *)vm + (288)) = 0;
    }
    (*(G8Vm **)&game_script_vm)->f4d05e0(a0, LOM_SVSTORED(a4));
    vm = *(G8Vm **)&game_script_vm;
    G8Pr r;
    if (vm->cnt < vm->f58) {
        int c = vm->cnt + 1;
        vm->cnt = c;
        G8Pr *b = (G8Pr *)vm->st;
        r = b[c - 1];
    } else {
        *(int *)((char *)vm + (248)) = 6;
        vm->f4d4550();
        *(int *)((char *)vm + (248)) = 0;
        *(int *)((char *)vm + (288)) = 0;
        r.a = 0;
    }
    CmPr *o = (CmPr *)out;
    o->a = r.a;
    o->b = *(lom_iptr *)&r.b;
    if ((char)r.a == 6) {
        if ((r.a & 0x100) == 0)
            return 1;
    }
    return 0;
}
