#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
extern int g_555728;
extern int g_578138;
int G1CListB::discover_alarm_list_cancel(int id)
{
    if (mode != 0) {
        if (id == g_555728) {
            g_578138 = 1;
            return 1;
        }
        return 0;
    }
    G1CNodeB *prev = 0;
    G1CNodeB *cur = head;
    while (cur != 0) {
        if (cur->idx == id) {
            if (prev == 0) {
                head = cur->next;
                f40d760(cur);
                return 1;
            }
            prev->next = cur->next;
            f40d760(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}
