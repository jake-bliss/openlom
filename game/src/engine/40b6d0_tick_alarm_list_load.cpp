#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int G1BListA::tick_alarm_list_load(int *fp)
{
    tick_alarm_list_clear();
    G1BNodeA tmp;
    int n;
    if (eng_fread(&n, 4, 1, fp) != 1)
        return 0;
    while (n != 0) {
        if (tmp.tick_alarm_node_read(fp) == 0)
            return 0;
        if (tick_alarm_list_insert(&tmp, tmp.idx) < 0)
            return 0;
        n--;
    }
    return 1;
}
