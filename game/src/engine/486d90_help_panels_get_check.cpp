#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5Tab2 { int cap; int n; int *arr; int help_panels_get_check(int key); };
int G5Tab2::help_panels_get_check(int key)
{
    int i = 0;
    if (n <= 0)
        return -1;
    int *p = arr;
    for (; i < n; i++, p += (6)) {
        if (*p == key)
            return arr[(((lom_ix(i * 3 + 1) * 4 - 4) / 12 * 24 + 8) / 4)];
    }
    return -1;
}
