#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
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
    char r[0x24 - 0x10];
    char lom_gap_2[20]; unsigned char fl;
    char s[0x4c - 0x25];
    int unit_get_special_effect(int k) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    void unit_get_attr_total(int k, int *out) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    LOM_VPI f5291a0() __asm__("__ZN5G12Sl7f5291a0Ev");
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int unit_is_heir() __asm__("__ZN5G12Sl12unit_is_heirEv");
    int f5228b0(int a, int b) __asm__("__ZN4D2Rq14unit_get_levelEii");
char lom_gap_3[16]; };
struct __attribute__((aligned(8))) G2rGrp {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2[0x4c - 0x2c];
    char lom_gap_2[32]; int cnt;
    char lom_gap_3[4]; char q[0xc4 - 0x50];
    char lom_gap_4[108]; G2rM m[1];
};
int __stdcall unit_group_status7_449250(G2rGrp *g)
{
    if (g == 0)
        return 1;
    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, h = 0;
    int out;
    for (int i = 0; i < g->cnt; i++) {
        G2rM *m = &g->m[i];
        int id = m->id;
        G2rDef *df;
        if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
            df = 0;
        else
            df = (G2rDef *)(g_5cd2ec.d + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0));
        if (df != 0 && df->cls == 2 && m->unit_get_special_effect(2) == 0 && (m->fl & 1) == 0) {
            m->unit_get_attr_total(0x2e, &out);
            if (m->f5291a0()) {
                if (m->unit_is_leader() == 0 && m->unit_is_heir() == 0) {
                    if (m->f5228b0(g->f28, i) >= 10) {
                        a++;
                    } else {
                        d++;
                        if (m->v < out)
                            h++;
                    }
                } else {
                    if (m->f5228b0(g->f28, i) >= 12) {
                        a++;
                    } else {
                        e++;
                        if (m->v < out)
                            h++;
                    }
                }
                f++;
            }
            if (df->k == 2 && m->f5228b0(g->f28, i) == 5) {
                b++;
                if (m->v < out)
                    h++;
            }
        }
        if (m->unit_get_special_effect(2) != 0)
            c++;
    }
    int t = d + b + e;
    if (f == 0 && b == 0)
        return 1;
    if (t == 0) {
        if (a > 0)
            return 6;
        if (c > 0)
            return 3;
    }
    if (h > 0)
        return h != t ? 5 : 2;
    if (c > 0 || a > 0)
        return 4;
    return 0;
}
