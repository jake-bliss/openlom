#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sd {
    char p[0x22ffc];
    char lom_gap_0[856]; struct { int a, b, c; } s[9];
    int game_get_mode_scale(int i, int *out);
};
int G11Sd::game_get_mode_scale(int i, int *out)
{
    if (i >= 0 && i < 9) {
        *out = s[i].b;
        return 1;
    }
    return 0;
}
