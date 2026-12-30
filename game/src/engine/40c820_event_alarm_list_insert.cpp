extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern char g_5aa12c[];
unsigned G1BListC::event_alarm_list_insert(G1BNodeC *src, unsigned a, unsigned b, int c, int d)
{
    if (c != 0) {
        for (G1BNodeC *p = head; p != 0; p = p->next) {
            if ((unsigned)p->idx == b)
                return b;
        }
    }
    G1BNodeC *n = event_alarm_node_alloc();
    if (n == 0)
        return -1;
    *n = *src;
    if ((int)b >= 0) {
        lom_cst(8, &(n->idx),  (b));
        int t = (b & 0xffffff00) + 0x100;
        int m = cnt;
        if (cnt < t)
            m = t;
        cnt = m;
        n->next = head;
        head = n;
        return n->idx;
    }
    lom_cst(8, &(n->idx),  ((a & 0xff) | cnt));
    cnt = cnt + 0x100;
    if (d != 0)
        ((G1BGs *)&g_5aa12c)->event_alarm_broadcast(n);
    n->next = head;
    head = n;
    return n->idx;
}
