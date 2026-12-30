#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_can_polymorph(G12Army *a, int idx, int uid)
{
    G12UD *ud;
    if (uid != f00 && (ud = f521e00()) != 0) {
        char *rec;
        if (uid < 0 || uid >= g_5cd2ec.cnt || g_5cd2ec.arr == 0)
            rec = 0;
        else
            rec = (char *)g_5cd2ec.arr + ((lom_ix(uid * 1000) - 0) / 1000 * 1104 + 0);
        if (rec != 0 && a != 0 && idx >= 0 && idx < a->count) {
            if (ud->f120 > 1) {
                if (g_rec_5a8078[local_player_record_index].state == 3) {
                    G12Army *w;
                    if (a->owner == *(int *)((char *)&g_5aa12c + (2712))) {
                        w = (G12Army *)combat_attacker_army;
                    } else {
                        if (a->owner != *(int *)((char *)&g_5aa12c + (5128)))
                            return 0;
                        w = (G12Army *)combat_defender_army;
                    }
                    if (a->f5ac < 0)
                        return 0;
                    if (a->f5ac >= w->count)
                        return 0;
                    G12Army *o = map_entity_table.f4fbe60(0, 0);
                    if (o != 0) {
                        do {
                            if (o != a && o->owner == a->owner && o->f5ac == a->f5ac)
                                break;
                            o = map_entity_table.f4fbe60(o, 0);
                        } while (o != 0);
                        if (o != 0) {
                            int x = w->f4154a0();
                            int y = w->f415430();
                            if ((w->count - x) - y >= 9)
                                return 0;
                            if (w->count >= 15)
                                return 0;
                        }
                    }
                } else {
                    int x = a->f4154a0();
                    int y = a->f415430();
                    if ((a->count - x) - y >= 9)
                        return 0;
                    if (a->count >= 15)
                        return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}
