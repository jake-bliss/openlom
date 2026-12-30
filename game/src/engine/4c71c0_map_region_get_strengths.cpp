#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ob::map_region_get_strengths(int i, int *a, int *b, int *c)
{
    if (i >= 0 && i < 16) {
        *a = *(int *)((char *)this + i * 4 + 160);
        *b = *(int *)((char *)this + i * 4 + 224);
        *c = *(int *)((char *)this + i * 4 + 288);
        return *c + *b + *a;
    }
    *a = 0;
    *b = 0;
    *c = 0;
    return *c + *b + *a;
}
