#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/types/army_unit.h"
extern EntityTable map_entity_table;
struct __attribute__((aligned(8))) G1BPl {
    char p[0x1d84];
char lom_gap_0[828]; };
extern G1BPl player_table[];
struct __attribute__((aligned(8))) G1BT : Map {
    int player_average_missile_range(int a);
};
int G1BT::player_average_missile_range(int a)
{
    int hi = table.max_used;
    int lo = table.first_dynamic;
    int n = 0;
    int sum = 0;
    G1BPl *pl = (a < 0 || a >= 16) ? 0 : &player_table[a];
    if (pl == 0)
        return 0;
    if ((char *)pl + 0x15e0 == 0)
        return 0;
    for (int i = lo; i <= hi; i++) {
        ArmyUnit *e = map_entity_table.get_army(i);
        if (e != 0 && e->class_id == 0 && e->f407d50() == 0 && e->owner == a && e->f4205e0() != 0) {
            sum += e->f420600();
            n++;
        }
    }
    if (n == 0)
        return 0;
    return sum / n;
}
