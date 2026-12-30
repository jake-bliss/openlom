#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
struct G9Nd {
    short a, b;
    G9Nd *next;
};
void G9Ob::map_region_enum_adjacent_regions(unsigned tag, int *p, G9Vm *vm)
{
    G9Nd *n = LOM_I2P(G9Nd *, w198);
    do {
        if (n == 0)
            return;
        short k = n->b;
        if (vm->cnt != 0) {
            int *st = vm->st;
            int c = vm->cnt - 1;
            vm->cnt = c;
            lom_cst(8, &(st[(((lom_ix(c * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
            lom_cst(8, &(st[(((lom_ix(c * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (k));
        } else {
            vm->f90 = 3;
            vm->f4d4550();
            vm->f90 = 0;
            vm->fa4 = 0;
        }
        vm->f4d05e0(tag, p);
        int t = vm->f6c;
        vm->f6c = vm->f70;
        if (t != 0)
            return;
        int kp = n->b;
        n = n->next;
        if (n == 0)
            return;
        while (n != 0 && kp == n->b)
            n = n->next;
    } while (1);
}
