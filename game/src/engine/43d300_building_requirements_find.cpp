#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Rec20 {
    int f0, f4, f8;
    char p[0x20 - 12];
};
struct Rec20Arr {
    int cap, count;
    Rec20 *arr;
    Rec20 *building_requirements_find(int a, int b, int c);
};
Rec20 *Rec20Arr::building_requirements_find(int a, int b, int c)
{
    for (int i = 0; i < count; i++)
        if (arr[i].f0 == a && arr[i].f4 == c && arr[i].f8 == b)
            return &arr[i];
    return 0;
}
