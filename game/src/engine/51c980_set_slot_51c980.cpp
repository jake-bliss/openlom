#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap18_2.h"

struct __attribute__((aligned(8))) G11T {
    int w[63];
    int set_slot_51c980(int a, int b);
};
int G11T::set_slot_51c980(int a, int b)
{
    if (a >= 0 && a < 16 && b >= 0 && b < 16) {
        w[((lom_cm(lom_offmap18_2_v, lom_offmap18_2_s, 18, 0 + lom_ix(a + 0x1e) * 4) - 0) / 4)] = b;
        return 1;
    }
    return 0;
}
