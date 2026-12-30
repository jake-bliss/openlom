extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int G1BListB::turn_alarm_list_insert(G1BNodeB *src, int at)
{
    G1BNodeB *n = turn_alarm_node_alloc();
    if (n == 0)
        return -1;
    *n = *src;
    int c;
    if (at >= 0) {
        n->idx = at;
        c = at + 1;
        if (cnt >= c)
            c = cnt;
    } else {
        n->idx = cnt;
        c = cnt + 1;
    }
    cnt = c;
    n->next = head;
    head = n;
    return n->idx;
}
