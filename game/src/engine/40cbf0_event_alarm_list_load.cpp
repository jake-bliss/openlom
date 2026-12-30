#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int G1BListC::event_alarm_list_load(int *fp)
{
    event_alarm_list_clear();
    G1BNodeC tmp;
    int n;
    if (eng_fread(&n, 4, 1, fp) != 1)
        return 0;
    while (n != 0) {
        if (tmp.event_alarm_node_read(fp) == 0)
            return 0;
        if ((int)event_alarm_list_insert(&tmp, tmp.idx, tmp.idx, 0, 0) < 0)
            return 0;
        n--;
    }
    return 1;
}
