#define LOM_VIEW_map_terrain_784 p -> i
#define LOM_VIEW_map_terrain_789 p -> i
#define LOM_VIEW_map_terrain_826 p -> i
#define LOM_VIEW_map_terrain_876 v . i
#define LOM_VIEW_map_terrain_911 s [ n ] . tag = t
#define LOM_VIEW_map_terrain_912 s [ n ] . i = p
#define LOM_VIEW_map_terrain_947 p -> i
#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/types/c_G11U.h"
#endif
struct G11Y {
    int w[0x30];
#ifdef __LP64__
    int at(int i) { return (i >= 0 && i < 16) ? ((G9Ob *)this)->a1[i] : 0; }
#else
    int at(int i) { return (i >= 0 && i < 16) ? w[0x18 + i] : 0; }
#endif
};
struct G11Z : G11U {
    int sum_51ca60(G11Y *a, int mask);
};
int G11Z::sum_51ca60(G11Y *a, int mask)
{
    int s = 0;
    for (int i = 0; i < 16; i++) {
        if (mask & diplomacy_get_relationship(i))
            s += a->at(i);
    }
    return s;
}
