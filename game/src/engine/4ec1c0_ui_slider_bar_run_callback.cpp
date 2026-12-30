#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) G9Pr { int a; char lom_gap_0[4]; int  b; };
static __inline void push1(int v)
{
    G9Pr pr;
    pr.a = 1;
    pr.b = v;
    G9Vm *vm = (G9Vm *)game_script_vm;
    if (vm->cnt != 0) {
        int q = vm->cnt - 1;
        vm->cnt = q;
        ((G9Pr *)vm->st)[q] = pr;
    } else {
        vm->f90 = 3;
        vm->f4d4550();
        vm->f90 = 0;
        vm->fa4 = 0;
    }
}
void G9Lo::ui_slider_bar_run_callback(int a, int b, int c)
{
    push1(a);
    push1(b);
    push1(c);
    game_script_vm->f4d05e0(i64, LOM_SVSTORED(i68));
}
