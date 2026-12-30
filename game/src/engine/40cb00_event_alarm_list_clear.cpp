#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
void G1BListC::event_alarm_list_clear()
{
    G1BNodeC *n = head;
    while (n != 0) {
        G1BNodeC *c = n;
        n = c->next;
        event_alarm_node_recycle(c);
    }
    head = 0;
}
