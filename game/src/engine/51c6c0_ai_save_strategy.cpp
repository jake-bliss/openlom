#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap18_2.h"

#include "../../include/lom/game/video/events_video.h"
extern "C" int f539660(const void *, int, int, void *);
struct D2SE {
    char p[0x14];
    void f4bd210(void *fp) __asm__("__ZN4G8Tn7f4bd210EPv");
};
struct D2Sr {
    char p00[0x10];
    char lom_gap_0[16]; int f10[33];
    int f68;
    int f6c;
    D2SE *f70;
    int f74;
    char f78[0x40];
    int ai_save_strategy(void *fp);
};
int D2Sr::ai_save_strategy(void *fp)
{
    f539660(&f68, 4, 1, fp);
    f539660(&f6c, 4, 1, fp);
    f539660(&f74, 4, 1, fp);
    int i;
    for (i = 0; i < f74; i++)
        f70[i].f4bd210(fp);
    int n = 0x16;
    f539660(&n, 4, 1, fp);
    for (i = 0; i < n; i++)
        f539660(&f10[((lom_cm(lom_offmap18_2_v, lom_offmap18_2_s, 18, 16 + lom_ix(i) * 4) - 32) / 4)], 4, 1, fp);
    f539660(f78, 0x40, 1, fp);
    return 1;
}
