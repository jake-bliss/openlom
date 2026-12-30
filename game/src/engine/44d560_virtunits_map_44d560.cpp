#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0};
#include "../../include/lom/maps/offmap2.h"

#include "../../include/lom/lom.h"
#include "j1.h"
void J1VirtUnits::f44d560()
{
    for (int k = 0; k < 12; k++)
        slot[k] = -1;
    int i = 0;
    int j = 1;
    if (obj->cnt > i) {
#ifdef __LP64__
        int *grp = slot;
#else
        int *grp = slot - 4;
#endif
        int base = -4;
        do {
            if (obj->units[i].f4e7150() != -1) {
#ifdef __LP64__
                *grp = i;
                grp += 4;
                base += 4;
                j = 1;
#else
                grp += 4;
                base += 4;
                j = 1;
                *grp = i;
#endif
            } else {
                lom_cst(lom_cnw(lom_cn0, 1, (char *)&(((int *)this)[((lom_cm(lom_offmap2_v, lom_offmap2_s, 2, 0 + lom_ix(1 + j + base) * 4) - 0) / 4)]) - (char *)(((int *)this)) + 0), &(((int *)this)[((lom_cm(lom_offmap2_v, lom_offmap2_s, 2, 0 + lom_ix(1 + j + base) * 4) - 0) / 4)]),  (i));
                j++;
                if (j == 4 || j == 8)
                    j++;
            }
            i++;
        } while (i < obj->cnt);
    }
}
