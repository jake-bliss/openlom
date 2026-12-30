#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap19.h"

struct __attribute__((aligned(8))) G11Pq {
    char pad[0x14];
    char lom_gap_0[20]; int a[12];
    char lom_gap_1[48]; int n;
};
struct __attribute__((aligned(8))) G11En {
    char pad[0x120];
    char lom_gap_0[92]; int w120;
};
struct __attribute__((aligned(8))) G11Sq {
    int pad;
    char lom_gap_0[4]; int w4;
    G11En *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    G11Pq *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void unit_get_attr_total(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    void unit_get_hit_points_and_max(int *out, int *io);
};
void G11Sq::unit_get_hit_points_and_max(int *out, int *io)
{
    G11Pq *p = unit_get_figure_group();
    if (!p) {
        *out = w4;
        unit_get_attr_total(0x2f, io);
        return;
    }
    int s = 0;
    for (int i = 0; i < p->n; i++)
        s += p->a[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)];
    w4 = s;
    *out = s;
    unit_get_attr_total(0x2f, io);
    G11En *e = f521e00();
    if (e)
        *io = e->w120 * *io;
    else
        *io = *out;
}
