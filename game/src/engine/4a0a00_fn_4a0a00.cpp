#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern EntityTable map_entity_table;
extern int map_entity_high_index, g_5ae998;
struct T4a0a00 : Map {
    void fn_4a0a00(int a, int b);
};
void T4a0a00::fn_4a0a00(int a, int b)
{
    int hi = map_entity_high_index;
    for (int i = g_5ae998; i <= hi; i++) {
        ArmyUnit *r = map_entity_table.get_army(i);
        if (r != 0 && r->class_id == 0 && r->owner == a && r->army_tu_416a30() != 0 && map_loc_in_player_sight(r->location, b) == 0) {
            core_helper_4a9220(r->location, 2, 0, b);
            return;
        }
    }
}
