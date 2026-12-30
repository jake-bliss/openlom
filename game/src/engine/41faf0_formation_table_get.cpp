#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Pair8 {
    int a, b;
};
struct Tri {
    Pair8 *base;
    int count;
    Pair8 *formation_table_get(int a, int b);
};
Pair8 *Tri::formation_table_get(int a, int b)
{
    if (base == 0)
        return 0;
    if (a < 1 || a > 15)
        return 0;
    if (b < 0 || b >= 15)
        return 0;
    int idx = 0;
    for (int i = 1; i < a; i++)
        idx += i;
    idx += b;
    if (idx < 0 || idx >= count)
        return 0;
    return &base[idx];
}
