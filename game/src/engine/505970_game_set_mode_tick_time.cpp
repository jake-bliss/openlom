#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sa {
    char p[0x22ffc];
    char lom_gap_0[856]; struct { int a, b, c; } s[9];
    int game_set_mode_tick_time(int i, int v);
};
int G11Sa::game_set_mode_tick_time(int i, int v)
{
    if (i >= 0 && i < 9 && v >= 1) {
        s[i].a = v;
        return 1;
    }
    return 0;
}
