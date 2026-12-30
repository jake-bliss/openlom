#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#include "../../include/lom/lp64.h"
void G2aBarter::barter_enum_terrain_sprites(G2aVm *vm, int pid, unsigned tag, lom_svpay payload)
{
    int side;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return;
    int i = 0;
    G2aBItem *p = &it[side * 7];
    for (; i < 7; i++, p++) {
        if (p->t == 11) {
            VM_PUSH_LOCALVAL(vm, 1, p->v);
            vm->f4d05e0(tag, payload);
            int done = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (done)
                return;
        }
    }
}
