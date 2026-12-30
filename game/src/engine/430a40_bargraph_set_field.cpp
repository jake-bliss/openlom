#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
struct __attribute__((aligned(8))) G2aRec430a40 {
    int r0; char lom_gap_0[4]; int  r4; char lom_gap_1[4]; int  r8; char lom_gap_2[4]; int  rc; char lom_gap_3[4]; int  r10; int  r14;
    void bargraph_set_field(int which, int v);
};
void G2aRec430a40::bargraph_set_field(int which, int v)
{
    switch (which) {
    case 0:
        r10 = v;
        break;
    case 1:
        r14 = v;
        break;
    case 2:
        lom_cst(8, &(r8),  (imp_table.graphic_get_doodad(v)));
        break;
    }
}
