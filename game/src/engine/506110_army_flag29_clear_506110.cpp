#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Ag {
    char p[0x30];
    char lom_gap_0[48]; unsigned flags;
    char lom_gap_1[4]; char q[0x5cc - 0x34];
    char lom_gap_2[864]; unsigned mask;
    unsigned f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
};
struct __attribute__((aligned(8))) G11Ah {
    char p[0x48];
    char lom_gap_0[72]; int bit;
    int army_flag29_clear_506110(G11Ag *a);
};
int G11Ah::army_flag29_clear_506110(G11Ag *a)
{
    if (a->f506100() == 0)
        return 1;
    return (1 << bit & a->mask) == 0;
}
