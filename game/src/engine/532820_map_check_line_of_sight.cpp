#include "../../include/lom/unit.h"
#include <stdlib.h>
extern char g_54ea10[];
#pragma intrinsic(abs)
extern unsigned char g_583100;
extern int g_5ae918;
extern float map_gate_height, map_walk_height, wall_height;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/cell.h"
#include "../../include/lom/types/loc.h"
#include "../../include/lom/game/records/TileDefs.h"
#include "../../include/lom/types/map.h"
#include "../../include/lom/types/res_mgr.h"
#include "../../include/lom/game/records/LocObs_2.h"
#include "../../include/lom/game/records/MapGuard.h"
#include "../../include/lom/game/records/Rec1k.h"
#include "../../include/lom/types/player.h"
#include "../../include/lom/types/map.h"
struct E4Ls : Map {
    void f4a9a60(unsigned *out, int id) __asm__("__ZN3Map12get_flagwordEPji");
    int f4a51c0(int x, int y) __asm__("__ZN3Map9loc_indexEii");
    int map_check_line_of_sight(int a, float f2, int b, float f4, float f5);
};
int E4Ls::map_check_line_of_sight(int a, float f2, int b, float f4, float f5)
{
    unsigned fl;
    int los = 0;
    if (a == b)
        return 0;
    f4a9a60(&fl, a);
    if ((fl & 0x200000) == 0) {
        f4a9a60(&fl, b);
        if ((fl & 0x200000) == 0) {
            int ww = lw;
            int ax = a % ww;
            int dx = b % ww - ax;
            int ay = a / ww;
            int dy = b / ww - ay;
            if (g_583100 == 2 && 1 < g_5ae918)
                los = 1;
            if (los != 0 || abs(dy) < abs(dx)) {
                dx = b % ww - ax;
                if (dx != 0) {
                    float lo = cells[a].elev;
                    float hi = cells[b].elev;
                    if (f2 > lo)
                        lo = f2;
                    if (f4 > hi)
                        hi = f4;
                    int x = ax << 16;
                    int y = ay << 16;
                    int n = abs(dx);
                    float lim = lo + f5;
                    float step = (hi - lo) / (float)n;
                    int c = 0;
                    if (-1 < n) {
                        do {
                            int id = f4a51c0(x >> 16, y >> 16);
                            float v = cells[id].elev;
                            f4a9a60(&fl, id);
                            if ((fl & 0x400000) == 0) {
                                if ((fl & 0x38000) == 0) {
                                    if ((fl & 0x200000) == 0) {
                                        if ((fl & 0x800000) != 0)
                                            v = v - map_walk_height * *(float *)&g_54ea10;
                                    } else
                                        v = v + map_walk_height;
                                } else
                                    v = v + wall_height;
                            } else
                                v = v + map_gate_height;
                            if (v > lim)
                                return 0;
                            lim = step + lim;
                            y += ((b / ww - ay) * 0x10000) / n;
                            x += (((dx < 1) - 1 & 2) - 1);
                            c++;
                        } while (c <= n);
                    }
                }
                if (los == 0)
                    return 1;
            }
            ww = lw;
            ay = a / ww;
            dy = b / ww - ay;
            if (dy != 0) {
                float lo = cells[a].elev;
                float hi = cells[b].elev;
                if (f2 > lo)
                    lo = f2;
                if (f4 > hi)
                    hi = f4;
                int n = abs(dy);
                float lim = lo + f5;
                float step = (hi - lo) / (float)n;
                int x = a % ww << 16;
                int c = 0;
                if (-1 < n) {
                    for (;;) {
                        int id = f4a51c0(x >> 16, ay);
                        float v = cells[id].elev;
                        f4a9a60(&fl, id);
                        if ((fl & 0x400000) == 0) {
                            if ((fl & 0x38000) == 0) {
                                if ((fl & 0x200000) == 0) {
                                    if ((fl & 0x800000) != 0)
                                        v = v - map_walk_height * *(float *)&g_54ea10;
                                } else
                                    v = v + map_walk_height;
                            } else
                                v = v + wall_height;
                        } else
                            v = v + map_gate_height;
                        if (v > lim)
                            break;
                        lim = step + lim;
                        ay += (((dy < 1) - 1 & 2) - 1);
                        x += ((b % ww - a % ww) * 0x10000) / n;
                        c++;
                        if (n < c)
                            return 1;
                    }
                    return 0;
                }
            }
        }
    }
    return 1;
}
