#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/types/app_obj.h"
extern Map g_5ae958;
struct __attribute__((aligned(8))) D5Ar {
    char p00[0x1c];
    char lom_gap_0[28]; int loc;
    char lom_gap_1[4]; char p20[0x54 - 0x20];
    char lom_gap_2[52]; unsigned flags;
    unsigned f4207b0(unsigned a) __asm__("__ZN5ArmyH25army_masked_movement_maskEj");
};
static inline int d5_same(LoB *t, unsigned f, int la, int le)
{
    if (f & 0x100000)
        return 1;
    int m = f & 0x40000;
    if (m && (f & 0x80000))
        return 1;
    if (m) {
        if (t->ready == 0)
            t->region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < t->n && le < t->n)
            return t->eqb(la, le);
        return 0;
    }
    if (f & 0x80000) {
        if (t->ready == 0)
            t->region_map_label_connectivity();
        if (la >= 0 && le >= 0 && la < t->n && le < t->n)
            return t->eqc(la, le);
        return 0;
    }
    return 0;
}
int AppObj::move_cost_501520(D5Ar *a, int b)
{
    int tmp[8];
    int i = 0;
    unsigned fl;
    int g = i;
    for (i = 0; i < 8; i++)
        tmp[i] = g_5ae958.loc_step(a->loc, i, 0x40000);
    unsigned z = ((ResSlot *)((char *)this + sel * 0x400 + (145468)))->sel_get_current_unit_mask();
    if (z == 0 && !g) {
        fl = lom_cld(8, &(a->flags));
        return 0x4b - d5_same((LoB *)((char *)this + (186456)), fl, a->loc, b);
    }
    fl = a->f4207b0(z);
    return 0x47 - d5_same((LoB *)((char *)this + (186456)), fl, a->loc, b);
}
