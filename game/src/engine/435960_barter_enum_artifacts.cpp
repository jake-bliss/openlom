#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#include "../../include/lom/lp64.h"
struct G2aArt {
    int f0, f4, f8, fc;
};
extern G2aArt *g_5788c4;
extern int current_artifact_id;
extern int g_555d70;
extern int g_555d74;
void G2aBarter::barter_enum_artifacts(G2aVm *vm_, int pid, unsigned tag, lom_svpay payload)
{
    int side;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return;
    G2aVm *vm = vm_;
    int i = 0;
    G2aBItem *p = &it[side * 7];
    for (; i < 7; i++, p++) {
        if (p->t == 7) {
            G2aArt *a = g_5aa12c.f4298a0(p->v, &pid, (int *)&vm_);
            if (a) {
                g_5788c4 = a;
                current_artifact_id = a->fc;
                g_555d74 = pid;
                g_555d70 = (int)vm_;
                vm->f4d05e0(tag, payload);
                int done = vm->exit_flag;
                vm->exit_flag = vm->quit_flag;
                if (done)
                    return;
            }
        }
    }
}
