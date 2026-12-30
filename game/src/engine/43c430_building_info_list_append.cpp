extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Rec58c {
    int d[22];
char lom_gap_0[48]; };
struct Rec58cArr {
    int cap, count;
    Rec58c *arr;
    int building_info_list_append(const Rec58c *s);
};
int Rec58cArr::building_info_list_append(const Rec58c *s)
{
    int n = count;
    if (n >= cap)
        return -1;
    if (arr == 0)
        return -1;
    arr[n] = *s;
    count++;
    return n;
}
