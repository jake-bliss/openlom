#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int G1BListB::turn_alarm_list_load(int *fp)
{
    turn_alarm_list_clear();
    G1BNodeB tmp;
    int n;
    if (eng_fread(&n, 4, 1, fp) != 1)
        return 0;
    while (n != 0) {
        if (tmp.turn_alarm_node_read(fp) == 0)
            return 0;
        if (turn_alarm_list_insert(&tmp, tmp.idx) < 0)
            return 0;
        n--;
    }
    return 1;
}
