extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DReg::aura_type_table_add(G1DSp *s)
{
    int n = cnt;
    if (n >= cap)
        return -1;
    if (arr == 0)
        return -1;
    G1DSp *d = arr + n;
    *d = *s;
    cnt = cnt + 1;
    return n;
}
