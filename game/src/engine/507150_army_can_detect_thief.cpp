#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Ge {
    char p[0x14];
    char lom_gap_0[20]; unsigned flags;
    char lom_gap_1[4]; char q[1000 - 0x18];
char lom_gap_2[80]; };
struct G11Tb {
    int f0;
    int count;
    G11Ge *tab;
};
extern G11Tb g_5cd2ec;
struct __attribute__((aligned(8))) G11Gs {
    int w[19];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G11Ga {
    char p[0x4c];
    char lom_gap_0[76]; int n;
    char lom_gap_1[4]; char q[0xc4 - 0x50];
    char lom_gap_2[108]; G11Gs slots[15];
    int army_can_detect_thief();
};
int G11Ga::army_can_detect_thief()
{
    for (int i = 0; i < n; i++) {
        int id = slots[i].w[0];
        G11Ge *e = (id >= 0 && id < g_5cd2ec.count && g_5cd2ec.tab != 0) ? &g_5cd2ec.tab[id] : 0;
        if (e != 0 && (e->flags & 0x4000) != 0)
            return 1;
    }
    return 0;
}
