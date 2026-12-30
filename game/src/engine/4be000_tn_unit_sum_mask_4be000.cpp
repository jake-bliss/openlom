#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int __stdcall tn_unit_sum_mask_4be000(int k, unsigned m)
{
    int all = 0;
    int sum = 0;
    int i = 0;
    char *o = ((G8Q5 *)((char *)&g_5a7d90 + local_player_record_index * 0x400))->sel_find_current_army();
    if (o != 0 && ((G8Ent *)o)->army_is_prisoner() == 0) {
        int buf[5];
        if (m == 0)
            all = 1;
        if (0 < *(int *)(o + (152))) {
            char *p = o + (384);
            do {
                if (((G8Un *)p)->unit_is_leader() == 0 && ((m & (1 << i)) != 0 || all != 0) &&
                    ((G8Un *)p)->f522350(*(int *)(o + (80)), i, buf) != 0)
                    sum += buf[k];
                i++;
                p += (120);
            } while (i < *(int *)(o + (152)));
        }
        return sum >> 8;
    }
    return 0;
}
