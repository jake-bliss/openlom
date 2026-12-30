#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct D5Nav {
    char p00[0x18];
    char lom_gap_0[8]; int *f18;
    char p1c[0x6c - 0x1c];
    char lom_gap_1[76]; int f6c;
    int f70;
    int map_dist_wrap(int a, int b, int *c, int *d) __asm__("__ZN5G7Map13map_dist_wrapEiiPiS0_");
    unsigned f4a51c0(int x, int y) __asm__("__ZN3Map9loc_indexEii");
    void f4a4c30(unsigned c) __asm__("__ZN3Map10tile_flagsEi");
    int f531fb0(unsigned c, void *t) __asm__("__ZN4D2Bo9best_slotEjPc");
};
struct D5Dir { unsigned char path_pool_next_step(int *p, int z) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii"); };
extern D5Dir path_step_pool;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D5Mv : ArmyUnit {
    D5Nav *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f41fd40() __asm__("__ZN4Self14army_tu_41fd40Ev");
    int f4c2a10(int c) __asm__("__ZN5G8Ent7f4c2a10Ei");
    int f420890(unsigned c) __asm__("__ZN4Self14army_tu_420890Ei");
    int path_cells_51bd60(int target, int *out, int cap);
};
int D5Mv::path_cells_51bd60(int target, int *out, int cap)
{
    int cnt = 1;
    int from = location;
    if (from == target)
        return 0;
    struct __attribute__((aligned(8))) Fr {
        int st;
        char lom_gap_0[4]; int pad0[2];
        int fx;
        int fy;
        int pad1[4];
    } fr;
    int n = map_get()->map_dist_wrap(from, target, &fr.fx, &fr.fy);
    if (n < 2)
        return 1;
    int *p;
    if (f548 == target && f538 >= 0) {
        int cur = f41fd40();
        unsigned prev = location;
        unsigned cell = location;
        fr.st = lom_cld(8, &(f538));
        int d = path_step_pool.path_pool_next_step(&fr.st, 0);
        if (d != 8) {
            p = (LOM_UNSHIFTED("src/eng/51bd60_path_cells_51bd60.cpp:52: +: object of unknown layout"), out + 1);
            do {
                map_get()->f4a4c30(cell);
                int cost = f4c2a10(map_get()->f531fb0(cell, this));
                if (cur < cost) {
                    cur = f41fd40();
                    if (cnt < cap)
                        p[-1] = prev;
                    cnt++;
                    p++;
                }
                prev = cell;
                cell = map_get()->f18[d + cell * 8];
                cur -= cost;
                d = path_step_pool.path_pool_next_step(&fr.st, 0);
            } while (d != 8);
        }
        if (cnt < cap)
            out[cnt - 1] = prev;
        return cnt;
    }
    int x0 = location % map_get()->f6c;
    int y0 = location / map_get()->f6c;
    int tx = target % map_get()->f6c;
    int ty = target / map_get()->f6c;
    if (fr.fx != 0) {
        if (tx < x0)
            tx += map_get()->f6c;
        else
            tx -= map_get()->f6c;
    }
    if (fr.fy != 0) {
        if (ty < y0)
            ty += map_get()->f70;
        else
            ty -= map_get()->f70;
    }
    unsigned prev = location;
    int ok = 1;
    int cur = f41fd40();
    if (n > 0) {
        int dx = tx - x0;
        int dy = ty - y0;
        int ax = dx;
        int ay = dy;
        int rem = n;
        p = (LOM_UNSHIFTED("src/eng/51bd60_path_cells_51bd60.cpp:98: +: object of unknown layout"), out + 1);
        do {
            int x = ax / n + x0;
            int y = ay / n + y0;
            unsigned cell = map_get()->f4a51c0(x, y);
            map_get()->f4a4c30(cell);
            int cost = f4c2a10(map_get()->f531fb0(cell, this));
            if (f420890(cell) == 0)
                ok = 0;
            if (cur < cost) {
                cur = f41fd40();
                if (cnt < cap)
                    p[-1] = prev;
                cnt++;
                p++;
            }
            ax += dx;
            cur -= cost;
            ay += dy;
            prev = cell;
            rem--;
        } while (rem != 0);
    }
    if (ok == 0)
        cnt++;
    if (cnt < cap)
        out[cnt - 1] = prev;
    return cnt;
}
