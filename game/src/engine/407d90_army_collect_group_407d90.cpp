#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
extern EntityTable map_entity_table;
extern int map_entity_high_index, g_5ae998;
struct G1BT : ArmyUnit {
    int army_collect_group_407d90(int *out);
};
int G1BT::army_collect_group_407d90(int *out)
{
    int hi = map_entity_high_index;
    int first = -1;
    for (int i = g_5ae998; i <= hi; i++) {
        ArmyUnit *e = map_entity_table.get_army(i);
        if (e != 0 && e->class_id == 0 && e->id == id) {
            first = i;
            break;
        }
    }
    if (first < 0)
        return 0;
    int n = 0;
    for (int j = first + 1; j <= hi; j++) {
        ArmyUnit *e = map_entity_table.get_army(j);
        if (e != 0 && e->class_id == 0 && e->owner == owner && (~e->flags & 0x100) != 0 && e->f407d60() == 0 && e->f407d80() == 0 && e->f420620() == 0) {
            if (e->f431160(0) != 0)
                return n;
            n++;
            *out++ = lom_cld(8, &(e->id));
        }
    }
    return n;
}
