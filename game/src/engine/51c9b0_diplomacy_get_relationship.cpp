#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap18_2.h"

struct __attribute__((aligned(8))) G11U {
    int w[63];
    int diplomacy_get_relationship(int a);
};
int G11U::diplomacy_get_relationship(int a)
{
    if (a >= 0 && a < 16) {
        if (a == w[(41)])
            return 8;
        return w[((lom_cm(lom_offmap18_2_v, lom_offmap18_2_s, 18, 0 + lom_ix(a + 0x1e) * 4) - 0) / 4)];
    }
    return 16;
}
