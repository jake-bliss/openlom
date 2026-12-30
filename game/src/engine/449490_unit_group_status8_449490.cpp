#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g5cd2ec.h"
struct __attribute__((aligned(8))) G2rDef {
    char p[0x1c];
    char lom_gap_0[28]; int cls;
    char lom_gap_1[4]; char q[0x164 - 0x20];
    char lom_gap_2[68]; int k;
};
struct __attribute__((aligned(8))) G2rM {
    int id;
    char lom_gap_0[4]; int b[2];
    char lom_gap_1[4]; int v;
    char r[0x4c - 0x10];
    int unit_get_special_effect(int k) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void unit_get_attr_total(int k, int *out) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int f521fc0() __asm__("__ZN5G11Sq21unit_total_hit_pointsEv");
char lom_gap_2[36]; };
struct __attribute__((aligned(8))) G2rGrp {
    char p[0x4c];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; char q[0xc4 - 0x50];
    char lom_gap_2[108]; G2rM m[1];
};
int __stdcall unit_group_status8_449490(G2rGrp *g)
{
    int b;
    int a;
    int c;
    int out;
    if (g != 0) {
        b = 0;
        a = 0;
        c = 0;
        G2rM *m = g->m;
        for (int i = 0; i < g->cnt; ) {
            int id = m->id;
            G2rDef *df;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                df = 0;
            else
                df = (G2rDef *)(g_5cd2ec.d + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0));
            if (df != 0 && df->cls == 3 && m->unit_get_special_effect(3) == 0) {
                int k = df->k;
                if (k == 1 || k == 0 || k == 2)
                    b++;
                if (m->f521fc0() >= 0x15)
                    a++;
            }
            m->f521fc0();
            m->unit_get_attr_total(0x2e, &out);
            if (out <= m->v)
                c++;
            i++;
            m++;
        }
        if (b != 0) {
            if (c != g->cnt)
                return 2;
            if (b == g->cnt && a == g->cnt)
                return 0;
            if (a == 0)
                return 4;
            if (a > 0)
                return 3;
        }
    }
    return 1;
}
