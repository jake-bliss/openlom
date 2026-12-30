#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Bt::selection_clear()
{
    int *p = (int *)((char *)this + 0x18);
    int n = 0x1e;
    do {
        G12Un48 *a = ((G12Cb *)&g_5aa12c)->f485080(*p, 0x2f);
        lom_uptr u;
        if (a != 0) {
            a->f30 &= 0xffffffdf;
            ((unsigned char *)a)[(104)] |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 3);
        if (u != 0) {
            ((G12Un48 *)u)->f30 &= 0xfffffffd;
            ((unsigned char *)u)[(104)] |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 2);
        if (u != 0) {
            ((G12Un48 *)u)->f30 &= 0xfffffffd;
            ((unsigned char *)u)[(104)] |= 2;
        }
        u = ((G12Cb *)&g_5aa12c)->f482ac0(*p, 1);
        if (u != 0) {
            ((G12Un48 *)u)->f30 &= 0xfffffffd;
            ((unsigned char *)u)[(104)] |= 2;
        }
        p[-1] = -1;
        *p = -1;
        p[1] = 0;
        p += 3;
        n--;
    } while (n != 0);
    *(int *)((char *)this + 0x3fc) = 0;
    return 1;
}
