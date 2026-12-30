#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5ae9c4;
extern int *g_5ae970;
struct Ob4ae { char p[8]; int f08; };
struct Dr4ae { int path_pool_next_step(int *, int) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii"); };
extern Dr4ae path_step_pool;
extern Map g_5ae958;
struct Ov4ae { void f469ae0(Ob4ae *) __asm__("__ZN8G3DLight16light_offset_posEPf"); };
extern Ov4ae g_5876d0;
struct __attribute__((aligned(8))) Sl4ae { char p[0x4c]; int f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv"); char lom_gap_0[44]; };
struct __attribute__((aligned(8))) Ac4ae {
    char p00[0x1c];
    char lom_gap_0[28]; int pos;
    char lom_gap_1[4]; char p20[0x24];
    char lom_gap_2[36]; int dir;
    char lom_gap_3[4]; char p48[8];
    char lom_gap_4[8]; int idx;
    char lom_gap_5[4]; char p54[0x70];
    char lom_gap_6[104]; Sl4ae slots[1];
    int f4209e0(int) __asm__("__ZN5ArmyH15army_best_scoreEi");
    int f421020(int, int) __asm__("__ZN4Self2goEii$d7bca723");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    void cls9_tu_4ae5e0(Ob4ae *o, int a1, int a2);
};
#define AF(T, off) (*(T *)((char *)this + (off)))
void Ac4ae::cls9_tu_4ae5e0(Ob4ae *o, int a1, int a2)
{LOM_UNSHIFTED("src/eng/4aec10_cls9_tu_4aec10.cpp: view parted flow: A:__ZN5Ac4ae14cls9_tu_4ae5e0EP5Ob4aeii:t + 0x0 as A:__ZN8C94ae7e014cls9_tu_4ae7e0EPfS0_S0_s:t");
    int x, y;
    int p = pos;
    if (a1 <= 0 || AF(int, 2200) != 0) goto tail;
    {
        int n = f4209e0(p);
        if (AF(int, 2192) < AF(int, 2196)) {
            a1 -= (n + 1) * AF(int, 2196);
            if (a1 <= 0) goto tail;
        }
        int st = AF(int, 2184);
        if (st >= 0) {
            int dd;
            while ((dd = path_step_pool.path_pool_next_step(&st, 0)) != 8) {
                int nx = g_5ae970[dd + p * 8];
                int n2 = f4209e0(nx);
                int cc = f421020(p, nx);
                int c = (n2 + 1) * cc;
                if (g_5ae958.has_entity(nx) != 0) goto tail;
                a1 -= c;
                p = nx;
                if (a1 <= 0) goto tail;
            }
        } else {
            if (f420560() != 0) goto tail;
            if (AF(int, 2204) < 0) goto tail;
            int cur = dir;
            while (a1 > 0) {
                int tg = AF(int, 2204);
                if (p == tg) goto tail;
                int d = g_5ae958.direction(p, tg);
                if (cur != d) {
                    int df = (cur - d) & 7;
                    if (df > 4) df = 8 - df;
                    a1 += -df * 2;
                    if (a1 <= 0) goto tail;
                    cur = d;
                }
                int nx = g_5ae970[d + p * 8];
                int n2 = f4209e0(nx);
                int cc = f421020(p, nx);
                int c = (n2 + 1) * cc;
                if (g_5ae958.has_entity(nx) != 0) goto tail;
                a1 -= c;
                p = nx;
            }
        }
    }
tail:
    x = p % g_5ae9c4;
    g_5ae958.fn_4a6700_2(o, x, p / g_5ae9c4, this);
    if (slots[idx].f521e30() != 0 && lom_cld(8, &(AF(int, 2320))) != 0) {
        o->f08 = AF(int, 2356);
        g_5876d0.f469ae0(o);
    }
}
