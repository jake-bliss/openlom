#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
struct __attribute__((aligned(8))) G10Dc {
    char p[0xc];
    char lom_gap_0[12]; int c;
    int imp_handle_dec_ref();
};
int G10Dc::imp_handle_dec_ref()
{
    int v = c - 1;
    lom_cst(8, &(c),  (v));
    if (v <= 0) {
        lom_cst(8, &(c),  (0));
        return 1;
    }
    return 0;
}
