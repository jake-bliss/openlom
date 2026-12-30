#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sb {
    char p[0x22ffc];
    char lom_gap_0[856]; struct { int a; float b; int c; } s[9];
    int game_set_mode_scale(int i, float v);
};
int G11Sb::game_set_mode_scale(int i, float v)
{
    if (i >= 0 && i < 9) {
        s[i].b = v;
        return 1;
    }
    return 0;
}
