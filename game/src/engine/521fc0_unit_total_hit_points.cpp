#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19.h"

struct __attribute__((aligned(8))) G11Pq {
    char pad[0x14];
    char lom_gap_0[20]; int a[12];
    char lom_gap_1[48]; int n;
};
struct __attribute__((aligned(8))) G11Sq {
    int pad;
    char lom_gap_0[4]; int w4;
    void *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    G11Pq *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    int unit_total_hit_points();
};
int G11Sq::unit_total_hit_points()
{
    if (!f521e00())
        return 0;
    G11Pq *p = unit_get_figure_group();
    if (!p)
        return w4;
    int s = 0;
    for (int i = 0; i < p->n; i++)
        s += p->a[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)];
    w4 = s;
    return s;
}
