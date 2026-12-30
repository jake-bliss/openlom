#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CListB::discover_alarm_list_save(int *fp)
{
    int n = 0;
    G1CNodeB *p = head;
    while (p != 0) {
        p = p->next;
        n++;
    }
    if (eng_fwrite(&n, 4, 1, fp) != 1)
        return 0;
    for (p = head; p != 0; p = p->next) {
        if (p->discover_alarm_node_write(fp) == 0)
            return 0;
    }
    return 1;
}
