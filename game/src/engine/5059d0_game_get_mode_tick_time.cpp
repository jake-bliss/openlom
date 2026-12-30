#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sc {
    char p[0x22ffc];
    char lom_gap_0[856]; struct { int a, b, c; } s[9];
    int game_get_mode_tick_time(int i, int *out);
};
int G11Sc::game_get_mode_tick_time(int i, int *out)
{
    if (i >= 0 && i < 9) {
        *out = s[i].a;
        return 1;
    }
    return 0;
}
