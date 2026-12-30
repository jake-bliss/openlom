#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16.h"

struct __attribute__((aligned(8))) G11Sl {
    int pad[4];
    char lom_gap_0[16]; int w[22];
    int ai_get_event_response(int a);
char lom_gap_1[48]; };
int G11Sl::ai_get_event_response(int a)
{
    if (a >= 0 && a < 22)
        return w[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 16 + lom_ix(a) * 4) - 32) / 4)];
    return -1;
}
