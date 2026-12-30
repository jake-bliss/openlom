#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/types/c_g12sl.h"
struct D5Ar {
    char p00[0x14];
    char lom_gap_0[20]; int f14;
    char lom_gap_1[4]; char p18[0x54 - 0x18];
    char lom_gap_2[60]; int f54;
    char lom_gap_3[4]; char p58[0xc4 - 0x58];
    char lom_gap_4[100]; int f0c4;
    char lom_gap_5[4]; char pc8[0xec - 0xc8];
    char lom_gap_6[28]; int fec;
    void (__cdecl *cb)(int, void *);
    int cbarg;
};
struct D5Gd {
    int *dist;
    int *w;
    int n;
    char lom_gap_0[4]; int pc;
    void f531b20(int) __asm__("__ZN4D2Z98z9_allocEi");
    void f531c70(int) __asm__("__ZN4D5Dj26map_compute_distance_fieldEi");
    void dj_refresh_533110(D5Ar *a, D5Ar *b);
};
extern int g_5d3858;
extern int g_574404;
extern unsigned g_574408;
extern int g_57440c;
extern int g_574410;
void D5Gd::dj_refresh_533110(D5Ar *a, D5Ar *b)
{
    int sz = g_state.map.lh * g_state.map.lw;
    int i;
    int k;
    int loc;
    int cost[32];
    int bx = ((int *)b)[5];
    int by = ((int *)b)[59];
    volatile int room[2];
    room[0] = 0;
    pc = g_state.map.lw;
    if (n != sz) {
        f531b20(sz);
        g_5d3858 = 0;
        g_574404 = -1;
        g_574408 = 0xffffffff;
        g_57440c = -1;
    }
    int *tab = &a->f0c4;
    i = 0;
    {
        int *q = cost;
        do {
            int r = 1;
            ((G12Sl *)tab)->unit_get_attr_total(i + 0x6c, &r);
            loc = bx;
            if (r < 0)
                r = 0;
            i++;
            *q = r + 1;
            q++;
        } while (i < 0x20);
    }
    if (g_574404 != bx || g_5d3858 != a->f54 || g_57440c != *tab || g_574410 != by) {
        if (a->f54 == 0x40000) {
            if (region_map.ready == 0)
                region_map.region_map_label_connectivity();
            k = 0;
            if (0 < sz) {
                int off = 0;
                int base = loc * 6 + 2;
                do {
                    if (*(short *)((char *)region_map.arr + base) == *(short *)((char *)region_map.arr + 2 + off)) {
                        int t = g_state.map.tile_flags(k);
                        w[k] = cost[t];
                    } else {
                        w[k] = 0x7fffffff;
                    }
                    k++;
                    off += 6;
                    loc = bx;
                } while (k < sz);
            }
        } else if (a->f54 == 0x80000) {
            if (region_map.ready == 0)
                region_map.region_map_label_connectivity();
            k = 0;
            if (0 < sz) {
                int off = 0;
                int base = loc * 6 + 4;
                do {
                    if (*(short *)((char *)region_map.arr + base) == *(short *)((char *)region_map.arr + 4 + off)) {
                        int t = g_state.map.tile_flags(k);
                        w[k] = cost[t];
                    } else {
                        w[k] = 0x7fffffff;
                    }
                    k++;
                    off += 6;
                    loc = bx;
                } while (k < sz);
            }
        } else {
            k = 0;
            if (0 < sz) {
                do {
                    int t = g_state.map.tile_flags(k);
                    w[k] = cost[t];
                    k++;
                } while (k < sz);
            }
        }
        g_574408 = 0xffffffff;
        g_5d3858 = lom_cld(8, &(a->f54));
        g_57440c = lom_cld(8, &(*tab));
        g_574410 = by;
        g_574404 = loc;
        f531c70(loc);
    }
    { extern void lom_job_run(const void *, int *) __asm__("_lom_job_run"); lom_job_run(b, (int *)this); }
}
