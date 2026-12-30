#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int g_578138;
void G1BListA::tick_alarm_list_run(void *vm, unsigned thr, unsigned mask)
{
    mode = 1;
    G1BNodeA *prev = 0;
    G1BNodeA *n = head;
    while (n != 0) {
        if ((unsigned)n->w[0] <= thr || (mask & n->w[3]) != 0) {
            cur = n;
            n->f40b0e0(vm);
            cur = 0;
            n->w[0] = n->w[0] + n->w[1];
            if (!((n->w[2] == 0 && (mask & 1) == 0) ||
                  ((--n->w[2] >= 1 && g_578138 == 0) && (mask & 1) == 0))) {
                G1BNodeA *nx = n->next;
                if (prev == 0)
                    head = nx;
                else
                    prev->next = nx;
                tick_alarm_node_recycle(n);
                n = nx;
                continue;
            }
        }
        prev = n;
        n = n->next;
    }
    mode = 0;
}
