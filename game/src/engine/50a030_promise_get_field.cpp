#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Qg {
    int w[5];
    int promise_get_field(int i, int *out);
char lom_gap_0[20]; };
int G11Qg::promise_get_field(int i, int *out)
{
    switch (i) {
    case 0:
        *out = lom_cld(8, &(w[0]));
        return 1;
    case 1:
        *out = lom_cld(8, &(w[(2)]));
        return 1;
    case 2:
        *out = lom_cld(8, &(w[(4)]));
        return 1;
    case 3:
        *out = lom_cld(8, &(w[(6)]));
        return 1;
    case 4:
        *out = lom_cld(8, &(w[(8)]));
        return 1;
    default:
        return 0;
    }
}
