#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap12.h"

struct __attribute__((aligned(8))) G2rSl {
    char p[0x20];
    char lom_gap_0[32]; int f20[6];
    void spell_set_idx3_455290(int i, int v);
};
void G2rSl::spell_set_idx3_455290(int i, int v)
{
    if (i >= 0 && i < 3)
        lom_cst(8, &(f20[((lom_cm(lom_offmap12_v, lom_offmap12_s, 12, 32 + lom_ix(i) * 4) - 64) / 4)]),  (v));
}
