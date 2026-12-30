#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112};
#include "../../include/lom/maps/offmap16.h"

struct __attribute__((aligned(8))) G11Sl {
    int pad[4];
    char lom_gap_0[16]; int w[33];
    int ai_set_event_response(int a, int b);
    int f51fe50(int a);
};
int G11Sl::ai_set_event_response(int a, int b)
{
    if (a >= 0 && a < 22) {
        lom_cst(lom_cnw(lom_cn0, 15, (char *)&(w[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 16 + lom_ix(a) * 4) - 32) / 4)]) - (char *)(w) + 32), &(w[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 16 + lom_ix(a) * 4) - 32) / 4)]),  (b));
        return 1;
    }
    return 0;
}
