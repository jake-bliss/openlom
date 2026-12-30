#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
extern int g_5d3858, g_574404, g_574408, g_57440c, g_574410;
struct D2Z9b {
    lom_iptr f00;
    lom_iptr f04;
    int f08;
    char lom_gap_0[4]; int f0c;
    char lom_gap_1[4]; char p10[8];
    char lom_gap_2[8]; lom_iptr f18; lom_iptr  f1c;
    void f531b20(int n) __asm__("__ZN4D2Z98z9_allocEi");
    void f531c70(int n) __asm__("__ZN4D5Dj26map_compute_distance_fieldEi");
    void __fastcall z9_init();
};
void __fastcall D2Z9b::z9_init()
{
    int w = g_5ae9c4;
    int h = map_height;
    int n = h * w;
    f0c = w;
    if (f08 != n) {
        int i;
        f531b20(n);
        g_5d3858 = 0;
        g_574404 = -1;
        g_574408 = -1;
        g_57440c = -1;
        g_574410 = -1;
        if (f08 > 0) {
            for (i = 0; i < f08; i++)
                LOM_I2P(int *, f04)[i] = 1;
            f531c70((h >> 1) * w + (w >> 1));
        }
    }
}
