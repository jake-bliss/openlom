#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z7::sel_add_army(G12Un48 *a)
{
    if (a != 0) {
        int i;
        int *p;
        if (g_rec_5a8078[local_player_record_index].state == 3 && a->f407d50() != 0)
            return 0;
        i = 0;
        p = (int *)((char *)this + 0x18);
        for (; i < 0x1e; i++, p += 3) {
            if (((G12Cb *)&g_5aa12c)->f482ac0(*p, 0) == 0)
                break;
        }
        if (i < 0x1e) {
            *(int *)((char *)this + i * 0xc + 0x14) = -1;
            *(int *)((char *)this + (i + 2) * 0xc) = lom_cld(8, &(a->f28));
            *(int *)((char *)this + i * 0xc + 0x1c) = -1;
            a->f30 |= 0x20;
            ((unsigned char *)a)[(104)] |= 2;
            return 1;
        }
    }
    return 0;
}
