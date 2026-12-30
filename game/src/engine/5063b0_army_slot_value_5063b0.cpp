#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sl {
    int w[19];
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f5228b0(int a, int b) __asm__("__ZN4D2Rq14unit_get_levelEii");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G11Ue {
    char p[0x124];
    char lom_gap_0[92]; int v124;
    char q[1000 - 0x128];
char lom_gap_1[12]; };
struct G11Tb {
    int f0;
    int count;
    G11Ue *tab;
};
extern G11Tb g_5cd2ec;
struct __attribute__((aligned(8))) G11Av {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[0x4c - 0x2c];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; char r[0xc4 - 0x50];
    char lom_gap_4[108]; G11Sl slots[15];
    int army_slot_value_5063b0(int mode);
};
int G11Av::army_slot_value_5063b0(int mode)
{
    int r;
    if (mode != 0) {
        r = 0;
        int i = 0;
        if (0 < n) {
            G11Sl *s = slots;
            do {
                if (s->f525fc0() == 2) {
                    int v = s->f5228b0(f28, i) * 10;
                    if (v > r)
                        r = v;
                }
                i++;
                s++;
            } while (i < n);
        }
    
    } else {
        r = 0;
        int c = n;
        if (0 < c) {
            G11Sl *s = slots;
            do {
                int id = s->w[0];
                G11Ue *e;
                if (id < 0 || id >= g_5cd2ec.count || g_5cd2ec.tab == 0)
                    e = 0;
                else
                    e = &g_5cd2ec.tab[id];
                if (e != 0)
                    r += e->v124;
                s++;
                c--;
            } while (c != 0);
        }
    }
    if (r <= 0)
        r = 1;
    return r;
}
