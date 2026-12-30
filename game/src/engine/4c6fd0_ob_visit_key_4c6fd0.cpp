#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
void G9Ob::f4c6fd0(int key, unsigned tag, int *p3, G9Vm *vm)
{
    G9Nd *n = LOM_I2P(G9Nd *, w198);
    if (n != 0) {
        while (n != 0 && key != n->b)
            n = n->next;
        if (n != 0) {
            while (key == n->b) {
                int s1 = n->a;
                int r1 = s1 % *(int *)(map_get() + (196));
                int s2 = n->a;
                int r2 = s2 / *(int *)(map_get() + (196));
                if (vm->cnt != 0) {
                    int *st = vm->st;
                    int c = vm->cnt - 1;
                    vm->cnt = c;
                    lom_cst(8, &(st[(((lom_ix(c * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                    lom_cst(8, &(st[(((lom_ix(c * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (r1));
                } else {
                    vm->f90 = 3;
                    vm->f4d4550();
                    vm->f90 = 0;
                    vm->fa4 = 0;
                }
                if (vm->cnt != 0) {
                    int *st = vm->st;
                    int c = vm->cnt - 1;
                    vm->cnt = c;
                    lom_cst(8, &(st[(((lom_ix(c * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
                    lom_cst(8, &(st[(((lom_ix(c * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (r2));
                } else {
                    vm->f90 = 3;
                    vm->f4d4550();
                    vm->f90 = 0;
                    vm->fa4 = 0;
                }
                vm->f4d05e0(tag, p3);
                int t = vm->f6c;
                vm->f6c = vm->f70;
                if (t != 0)
                    return;
                n = n->next;
                if (n == 0)
                    return;
            }
        }
    }
}
