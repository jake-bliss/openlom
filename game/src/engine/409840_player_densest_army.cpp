#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
extern EntityTable map_entity_table;
extern Map g_5ae958;
extern int map_entity_high_index, g_5ae998;
int __stdcall player_densest_army(int thr, int owner)
{
    int best = 0;
    int bi = -1;
    int hi = map_entity_high_index;
    int lo = g_5ae998;
    for (int i = lo; i <= hi; i++) {
        ArmyUnit *e = map_entity_table.get_army(i);
        if (e != 0 && e->class_id == 0 && e->owner == owner && !e->f407d50()) {
            int cnt = 0;
            for (int j = lo; j <= hi; j++) {
                if (i != j) {
                    ArmyUnit *o = map_entity_table.get_army(j);
                    if (o != 0 && o->class_id == 0 && o->owner == owner && o->f407d50() == 0) {
                        if ((int)g_5ae958.euclid(e->location, o->location) < thr)
                            cnt++;
                    }
                }
            }
            if (cnt > best) {
                best = cnt;
                bi = i;
            }
        }
    }
    return bi;
}
