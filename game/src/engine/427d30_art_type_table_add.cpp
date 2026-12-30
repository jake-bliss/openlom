extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CArtTab::art_type_table_add(G1CRec80 *src)
{
    if (cnt >= cap)
        return -1;
    if (arr == 0)
        return -1;
    int i = cnt;
    arr[i] = *src;
    cnt++;
    return i;
}
