#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_G11En.h"
extern G11En *g_5d2cd8;
struct G11Vm : GameScript {};
struct G11Hd {
    char p[0x84];
    char lom_gap_0[12]; G11En *list;
    void treaty_enum_promises(G11Vm *vm, unsigned a, int *b);
};
void G11Hd::treaty_enum_promises(G11Vm *vm, unsigned a, int *b)
{
    G11En *x = list;
    while (x != 0) {
        g_5d2cd8 = x;
        vm->exec_value_pair(a, b);
        int t = vm->exit_flag;
        vm->exit_flag = vm->quit_flag;
        if (t != 0)
            break;
        x = x->next;
    }
}
