#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char negative_resources_proc[];
extern char g_5844c4[];
void G8Tn::f4bb460()
{
    if (G2C(int, 3392) < 0 || G2C(int, 3400) < 0 || G2C(int, 3404) < 0) {
        int u = G2C(int, 5872);
        G2C(int, 124) = G2C(int, 124) + 1;
        G8Vm *vm = *(G8Vm **)&game_script_vm;
        G8Pr e;
        e.a = 1;
        e.b = u;
        if (vm->cnt != 0) {
            int n = vm->cnt - 1;
            vm->cnt = n;
            G8Pr *b = (G8Pr *)vm->st;
            b[n] = e;
        } else {
            vm->f404ab0(3);
        }
        vm = *(G8Vm **)&game_script_vm;
        G8Pr e2;
        e2.a = 1;
        e2.b = G2C(int, 124);
        if (vm->cnt != 0) {
            int n = vm->cnt - 1;
            vm->cnt = n;
            G8Pr *b = (G8Pr *)vm->st;
            b[n] = e2;
        } else {
            vm->f404ab0(3);
        }
        vm = *(G8Vm **)&game_script_vm;
        vm->f4d05e0(*(int *)&negative_resources_proc, LOM_GPAY(*(int *)&g_5844c4));
        if (G2C(int, 3392) < 0)
            G2C(int, 3392) = 0;
        if (G2C(int, 3400) < 0)
            G2C(int, 3400) = 0;
        if (G2C(int, 3404) < 0)
            G2C(int, 3404) = 0;
    } else {
        G2C(int, 124) = 0;
    }
    if ((G2C(unsigned char, 5920) & 2) != 0)
        ((G8Q9 *)((char *)this + (8008)))->f51bc00();
    f506e30();
    G2C(unsigned, 5920) |= 0x40;
}
