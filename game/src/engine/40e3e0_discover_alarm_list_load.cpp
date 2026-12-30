#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CListB::discover_alarm_list_load(int *fp)
{
    f40e220();
    G1CNodeB tmp;
    int n;
    if (eng_fread(&n, 4, 1, fp) != 1)
        return 0;
    while (n != 0) {
        if (tmp.discover_alarm_node_read(fp) == 0)
            return 0;
        if (discover_alarm_list_insert(&tmp, tmp.idx) < 0)
            return 0;
        n--;
    }
    return 1;
}
