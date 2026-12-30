#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap18_2.h"

#include "../../include/lom/game/video/events_video.h"
extern "C" int f5397f0(void *, int, int, void *);
extern int g_5aa12c;
struct D2LE {
    char p[0x14];
    void f4bd210(void *fp) __asm__("__ZN4G8Tn7f4bd210EPv");
};
struct D2Ld {
    char p00[0x10];
    char lom_gap_0[16]; int f10[33];
    int f68;
    int f6c;
    D2El14 *f70;
    int f74;
    char f78[0x40];
    int ai_load_strategy(void *fp);
};
int D2Ld::ai_load_strategy(void *fp)
{
    if (f70) {
        delete[] f70;
        f70 = 0;
    }
    f5397f0(&f68, 4, 1, fp);
    f5397f0(&f6c, 4, 1, fp);
    f5397f0(&f74, 4, 1, fp);
    f70 = new D2El14[f74];
    if (f70 == 0)
        return f74 = 0;
    int i;
    for (i = 0; i < f74; i++)
        ((D2LE *)f70)[i].f4bd210(fp);
    if (g_5aa12c >= 0x38) {
        int n;
        if (g_5aa12c >= 0x4d)
            f5397f0(&n, 4, 1, fp);
        else
            n = 0x13;
        for (i = 0; i < n; i++)
            f5397f0(&f10[((lom_cm(lom_offmap18_2_v, lom_offmap18_2_s, 18, 16 + lom_ix(i) * 4) - 32) / 4)], 4, 1, fp);
    }
    if (g_5aa12c >= 0x5b)
        f5397f0(f78, 0x40, 1, fp);
    return 1;
}
