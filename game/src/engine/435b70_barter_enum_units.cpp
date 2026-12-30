#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#include "../../include/lom/lp64.h"
void G2aBarter::barter_enum_units(G2aVm *vm, int pid, unsigned tag, lom_svpay payload)
{
    int side;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return;
    int i = 0;
    char *q = &it[side * 7].u;
    for (; i < 7; i++, q += 6) {
        if (q[-1] == 5) {
            G2aBItem *p = (G2aBItem *)((LOM_UNSHIFTED("src/eng/435b70_barter_enum_units.cpp:16: +: object of unknown layout"), q - 5));
            VM_PUSH_LOCALVAL(vm, 1, p->v);
            VM_PUSH_LOCALVAL(vm, 1, p->u);
            vm->f4d05e0(tag, payload);
            int done = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (done)
                return;
        }
    }
}
