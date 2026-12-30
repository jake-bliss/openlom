#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
extern int g_578138;
void G1BListB::turn_alarm_list_run(void *vm, int a, int b)
{
    mode = 1;
    G1BNodeB *prev = 0;
    G1BNodeB *n = head;
    while (n != 0) {
        if (n->w[0] == a && n->w[1] == b) {
            cur = n;
            n->f40bb40(vm);
            cur = 0;
            n->w[0] = n->w[0] + n->w[2];
            if (n->w[3] != 0) {
                if (--n->w[3] < 1 || g_578138 != 0) {
                    G1BNodeB *nx = n->next;
                    if (prev == 0) {
                        head = nx;
                        turn_alarm_node_recycle(n);
                    } else {
                        prev->next = nx;
                        turn_alarm_node_recycle(n);
                    }
                    n = nx;
                    continue;
                }
            }
        }
        prev = n;
        n = n->next;
    }
    mode = 0;
}
