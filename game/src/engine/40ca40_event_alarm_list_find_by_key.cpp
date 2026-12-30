#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int G1BListC::event_alarm_list_find_by_key(int unused, int key)
{
    for (G1BNodeC *p = head; p != 0; p = p->next) {
        if (p->w[(2)] == key)
            return p->idx;
    }
    return -1;
}
