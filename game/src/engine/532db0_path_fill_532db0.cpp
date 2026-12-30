#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g12sl.h"
extern char str_storm_h_path_lomse[];
extern int g_574404, g_574408, g_57440c, g_574410, g_5d3858;
void *__stdcall f533864(int n, const char *file, int line, int z);
int __stdcall f53385e(void *p, const char *file, int line, int z);
struct E4Pf;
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
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) E4Po : ArmyUnit {
    int f420600() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
};
struct E4Tm {
    char *base;
    char p04[0x1b8 - 4];
    char lom_gap_0[28]; int f1b8;
    void region_map_label_connectivity() __asm__("__ZN4G9Tm29region_map_label_connectivityEv");
};
struct __attribute__((aligned(8))) E4Cs : Map {
    int f4a4c30(int k) __asm__("__ZN3Map10tile_flagsEi");
    int f532c30(E4Pf *pf, int a, int b, float f) __asm__("__lom_abi_f62b1d4faa");
};
struct E4Pf {
    int f0;
    int *cost;
    int n;
    char lom_gap_0[4]; int w;
    void f531b20(int n) __asm__("__ZN4D2Z98z9_allocEi");
    void f531c70(int s) __asm__("__ZN4D5Dj26map_compute_distance_fieldEi");
    int f531ed0(int s) __asm__("__ZN5D2Z108z10_pickEi");
    int path_fill_532db0(E4Po *o, int goal, int *start, int *dst, int *cnt, int maxlen, int flag);
};
extern E4Cs g_5ae958;
extern E4Tm region_map;
int E4Pf::path_fill_532db0(E4Po *o, int goal, int *start, int *dst, int *cnt, int maxlen, int flag)
{
    int total = g_5ae958.lh * g_5ae958.lw;
    w = g_5ae958.lw;
    if (n != total) {
        f531b20(total);
        g_5d3858 = 0;
        g_574404 = -1;
        g_574408 = -1;
        g_57440c = -1;
    }
    int loc[32];
    int tmp;
    int *sl = (int *)&o->sub;
    int i;
    for (i = 0; i < 0x20; i++) {
        tmp = 1;
        o->sub.unit_get_attr_total(i + 0x6c, &tmp);
        if (tmp < 1)
            tmp = 1;
        loc[i] = tmp;
    }
    if (g_574404 != goal || g_5d3858 != o->f54 || g_57440c != *sl || flag != g_574410) {
        if (o->f54 == 0x40000) {
            if (region_map.f1b8 == 0)
                region_map.region_map_label_connectivity();
            for (i = 0; i < total; i++) {
                if (*(short *)(region_map.base + goal * 6 + 2) == *(short *)(region_map.base + i * 6 + 2))
                    cost[i] = loc[g_5ae958.f4a4c30(i)];
                else
                    cost[i] = 0x7fffffff;
            }
        } else if (o->f54 == 0x80000) {
            if (region_map.f1b8 == 0)
                region_map.region_map_label_connectivity();
            for (i = 0; i < total; i++) {
                if (*(short *)(region_map.base + goal * 6 + 4) == *(short *)(region_map.base + i * 6 + 4))
                    cost[i] = loc[g_5ae958.f4a4c30(i)];
                else
                    cost[i] = 0x7fffffff;
            }
        } else {
            for (i = 0; i < total; i++)
                cost[i] = loc[g_5ae958.f4a4c30(i)];
        }
        g_574404 = goal;
        g_574408 = *start;
        g_5d3858 = lom_cld(8, &(o->f54));
        g_57440c = lom_cld(8, &(*sl));
        g_574410 = flag;
        f531c70(goal);
    }
    int r = g_5ae958.f532c30(this, o->f420600(), *start, 0.5f);
    if (r < 0) {
        *cnt = 0;
        return 0;
    }
    *start = r;
    int *path = (int *)f533864(maxlen * 4 + 4, str_storm_h_path_lomse, 0x3fa, 0);
    *path = *start;
    int cur = *start;
    int len = 1;
    int *q = path;
    do {
        q++;
        cur = f531ed0(cur);
        *q = cur;
        len++;
        if (cur == goal)
            goto found;
    } while (cur != -1 && len < maxlen);
    *cnt = 0;
    if (path != 0)
        f53385e(path, str_storm_h_path_lomse, 0x3f6, 0);
    return 0;
found:
    *cnt = len - 1;
    if (0 < len) {
        int k = len * 4;
        do {
            int t = k - 4;
            k = k - 4;
            *dst = *(int *)((char *)path + t);
            dst++;
            len--;
        } while (len != 0);
    }
    if (path != 0)
        f53385e(path, str_storm_h_path_lomse, 0x3f6, 0);
    return 1;
}
