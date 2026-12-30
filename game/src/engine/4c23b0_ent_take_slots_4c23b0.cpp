#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/uslot.h"
void G8Ent::f4c23b0(char *p)
{
    int n = G2C(int, 152);
    int i = 0;
    if (0 < *(int *)(p + (152))) {
#ifdef __LP64__
        char *row = lom_urow(p, 0);
        do {
            int k = G2C(int, 152) + i;
            if (k < 3) {
                lom_urow_copy(lom_urow(this, k), row, 1);
                *lom_uref(row, 0x18) = 0;
                *lom_uref(row, 0x1c) = 0;
                *lom_uref(row, 0x14) = 0;
                n++;
            } else {
                ((G8Rv *)row)->unit_slot_release();
            }
            i++;
            row = lom_urow_step(row, 1);
        } while (i < *(int *)(p + (152)));
#else
        int *q = (int *)(p + 0xe0);
        do {
            int k = G2C(int, 0x4c) + i;
            if (k < 3) {
                *(G8Sl *)(USLOT(this, k)) = *(G8Sl *)(q - 7);
                q[-1] = 0;
                q[0] = 0;
                q[-2] = 0;
                n++;
            } else {
                ((G8Rv *)(q - 7))->unit_slot_release();
            }
            i++;
            q += 0x13;
        } while (i < *(int *)(p + 0x4c));
#endif
    }
    lom_cst(8, &((*(int *)((char *)this + (152)))),  (n));
    lom_cst(8, &(*(int *)(p + (152))),  (0));
}
