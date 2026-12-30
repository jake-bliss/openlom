#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
extern unsigned army_changed_proc;
extern int *g_5a7bf8;
struct D2Bw : G12Bt {
    int bt_swap(int from, int to);
};
int D2Bw::bt_swap(int from, int to)
{
    G12Un48 *a = ((G12Cb *)&g_5aa12c)->f485080(from, 0x2f);
    lom_uptr u2 = ((G12Cb *)&g_5aa12c)->f482ac0(from, 2);
    lom_uptr u3 = ((G12Cb *)&g_5aa12c)->f482ac0(from, 3);
    lom_uptr u1 = ((G12Cb *)&g_5aa12c)->f482ac0(from, 1);
    int i;
    int *p;
    if (a != 0)
        a->f30 &= 0xffffffdf;
    if (u2 != 0)
        ((G12Un48 *)u2)->f30 &= 0xfffffffd;
    if (u3 != 0)
        ((G12Un48 *)u3)->f30 &= 0xfffffffd;
    if (u1 != 0)
        ((G12Un48 *)u1)->f30 &= 0xfffffffd;
    for (i = 0, p = (int *)((char *)this + 0x18); i < 0x1e; i++, p += 3) {
        if (*p == from) {
            a = ((G12Cb *)&g_5aa12c)->f485080(to, 0x2f);
            u2 = ((G12Cb *)&g_5aa12c)->f482ac0(to, 2);
            u3 = ((G12Cb *)&g_5aa12c)->f482ac0(to, 3);
            u1 = ((G12Cb *)&g_5aa12c)->f482ac0(to, 1);
            if (a != 0)
                a->f30 |= 0x20;
            if (u2 != 0)
                ((G12Un48 *)u2)->f30 |= 2;
            if (u3 != 0)
                ((G12Un48 *)u3)->f30 |= 2;
            if (u1 != 0)
                ((G12Un48 *)u1)->f30 |= 2;
            ((int *)this)[(i + 2) * 3] = to;
            ((int *)((char *)this + i * 12 + 0x1c))[0] = 0;
            ((G12Vm *)game_script_vm)->f4d05e0(army_changed_proc, g_5a7bf8);
            return 1;
        }
    }
    return 0;
}
