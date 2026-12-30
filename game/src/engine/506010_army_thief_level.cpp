#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Sl {
    int w[19];
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f5228b0(int a, int b) __asm__("__ZN4D2Rq14unit_get_levelEii");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G11Ar {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[0x4c - 0x2c];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; char r[0xc4 - 0x50];
    char lom_gap_4[108]; G11Sl slots[15];
    int army_thief_level(int mode);
};
int G11Ar::army_thief_level(int mode)
{
    int v; G11Sl *s; int i; int r;
    r = 1;
    if (mode == 0) {
        r = 0;
        i = 0;
        if (0 < n) {
            s = slots;
            do {
                if (s->f525fc0() == 2)
                    r += s->f5228b0(f28, i);
                i++;
                s++;
            } while (i < n);
            return r;
        }
    } else if (mode == 1) {
        i = 0;
        r = 1;
        if (0 < n) {
            s = slots;
            r = 1;
            do {
                if (s->f525fc0() == 2) {
                    v = s->f5228b0(f28, i);
                    if (r < v)
                        r = v;
                }
                i++;
                s++;
            } while (i < n);
            return r;
        }
    } else if (mode == 2) {
        i = 0;
        r = 12;
        if (0 < n) {
            s = slots;
            do {
                if (s->f525fc0() == 2) {
                    v = s->f5228b0(f28, i);
                    if (v < r)
                        r = v;
                }
                i++;
                s++;
            } while (i < n);
        }
    }
    return r;
}
