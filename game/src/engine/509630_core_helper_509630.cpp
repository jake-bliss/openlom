#include "../../include/lom/unit.h"
struct T509630 {
    int f0;
    char p[0x14];
    char lom_gap_0[16]; lom_iptr f18;
    char p1c[0x24 - 0x1c];
    char lom_gap_2[8]; int *f24;
    char p28[4];
    int f2c;
    void z() __asm__("__ZN5G11Ix25tileset_build_match_indexEv");
    int core_helper_509630(int a, int b);
};
int T509630::core_helper_509630(int a, int b)
{
    if (f0 == 0)
        z();
    if (a >= 0 && a < f2c && f18 != 0 && b >= 0 && b < 8)
        return f24[b + a * 8];
    return -1;
}
