#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/bldg_unit.h"
#include "../../include/lom/nfield.h"
#include "../../include/lom/types/c_g1carmyc.h"
struct Self;
extern EntityTable map_entity_table;
extern int g_5ae998;
extern int map_entity_high_index;
struct Self : Entity {
    void building_annexes_set_owner(int k);
};
void Self::building_annexes_set_owner(int k)
{
    int hi = map_entity_high_index;
    for (int i = g_5ae998; i <= hi; i++) {
        BldgUnit *p = map_entity_table.get_bldg(i);
        if (p != 0 && p->class_id == 2 && (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (152))) != k && (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (256))) == id) {
            if (((G1CArmyC *)(*(G1CArmyC * *)((char *)(void *)((lom_iptr)(p) | 0) + (144)))))
                ((G1CArmyC *)(*(G1CArmyC * *)((char *)(void *)((lom_iptr)(p) | 0) + (144))))->army_exit_site();
            (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (152))) = k;
            (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (264))) = -1;
            (*(int *)((char *)(void *)((lom_iptr)(p) | 0) + (272))) = 0;
            p->set_owner_446580(k);
        }
    }
}
