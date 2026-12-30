#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int g_555728;
extern int g_578138;
int G1BListC::event_alarm_list_cancel(int id)
{
    if (mode != 0) {
        if (id == g_555728) {
            g_578138 = 1;
            return 1;
        }
        return 0;
    }
    G1BNodeC *prev = 0;
    G1BNodeC *c = head;
    while (c != 0) {
        if (c->idx == id) {
            if (prev == 0) {
                head = c->next;
                event_alarm_node_recycle(c);
                return 1;
            }
            prev->next = c->next;
            event_alarm_node_recycle(c);
            return 1;
        }
        prev = c;
        c = c->next;
    }
    return 0;
}
