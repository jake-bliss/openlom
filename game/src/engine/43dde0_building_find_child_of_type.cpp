#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/nfield.h"
extern EntityTable map_entity_table;
extern int g_5ae998;
extern int map_entity_high_index;
struct Self : Entity {
    int building_find_child_of_type(int k);
};
int Self::building_find_child_of_type(int k)
{
    int hi = map_entity_high_index;
    for (int i = g_5ae998; i <= hi; i++) {
        Entity *p = map_entity_table.get(i);
        if (p && p->class_id == 2 && (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (256))) == id && (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (176))) == k)
            return p->id;
    }
    return -1;
}
