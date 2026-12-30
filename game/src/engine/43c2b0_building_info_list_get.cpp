#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Rec58 {
    int d[22];
char lom_gap_0[48]; };
struct Rec58Arr {
    int cap, count;
    Rec58 *arr;
    Rec58 *building_info_list_get(int i);
};
Rec58 *Rec58Arr::building_info_list_get(int i)
{
    if (i < 0 || i >= count)
        return 0;
    return &arr[i];
}
