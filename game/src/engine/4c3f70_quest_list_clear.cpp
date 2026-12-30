#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes.h"
void J2Ar::quest_list_clear()
{
    int i = 0;
    for (; i < cap; i++) {
        J2Qe *e = (J2Qe *)data + i;
        e->id = -1;
        e->flag = 0;
    }
    cnt = 0;
}
