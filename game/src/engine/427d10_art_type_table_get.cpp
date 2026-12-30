#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
lom_iptr G1DArtReg::art_type_table_get(int type)
{
    G1CArtTab *t = (G1CArtTab *)this;
    if (type >= 0 && type < t->cnt && t->arr != 0)
        return LOM_P2I(&t->arr[type]);
    return 0;
}
